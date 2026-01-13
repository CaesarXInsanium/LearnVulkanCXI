#ifndef COMMON_H
#define COMMON_H
#include <stdint.h>
#define UNUSED(X) ((void)X)
typedef uint8_t byte;
typedef uint32_t u32;
typedef int32_t i32;

typedef struct {
  u32 size;
  byte *data;
} Buffer;

Buffer newBuffer(u32 size);
#endif
