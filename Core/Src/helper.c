#include "helper.h"

uint32_t KeyToMask(uint8_t key)
{
  if (key < 0 || key > 23) return 0;
  return 1U << key;
}

uint8_t MaskToKey(uint32_t mask)
{
  for (int i = 0; i < 24; i++)
  {
	if ((mask >> i & 1)) return i;
    return i;
  }
}
