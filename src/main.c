#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>

#include "app.h"
const uint32_t WIDTH = 800;
const uint32_t HEIGHT = 600;

//GLFW key callback
void processInput(GLFWwindow* window);

int main(void){
  // GLFW INIT
  glfwInit();
  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
  glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
  GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Vulkan Window", NULL, NULL);
  uint32_t extensionCount = 0;
  const char** glfwExtensions = glfwGetRequiredInstanceExtensions(&extensionCount);

  // VULKAN
  VkApplicationInfo appInfo;
  appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
  appInfo.pApplicationName = "LearningVulkan";
  appInfo.applicationVersion = VK_MAKE_VERSION(0,0,1);
  appInfo.pEngineName = "No Engine";
  appInfo.engineVersion = VK_MAKE_VERSION(0,0,1);
  appInfo.apiVersion = VK_API_VERSION_1_0;

  VkInstanceCreateInfo createInfo;
  createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
  createInfo.pNext = NULL;
  createInfo.flags = 0;
  createInfo.pApplicationInfo = &appInfo;
  createInfo.enabledExtensionCount = extensionCount;
  createInfo.ppEnabledExtensionNames = glfwExtensions;
  createInfo.enabledLayerCount = 0;
  createInfo.ppEnabledLayerNames = NULL;
  VkInstance instance;
  VkResult result = vkCreateInstance(&createInfo, NULL, &instance);
  if(result != VK_SUCCESS){
    goto instance; 
  }

  // Building the Application
  App app = {
    .window = window,
    .instance = instance,
  };

  // MAIN LOOP
  while(!glfwWindowShouldClose(window)){
    glfwPollEvents();
    // for now this function sets the window to should close
    processInput(window);
  }
  instance:
  // (instance, allocatorCallbacks)
    vkDestroyInstance(instance, NULL);
  glfwDestroyWindow(app.window);
  glfwTerminate();
  return EXIT_SUCCESS;
}

void processInput(GLFWwindow *window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    glfwSetWindowShouldClose(window, GLFW_TRUE);
}
