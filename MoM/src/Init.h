#ifndef INIT_H
#define INIT_H

#include "../../MoX/src/MOX_TYPE.h"



#ifdef __cplusplus
extern "C" {
#endif



// WZD s014p01
void Init_Drivers(int16_t input_type, int16_t sound_channels, char * font_file, int16_t midi_driver, int16_t midi_io, int16_t midi_irq, int16_t midi_dma, int16_t digi_driver, int16_t digi_io, int16_t digi_irq, int16_t digi_dma);

// WZD s014p02
void Init_Drivers_No_Video(int16_t input_type, int16_t midi_driver, int16_t sound_channels, char * font_file);



#ifdef __cplusplus
}
#endif

#endif /* INIT_H */
