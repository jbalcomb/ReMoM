#ifndef SDL2_AUDIO_H
#define SDL2_AUDIO_H

#include <stdint.h>

#ifndef NO_SOUND_LIBRARY
#include <SDL_mixer.h>
#endif



#ifdef __cplusplus
extern "C" {
#endif


void sdl2_Audio_Init(void);
void sdl2_Audio_Deinit(void);




#ifdef __cplusplus
}
#endif

#endif  /* SDL2_AUDIO_H */
