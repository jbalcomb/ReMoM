/**
 * check_dump_differences.c -- Which fields differ between two DeMoM save dumps, checked against a list.
 *
 * Usage:
 *   check_dump_differences <dump_a.txt> <dump_b.txt> <expected_differences.txt>
 *
 * Both dumps are DeMoM --dump-save output (key = value lines).  The fields whose values differ
 * between them must be exactly the fields the expected file lists: a field that differs and is not
 * listed fails, and so does a listed field that does not differ.  Both dumps must have the same keys.
 *
 * The expected file has one key per line, with comments starting with #.  An index may be a list of
 * numbers and ranges, which stands for every key it expands to:
 *   city[9,14-17].gold_units          city[9], city[14] .. city[17]
 *   unit[48-1008].wx
 *   city[32-99].bldg_status[0-35]     every city 32 .. 99, every building 0 .. 35
 * tools/dump_differences.py writes such a file from two dumps.
 *
 * The DeMoM_Pool_Poison_* tests run a scenario twice, with the pool's never-written memory read as 0
 * and read as REMOM_POOL_POISON's pattern, and use this to say which fields came from memory nothing
 * wrote.  See MoX/src/Allocate_Pool.h.
 *
 * Exit codes:
 *   0 = the differing fields are exactly the expected ones
 *   1 = they are not (every mismatch is reported, up to REPORT_LIMIT of each kind)
 *   2 = usage error, file not found, bad expected line, or out of memory
 */

#define _CRT_SECURE_NO_WARNINGS
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 512
#define REPORT_LIMIT 100

struct s_DUMP
{
    char ** keys;
    char ** vals;
    int count;
    int capacity;
};

/* A set of strings, open addressing; the table size is a power of 2 and kept under half full. */
struct s_KEY_SET
{
    char ** slots;
    int * values;  /* index into a dump, or 0 */
    unsigned int capacity;
    unsigned int count;
};

static char * Copy_String(const char * s)
{
    size_t len = strlen(s) + 1;
    char * copy = (char *)malloc(len);
    if(copy != NULL) { memcpy(copy, s, len); }
    return copy;
}

static char * Trim(char * s)
{
    char * end;
    while((*s != '\0') && isspace((unsigned char)*s)) { s++; }
    if(*s == '\0') { return s; }
    end = s + strlen(s) - 1;
    while((end > s) && isspace((unsigned char)*end)) { *end-- = '\0'; }
    return s;
}

static unsigned int Hash_String(const char * s)
{
    unsigned int hash = 2166136261u;
    while(*s != '\0')
    {
        hash ^= (unsigned char)*s++;
        hash *= 16777619u;
    }
    return hash;
}

static int Key_Set_Init(struct s_KEY_SET * set, unsigned int capacity)
{
    set->capacity = capacity;
    set->count = 0;
    set->slots = (char **)calloc(capacity, sizeof(char *));
    set->values = (int *)calloc(capacity, sizeof(int));
    return ((set->slots == NULL) || (set->values == NULL)) ? 1 : 0;
}

/* Index of key's slot: the slot holding it, or the empty slot where it would go. */
static unsigned int Key_Set_Slot(const struct s_KEY_SET * set, const char * key)
{
    unsigned int slot = (Hash_String(key) & (set->capacity - 1));
    while((set->slots[slot] != NULL) && (strcmp(set->slots[slot], key) != 0)) { slot = ((slot + 1) & (set->capacity - 1)); }
    return slot;
}

static int Key_Set_Contains(const struct s_KEY_SET * set, const char * key)
{
    return (set->slots[Key_Set_Slot(set, key)] != NULL) ? 1 : 0;
}

/* Adds key (copied) with value; a key already there keeps its first value.  Returns 1 when out of memory. */
static int Key_Set_Add(struct s_KEY_SET * set, const char * key, int value)
{
    unsigned int slot = 0;
    unsigned int itr = 0;
    struct s_KEY_SET grown;

    if(((set->count + 1) * 2) > set->capacity)
    {
        if(Key_Set_Init(&grown, (set->capacity * 2)) != 0) { return 1; }
        for(itr = 0; itr < set->capacity; itr++)
        {
            if(set->slots[itr] != NULL)
            {
                slot = Key_Set_Slot(&grown, set->slots[itr]);
                grown.slots[slot] = set->slots[itr];
                grown.values[slot] = set->values[itr];
                grown.count++;
            }
        }
        free(set->slots);
        free(set->values);
        *set = grown;
    }

    slot = Key_Set_Slot(set, key);
    if(set->slots[slot] != NULL) { return 0; }
    set->slots[slot] = Copy_String(key);
    if(set->slots[slot] == NULL) { return 1; }
    set->values[slot] = value;
    set->count++;
    return 0;
}

/* Parse "key = value" in place.  Returns 0 on success. */
static int Parse_Key_Value(char * line, char ** key_out, char ** val_out)
{
    char * eq = strchr(line, '=');
    char * end;
    char * val;
    if(eq == NULL) { return 1; }
    *eq = '\0';
    end = eq - 1;
    while((end >= line) && isspace((unsigned char)*end)) { *end-- = '\0'; }
    val = eq + 1;
    while((*val != '\0') && isspace((unsigned char)*val)) { val++; }
    *key_out = line;
    *val_out = Trim(val);
    return 0;
}

static int Load_Dump(const char * file_path, struct s_DUMP * dump)
{
    FILE * fp = NULL;
    char raw[MAX_LINE];
    char * line = NULL;
    char * key = NULL;
    char * val = NULL;
    int new_capacity = 0;
    char ** new_keys = NULL;
    char ** new_vals = NULL;

    memset(dump, 0, sizeof(*dump));
    fp = fopen(file_path, "r");
    if(fp == NULL)
    {
        fprintf(stderr, "check_dump_differences: cannot open dump file: %s\n", file_path);
        return 1;
    }
    while(fgets(raw, sizeof(raw), fp) != NULL)
    {
        line = Trim(raw);
        if((*line == '\0') || (*line == '#')) { continue; }
        if(Parse_Key_Value(line, &key, &val) != 0) { continue; }
        if(dump->count == dump->capacity)
        {
            new_capacity = (dump->capacity == 0) ? 65536 : (dump->capacity * 2);
            new_keys = (char **)realloc(dump->keys, ((size_t)new_capacity * sizeof(char *)));
            if(new_keys != NULL) { dump->keys = new_keys; }
            new_vals = (char **)realloc(dump->vals, ((size_t)new_capacity * sizeof(char *)));
            if(new_vals != NULL) { dump->vals = new_vals; }
            if((new_keys == NULL) || (new_vals == NULL))
            {
                fprintf(stderr, "check_dump_differences: out of memory growing the dump table to %d lines (%s)\n", new_capacity, file_path);
                fclose(fp);
                return 1;
            }
            dump->capacity = new_capacity;
        }
        dump->keys[dump->count] = Copy_String(key);
        dump->vals[dump->count] = Copy_String(val);
        if((dump->keys[dump->count] == NULL) || (dump->vals[dump->count] == NULL))
        {
            fprintf(stderr, "check_dump_differences: out of memory at dump line %d (%s)\n", (dump->count + 1), file_path);
            fclose(fp);
            return 1;
        }
        dump->count++;
    }
    fclose(fp);
    return 0;
}

/*
    Add every key the pattern expands to.  pattern is the part still to expand, prefix what has been built so far.
    Returns 0 on success, 1 when out of memory, 2 when the pattern is malformed.
*/
static int Expand_Pattern(struct s_KEY_SET * set, char * prefix, size_t prefix_len, const char * pattern)
{
    const char * open = NULL;
    const char * close = NULL;
    const char * item = NULL;
    char * dash = NULL;
    char list[MAX_LINE];
    char * token = NULL;
    char * next = NULL;
    long first = 0;
    long last = 0;
    long index = 0;
    size_t literal_len = 0;
    int written = 0;
    int result = 0;

    open = strchr(pattern, '[');
    if(open != NULL)
    {
        close = strchr(open, ']');
        if(close == NULL) { return 2; }
        for(item = (open + 1); item < close; item++)
        {
            if((isdigit((unsigned char)*item) == 0) && (*item != ',') && (*item != '-')) { open = NULL; break; }
        }
    }

    if(open == NULL)
    {
        if((prefix_len + strlen(pattern)) >= MAX_LINE) { return 2; }
        strcpy((prefix + prefix_len), pattern);
        return Key_Set_Add(set, prefix, 0);
    }

    literal_len = (size_t)((open + 1) - pattern);
    if((prefix_len + literal_len + 24) >= MAX_LINE) { return 2; }
    memcpy((prefix + prefix_len), pattern, literal_len);
    memcpy(list, (open + 1), (size_t)(close - (open + 1)));
    list[(close - (open + 1))] = '\0';

    for(token = list; token != NULL; token = next)
    {
        next = strchr(token, ',');
        if(next != NULL) { *next++ = '\0'; }
        if(*token == '\0') { return 2; }
        dash = strchr(token, '-');
        first = strtol(token, NULL, 10);
        last = (dash != NULL) ? strtol((dash + 1), NULL, 10) : first;
        if(last < first) { return 2; }
        for(index = first; index <= last; index++)
        {
            written = sprintf((prefix + prefix_len + literal_len), "%ld]", index);
            result = Expand_Pattern(set, prefix, (prefix_len + literal_len + (size_t)written), (close + 1));
            if(result != 0) { return result; }
        }
    }
    return 0;
}

int main(int argc, char * argv[])
{
    struct s_DUMP dump_a;
    struct s_DUMP dump_b;
    struct s_KEY_SET b_keys;
    struct s_KEY_SET expected;
    struct s_KEY_SET differing;
    FILE * fp = NULL;
    char raw[MAX_LINE];
    char prefix[MAX_LINE];
    char * line = NULL;
    int line_num = 0;
    int itr = 0;
    unsigned int slot = 0;
    int b_idx = 0;
    int unexpected = 0;
    int missing = 0;
    int unmatched_keys = 0;
    int result = 0;

    if(argc < 4)
    {
        fprintf(stderr, "Usage: %s <dump_a.txt> <dump_b.txt> <expected_differences.txt>\n", argv[0]);
        return 2;
    }

    if(Load_Dump(argv[1], &dump_a) != 0) { return 2; }
    if(Load_Dump(argv[2], &dump_b) != 0) { return 2; }
    if((Key_Set_Init(&b_keys, 131072) != 0) || (Key_Set_Init(&expected, 4096) != 0) || (Key_Set_Init(&differing, 4096) != 0))
    {
        fprintf(stderr, "check_dump_differences: out of memory\n");
        return 2;
    }
    for(itr = 0; itr < dump_b.count; itr++)
    {
        if(Key_Set_Add(&b_keys, dump_b.keys[itr], itr) != 0) { fprintf(stderr, "check_dump_differences: out of memory\n"); return 2; }
    }

    fp = fopen(argv[3], "r");
    if(fp == NULL)
    {
        fprintf(stderr, "check_dump_differences: cannot open expected-differences file: %s\n", argv[3]);
        return 2;
    }
    while(fgets(raw, sizeof(raw), fp) != NULL)
    {
        line_num++;
        line = Trim(raw);
        if((*line == '\0') || (*line == '#')) { continue; }
        result = Expand_Pattern(&expected, prefix, 0, line);
        if(result == 1) { fprintf(stderr, "check_dump_differences: out of memory at %s:%d\n", argv[3], line_num); fclose(fp); return 2; }
        if(result == 2) { fprintf(stderr, "check_dump_differences: bad pattern at %s:%d: %s\n", argv[3], line_num, line); fclose(fp); return 2; }
    }
    fclose(fp);

    /* Every key of A must be in B, and the other way round (B's count equals A's when each of A's is found). */
    for(itr = 0; itr < dump_a.count; itr++)
    {
        slot = Key_Set_Slot(&b_keys, dump_a.keys[itr]);
        if(b_keys.slots[slot] == NULL)
        {
            if(unmatched_keys < REPORT_LIMIT) { fprintf(stderr, "FAIL only in %s: %s\n", argv[1], dump_a.keys[itr]); }
            unmatched_keys++;
            continue;
        }
        b_idx = b_keys.values[slot];
        if(strcmp(dump_a.vals[itr], dump_b.vals[b_idx]) == 0) { continue; }
        if(Key_Set_Add(&differing, dump_a.keys[itr], itr) != 0) { fprintf(stderr, "check_dump_differences: out of memory\n"); return 2; }
        if(Key_Set_Contains(&expected, dump_a.keys[itr]) == 0)
        {
            if(unexpected < REPORT_LIMIT) { fprintf(stderr, "FAIL differs, not expected: %s\n  %s: %s\n  %s: %s\n", dump_a.keys[itr], argv[1], dump_a.vals[itr], argv[2], dump_b.vals[b_idx]); }
            unexpected++;
        }
    }
    if(dump_b.count != (dump_a.count - unmatched_keys))
    {
        fprintf(stderr, "FAIL %s has %d keys, %s has %d, %d of them shared\n", argv[1], dump_a.count, argv[2], dump_b.count, (dump_a.count - unmatched_keys));
        if(unmatched_keys == 0) { unmatched_keys = 1; }
    }

    for(slot = 0; slot < expected.capacity; slot++)
    {
        if((expected.slots[slot] != NULL) && (Key_Set_Contains(&differing, expected.slots[slot]) == 0))
        {
            if(missing < REPORT_LIMIT)
            {
                if(Key_Set_Contains(&b_keys, expected.slots[slot]) == 0) { fprintf(stderr, "FAIL expected to differ, not in the dumps: %s\n", expected.slots[slot]); }
                else { fprintf(stderr, "FAIL expected to differ, the same in both: %s = %s\n", expected.slots[slot], dump_b.vals[b_keys.values[Key_Set_Slot(&b_keys, expected.slots[slot])]]); }
            }
            missing++;
        }
    }

    if((unexpected > 0) || (missing > 0) || (unmatched_keys > 0))
    {
        fprintf(stderr, "\n%u fields differ, %u expected: %d differ and are not expected, %d expected do not differ, %d keys in one dump only\n", differing.count, expected.count, unexpected, missing, unmatched_keys);
        if((unexpected > REPORT_LIMIT) || (missing > REPORT_LIMIT) || (unmatched_keys > REPORT_LIMIT)) { fprintf(stderr, "(the first %d of each kind are listed)\n", REPORT_LIMIT); }
        fprintf(stderr, "To list the differences as they are now: python3 tools/dump_differences.py %s %s\n", argv[1], argv[2]);
        return 1;
    }

    fprintf(stdout, "PASS: the %u fields that differ are the %u expected\n", differing.count, expected.count);
    return 0;
}
