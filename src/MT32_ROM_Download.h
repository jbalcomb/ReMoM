/*
    MT32_ROM_Download -- offer to download the Roland MT-32 ROMs that ReMoM.ini [Audio] sound_card = mt32 needs.  ReMoM only (not DeMoM).
*/
#ifndef MT32_ROM_DOWNLOAD_H
#define MT32_ROM_DOWNLOAD_H

#ifdef __cplusplus
extern "C" {
#endif

/*
    If MT32_CONTROL.ROM or MT32_PCM.ROM is in neither the user-data folder nor the game data: with interactive set, ask the player whether
    to download them, download and check them, and on failure show the links and the folder; without it, only log.  Call after the
    settings and the user-data folder are set up and before ReMoM_Init_Engine (whose sound setup looks for the ROMs), and only when the
    sound card is the MT-32.
*/
void MT32_ROM_Download_Offer(int interactive);

#ifdef __cplusplus
}
#endif

#endif /* MT32_ROM_DOWNLOAD_H */
