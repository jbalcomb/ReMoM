#!/usr/bin/env python3
"""
List the fields that differ between two DeMoM save dumps, in the expected-differences format
tests/check_dump_differences.c reads: one key per line, runs of indices written as lists and
ranges (unit[48-1008].wx, city[32-99].bldg_status[0-35], city[9,14-17].gold_units).

Usage:
    python3 tools/dump_differences.py DUMP_A.txt DUMP_B.txt [--header FILE] > EXPECTED.txt

--header FILE copies FILE's comment lines (the leading lines that start with #) to the top of the
output, so an expected file can be regenerated without losing what it says:
    python3 tools/dump_differences.py a.txt b.txt --header tests/poison_diffs_og_stage0_newgame.txt > new.txt

The dumps are DeMoM --dump-save output.  Read and written byte for byte (latin-1), since the dumps
hold the raw bytes of names.
"""

import argparse
import re
import sys

INDEX = re.compile(r'\[(\d+)\]')


def load_dump(path):
    fields = {}
    order = []
    with open(path, 'r', encoding='latin-1', newline='') as dump_file:
        for line in dump_file:
            line = line.strip()
            if (not line) or line.startswith('#') or ('=' not in line):
                continue
            key, value = line.split('=', 1)
            key = key.strip()
            fields[key] = value.strip()
            order.append(key)
    return fields, order


def ranges(numbers):
    """[1, 2, 3, 7, 9, 10] -> '1-3,7,9-10'"""
    numbers = sorted(numbers)
    parts = []
    start = previous = numbers[0]
    for number in numbers[1:]:
        if number == previous + 1:
            previous = number
            continue
        parts.append(str(start) if start == previous else '%d-%d' % (start, previous))
        start = previous = number
    parts.append(str(start) if start == previous else '%d-%d' % (start, previous))
    return ','.join(parts)


def compress(index_tuples):
    """Index tuples of one key shape -> list of tuples of index-list strings that cover exactly those tuples."""
    if len(index_tuples[0]) == 0:
        return [()]
    if len(index_tuples[0]) == 1:
        return [(ranges([t[0] for t in index_tuples]),)]
    by_first = {}
    for t in index_tuples:
        by_first.setdefault(t[0], []).append(t[1:])
    by_rest = {}
    for first, rests in by_first.items():
        by_rest.setdefault(tuple(compress(rests)), []).append(first)
    result = []
    for rest_patterns, firsts in by_rest.items():
        for rest in rest_patterns:
            result.append((ranges(firsts),) + rest)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('dump_a')
    parser.add_argument('dump_b')
    parser.add_argument('--header', help='copy the leading # lines of this file to the output')
    args = parser.parse_args()

    a_fields, a_order = load_dump(args.dump_a)
    b_fields, _ = load_dump(args.dump_b)
    if set(a_fields) != set(b_fields):
        only_a = sorted(set(a_fields) - set(b_fields))
        only_b = sorted(set(b_fields) - set(a_fields))
        sys.stderr.write('dump_differences: the dumps have different keys (%d only in %s, %d only in %s)\n' % (len(only_a), args.dump_a, len(only_b), args.dump_b))
        return 2

    shapes = {}  # shape -> index tuples, in dump order of first appearance
    for key in a_order:
        if a_fields[key] == b_fields[key]:
            continue
        shape = INDEX.sub('[]', key)
        shapes.setdefault(shape, []).append(tuple(int(n) for n in INDEX.findall(key)))

    out = sys.stdout.buffer
    if args.header:
        with open(args.header, 'r', encoding='latin-1', newline='') as header_file:
            for line in header_file:
                if not line.startswith('#'):
                    break
                out.write(line.rstrip('\r\n').encode('latin-1') + b'\r\n')
    count = 0
    for shape, index_tuples in shapes.items():
        count += len(index_tuples)
        for pattern in compress(index_tuples):
            parts = shape.split('[]')
            key = parts[0] + ''.join('[%s]%s' % (pattern[i], parts[i + 1]) for i in range(len(pattern)))
            out.write(key.encode('latin-1') + b'\r\n')
    sys.stderr.write('dump_differences: %d fields differ\n' % count)
    return 0


if __name__ == '__main__':
    sys.exit(main())
