#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>

#include "app.h"
#include "tools.h"
const u32 WIDTH = 800;
const u32 HEIGHT = 600;

//GLFW key callback
void processInput(GLFWwindow* window);

int main(void){
  // GLFW INIT
  glfwInit();
  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
  glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
  GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Vulkan Window", NULL, NULL);
  u32 extensionCount = 0;
  // use vkEnumerateInstanceExtensionProperties to filter and select by hand
  const char** glfwExtensions = glfwGetRequiredInstanceExtensions(&extensionCount);

  // Validation Layers
  u32 availableValidationLayerCount = 0;
  vkEnumerateInstanceLayerProperties(&availableValidationLayerCount, NULL);
  VkLayerProperties *availableValidationLayerPropertiesArray = 
    alloc(availableValidationLayerCount, VkLayerProperties);
  vkEnumerateInstanceLayerProperties(&availableValidationLayerCount, 
                                     availableValidationLayerPropertiesArray);

  printf("Validation  Layers Available: %d\n", availableValidationLayerCount);
  char** validationLayerNames = 
    (char **)malloc(sizeof(char *) * availableValidationLayerCount);
  for(u32 i = 0; i < availableValidationLayerCount;i++){
    VkLayerProperties layer = availableValidationLayerPropertiesArray[i];
    validationLayerNames[i] = (char *)malloc(1 + strlen(layer.layerName));
    strcpy(validationLayerNames[i], layer.layerName);
    printf("Layer: %s\n", layer.layerName);
  }

  // VULKAN
  VkApplicationInfo appInfo;
  appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
  appInfo.pApplicationName = "LearningVulkan";
  appInfo.applicationVersion = VK_MAKE_VERSION(0,0,1);
  appInfo.pEngineName = "No Engine";
  appInfo.engineVersion = VK_MAKE_VERSION(0,0,1);
  appInfo.apiVersion = VK_API_VERSION_1_3;

  VkInstanceCreateInfo createInfo;
  createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
  createInfo.pNext = NULL;
  createInfo.flags = 0;
  createInfo.pApplicationInfo = &appInfo;
  createInfo.enabledExtensionCount = extensionCount;
  createInfo.ppEnabledExtensionNames = glfwExtensions;
  #ifndef NDEBUG
  createInfo.enabledLayerCount = availableValidationLayerCount;
  createInfo.ppEnabledLayerNames = (const char * const*)validationLayerNames;
  puts("Validation Layers Enabled");
  #else
  createInfo.enabledLayerCount = 0;
  createInfo.ppEnabledLayerNames = NULL;
  #endif
  VkInstance instance;
  VkResult result = vkCreateInstance(&createInfo, NULL, &instance);
  describeVkResult(result);
  // Deallocate Stuff Created for VkInstance creation
  for(u32 i = 0; i < availableValidationLayerCount; i++){
    free(validationLayerNames[i]);
  }
  free(validationLayerNames);
  free(availableValidationLayerPropertiesArray);

  if(result != VK_SUCCESS){
    puts("VkInstance Failed to be created.");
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

void describeVkResult(VkResult re){
  printf("Code: %d\n", re);
}
