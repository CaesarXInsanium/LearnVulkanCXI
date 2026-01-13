#include <GLFW/glfw3.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vulkan/vulkan.h>

#include "app.h"
#include "common.h"
#include "tools.h"
#include "vkhelper.h"

int main(void)
{
  AppConfig config;
  config.width = 800;
  config.height = 600;
  config.name = "Vulkan Window";

  App app;
  app_init(&app, config);

  // Vulkan Extensions.
  u32 extensionCount = 0;
  // use vkEnumerateInstanceExtensionProperties to filter and select by hand
  // use the code for adding validation layers.
  // glfw extensions are good enough
  const char** glfwExtensions = glfwGetRequiredInstanceExtensions(&extensionCount);

  // VULKAN
  VkApplicationInfo appInfo;
  appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
  appInfo.pApplicationName = "LearningVulkan";
  appInfo.applicationVersion = VK_MAKE_VERSION(0, 0, 1);
  appInfo.pEngineName = "No Engine";
  appInfo.engineVersion = VK_MAKE_VERSION(0, 0, 1);
  appInfo.apiVersion = VK_API_VERSION_1_3;
  appInfo.pNext = NULL;

  VkInstanceCreateInfo create_info;
  create_info.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
  create_info.pNext = NULL;
  create_info.flags = 0;
  create_info.pApplicationInfo = &appInfo;
  // extensions
  create_info.enabledExtensionCount = extensionCount;
  create_info.ppEnabledExtensionNames = glfwExtensions;
  // validation layers
  vkcreateinfo_val_layers(&create_info);

  // Instance creation
  VkInstance instance;
  VkResult result = vkCreateInstance(&create_info, NULL, &instance);
  describeVkResult(result);
  
  if (result != VK_SUCCESS) {
    puts("VkInstance Failed to be created.");
    goto cleanup;
  }
  
  //Physical Device
  VkPhysicalDevice physical_device = VK_NULL_HANDLE;
  u32 device_count = 0;
  vkEnumeratePhysicalDevices(instance, &device_count, NULL);
  VkPhysicalDevice *available_devices = calloc(device_count, sizeof(VkPhysicalDevice));
  for(u32 i = 0; i < device_count ; i++){
    if (is_device_suitable(available_devices[i])){
      physical_device = available_devices[i];
      break;
    }
  }
  if (physical_device == VK_NULL_HANDLE){
    puts("Failed to find Valid GPU");
    goto cleanup;
  }

  // TODO set window callback
  // TODO clear color
  // TODO set resize callback
  // MAIN LOOP
  while (!glfwWindowShouldClose(app.window)) {
    glfwPollEvents();
    process_input(app.window);
    // for now this function sets the window to should close
    // TODO set focused window
  }
cleanup:
  // (instance, allocatorCallbacks)
  vkDestroyInstance(instance, NULL);
  glfwDestroyWindow(app.window);
  glfwTerminate();
  return EXIT_SUCCESS;
}

void describeVkResult(VkResult re) { printf("Code: %d\n", re); }
