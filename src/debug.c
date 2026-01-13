#include "tools.h"
#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <vulkan/vulkan.h>
#include <string.h>
#include <stdbool.h>

VKAPI_ATTR VkBool32 VKAPI_CALL
debug_callback(VkDebugUtilsMessageSeverityFlagBitsEXT message_severety,
               VkDebugUtilsMessageTypeFlagsEXT message_type,
               const VkDebugUtilsMessengerCallbackDataEXT *p_callback_data,
               void *p_user_data) {
  fprintf(stderr, "Validation Error: %s\n", p_callback_data->pMessage);
  fprintf(stderr, "severety: %p\n", (void *)&message_severety);
  fprintf(stderr, "type: %p\n", (void *)&message_type);
  fprintf(stderr, "type: %p\n", (void *)p_user_data);
  return VK_FALSE;
}

void vkcreateinfo_val_layers(VkInstanceCreateInfo *info){
  // Validation Layers
  u32 availableValidationLayerCount = 0;
  vkEnumerateInstanceLayerProperties(&availableValidationLayerCount, NULL); // count how many layers
  VkLayerProperties* availableValidationLayerPropertiesArray = calloc(availableValidationLayerCount, sizeof(VkLayerProperties) );
  vkEnumerateInstanceLayerProperties(&availableValidationLayerCount,
      availableValidationLayerPropertiesArray); // copy everything to availableValidationLayerPropertiesArray

  printf("Validation  Layers Available: %d\n", availableValidationLayerCount);
  //TODO dangling pointers. hopefully we don't call this function too much
  char** validationLayerNames = (char**)calloc(availableValidationLayerCount, sizeof(char*) );
  for (u32 i = 0; i < availableValidationLayerCount; i++) {
    VkLayerProperties layer = availableValidationLayerPropertiesArray[i];
    u32 size_len = strlen(layer.layerName);
    validationLayerNames[i] = (char*)malloc(size_len);
    strcpy(validationLayerNames[i], layer.layerName);
    printf("Layer: %s\n", layer.layerName);
  }
  free(availableValidationLayerPropertiesArray);
  info->enabledLayerCount = availableValidationLayerCount;
  info->ppEnabledLayerNames = (const char *const *)validationLayerNames;
}

bool is_device_suitable(VkPhysicalDevice device){
  // TODO actually try to sort this out
  // TODO pick the best GPU available
  UNUSED(device);
  return true;
}
