#include "tools.h"
#include <stdio.h>
#include <vulkan/vulkan.h>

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
