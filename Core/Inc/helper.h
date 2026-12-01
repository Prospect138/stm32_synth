#ifndef __HELPER_H
#define __HELPER_h
#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

uint32_t KeyToMask(uint8_t key);

uint8_t MaskToKey(uint32_t mask);

uint8_t MaxReverseCoordinate(uint8_t);

#ifdef __cplusplus
}
#endif

#endif
