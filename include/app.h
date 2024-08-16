#ifndef APP_H
#define APP_H
#include <stdlib.h>
#include <stdint.h>
#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>

typedef uint8_t byte;
typedef uint32_t u32;
typedef int32_t i32;

typedef struct {
  size_t size;
  byte *data;
} Buffer;

Buffer newBuffer(size_t size);

typedef struct {
  GLFWwindow* window;
  VkInstance instance;
} App;

void describeVkResult(VkResult re);

#endif
