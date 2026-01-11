#ifndef TOOLS_H
#define TOOLS_H
#include <vulkan/vulkan.h>
#define alloc(count, type) ((type *)malloc(sizeof(type) * count))

VKAPI_ATTR VkBool32 VKAPI_CALL debug_callback(
  VkDebugUtilsMessageSeverityFlagBitsEXT message_severety,
  VkDebugUtilsMessageTypeFlagsEXT message_type,
  const VkDebugUtilsMessengerCallbackDataEXT* p_callback_data,
  void *p_user_data);
#endif
