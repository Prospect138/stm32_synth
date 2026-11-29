#include "helper.h"


uint32_t KeyToMask(uint8_t key)
{
  if (key < 0 || key > 23) return 0;
  return 1U << key;
}
