#include "app.h"
#include <GLFW/glfw3.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vulkan/vulkan.h>

// callbacks should reference this variable, which should not be available anywhere else
GLFWwindow *focused_window = NULL;

void app_init(App *app, AppConfig config){
  glfwInit(); 
  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
  glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
  GLFWwindow* window = glfwCreateWindow(config.width, config.height, config.name, NULL, NULL);
  if (window == NULL){
    puts("Failed to create window!");
    glfwTerminate();
    exit(1);
  }

  app->window = window;
}

void process_input(GLFWwindow* window)
{
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    glfwSetWindowShouldClose(window, GLFW_TRUE);
}
