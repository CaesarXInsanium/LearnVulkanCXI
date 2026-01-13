#ifndef APP_H
#define APP_H
#include <stdlib.h>
#include <stdint.h>
#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>

typedef struct {
  size_t width;
  size_t height;
  char *name;
  size_t namelen;
} AppConfig;

// only hold information relevant for application no rendering
typedef struct {
  GLFWwindow* window;
} App;

void app_init(App *app, AppConfig config);

void process_input(GLFWwindow* window);
#endif
