#ifndef COMMON_H
#define COMMON_H
typedef uint8_t byte;
typedef uint32_t u32;
typedef int32_t i32;

typedef struct {
  size_t size;
  byte *data;
} Buffer;

Buffer newBuffer(size_t size);
#endif
