/*
    MT32_ROM_Download -- see MT32_ROM_Download.h.

    ReMoM does not ship or host the Roland MT-32 ROMs.  When ReMoM.ini says [Audio] sound_card = mt32 and they are not there, the player is
    asked, before the sound setup runs, whether to download them from archive.org; each file is checked against its pinned SHA-256
    (ext/munt-mt32emu/VETTING.md) before it is kept.  If there is no way to download (no curl or wget outside Windows), or the download
    fails, the player is shown the links and the folder to put the files in.  Without the ROMs, MoX/src/AIL.c plays the music on the
    Sound Blaster Pro 2's OPL3, as before.
*/
#include "MT32_ROM_Download.h"

#include "../platform/include/Platform.h"
#include "../STU/src/STU_GRAF.h"
#include "../STU/src/STU_HASH.h"
#include "../STU/src/STU_LOG.h"

#include <stdio.h>
#include <string.h>

struct s_MT32_ROM
{
    const char * name;                              /* the file name AIL.c looks for */
    const char * url;
    const char * sha256;
};

/* MT-32 v1.07: the control ROM and the PCM ROM (Munt ids ctrl_mt32_1_07, pcm_mt32), single files out of archive.org's zip */
static const struct s_MT32_ROM mt32_roms[2] =
{
    {
        "MT32_CONTROL.ROM",
        "https://archive.org/download/mame-versioned-roland-mt-32-and-cm-32l-rom-files/MT-32_v1.07_legacy_ROM_files.zip/MT32_CONTROL.ROM",
        "a73a06c23ed38370e58a11fb1b86f7ea4c547061a60d7aa62bae446235fd2dff"
    },
    {
        "MT32_PCM.ROM",
        "https://archive.org/download/mame-versioned-roland-mt-32-and-cm-32l-rom-files/MT-32_v1.07_legacy_ROM_files.zip/MT32_PCM.ROM",
        "d9164063f293410cf33f2f64cdcea6893b44723fe41938e07ec9aef58b406238"
    }
};
#define MT32_ROM_COUNT  ((int)(sizeof(mt32_roms) / sizeof(mt32_roms[0])))

/* where AIL.c looks: the user-data folder, then the game data */
static int MT32_ROM_Present(const char * name)
{
    FILE * file = STU_GRAF_Open_User(name, "rb");

    if(file == NULL)
    {
        file = STU_GRAF_Open_Asset(name, "rb");
    }
    if(file == NULL)
    {
        return 0;
    }
    fclose(file);
    return 1;
}

static int MT32_ROM_Hash_Matches(const char * path, const char * sha256)
{
    char hex[65];
    FILE * file = fopen(path, "rb");
    int matches = 0;

    if(file == NULL)
    {
        return 0;
    }
    if(STU_SHA256_Stream(file, hex))
    {
        matches = (strcmp(hex, sha256) == 0) ? 1 : 0;
        if(matches == 0)
        {
            LOG_WARN(LOG_CAT_STU_SND, "MT-32 ROM download: %s has SHA-256 %s, not %s", path, hex, sha256);
        }
    }
    fclose(file);
    return matches;
}

/* downloads one ROM into folder; PLATFORM_DOWNLOAD_* (a wrong hash is PLATFORM_DOWNLOAD_FAILED) */
static int MT32_ROM_Download_One(const struct s_MT32_ROM * rom, const char * folder, char * error, size_t error_size)
{
    char path[1024];
    char part_path[1040];
    int result;

    snprintf(path, sizeof(path), "%s%s", folder, rom->name);
    snprintf(part_path, sizeof(part_path), "%s.part", path);
    result = Platform_Download_File(rom->url, part_path, error, error_size);
    if(result != PLATFORM_DOWNLOAD_OK)
    {
        remove(part_path);
        return result;
    }
    if(MT32_ROM_Hash_Matches(part_path, rom->sha256) == 0)
    {
        remove(part_path);
        snprintf(error, error_size, "%s is not the file expected (its SHA-256 does not match)", rom->name);
        return PLATFORM_DOWNLOAD_FAILED;
    }
    remove(path);
    if(rename(part_path, path) != 0)
    {
        remove(part_path);
        snprintf(error, error_size, "cannot save %s", path);
        return PLATFORM_DOWNLOAD_FAILED;
    }
    LOG_INFO(LOG_CAT_STU_SND, "MT-32 ROM download: saved %s", path);
    return PLATFORM_DOWNLOAD_OK;
}

void MT32_ROM_Download_Offer(int interactive)
{
    char folder[1024];
    char message[2048];
    char error[512];
    int missing[MT32_ROM_COUNT];
    int missing_count = 0;
    int result = PLATFORM_DOWNLOAD_OK;
    int itr;

    for(itr = 0; itr < MT32_ROM_COUNT; itr++)
    {
        missing[itr] = (MT32_ROM_Present(mt32_roms[itr].name) == 0) ? 1 : 0;
        missing_count += missing[itr];
    }
    if(missing_count == 0)
    {
        return;
    }
    if(!STU_GRAF_User_Data_Dir(folder, sizeof(folder)))
    {
        snprintf(folder, sizeof(folder), "./");
    }
#if defined(_WIN32)
    for(itr = 0; folder[itr] != '\0'; itr++)      /* shown to the player: one kind of separator */
    {
        if(folder[itr] == '/')
        {
            folder[itr] = '\\';
        }
    }
#endif
    if(interactive == 0)
    {
        LOG_INFO(LOG_CAT_STU_SND, "MT-32 ROM download: %d ROM(s) missing; not asking (not interactive) -- the music plays on the Sound Blaster Pro 2", missing_count);
        return;
    }

    snprintf(message, sizeof(message),
             "ReMoM.ini says sound_card = mt32, but the Roland MT-32's ROMs are not here.\n\n"
             "ReMoM can download them now from archive.org (576 KB) and save them in:\n"
             "%s\n\n"
             "Download them?\n\n"
             "No: the music plays on the Sound Blaster Pro 2 this time.  To stop this question,\n"
             "set sound_card = sbpro2 in ReMoM.ini.",
             folder);
    if(Platform_Ask_Yes_No("ReMoM - Roland MT-32", message) == 0)
    {
        LOG_INFO(LOG_CAT_STU_SND, "MT-32 ROM download: the player said no");
        return;
    }

    error[0] = '\0';
    for(itr = 0; itr < MT32_ROM_COUNT && result == PLATFORM_DOWNLOAD_OK; itr++)
    {
        if(missing[itr] != 0)
        {
            result = MT32_ROM_Download_One(&mt32_roms[itr], folder, error, sizeof(error));
        }
    }
    if(result == PLATFORM_DOWNLOAD_OK)
    {
        return;
    }

    snprintf(message, sizeof(message),
             "%s\n\n"
             "To play the MT-32 music, download these two files:\n"
             "%s\n"
             "%s\n\n"
             "and put them in:\n"
             "%s\n\n"
             "This time the music plays on the Sound Blaster Pro 2.",
             (result == PLATFORM_DOWNLOAD_NO_DOWNLOADER) ? "ReMoM could not download the MT-32 ROMs: neither curl nor wget is installed." : "ReMoM could not download the MT-32 ROMs.",
             mt32_roms[0].url, mt32_roms[1].url, folder);
    if(result != PLATFORM_DOWNLOAD_NO_DOWNLOADER && error[0] != '\0')
    {
        size_t used = strlen(message);
        snprintf(message + used, sizeof(message) - used, "\n\n(%s)", error);
    }
    Platform_Show_Error("ReMoM - Roland MT-32", message);
}
