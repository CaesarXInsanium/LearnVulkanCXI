#ifndef VKHELPER_H
#define VKHELPER_H
// lots of helper functions to deal with vulkan API
struct ValidationLayerNameArray{
  char **names;
  size_t count;
};

void vkcreateinfo_val_layers(VkInstanceCreateInfo *info);

// TODO extensions

void describeVkResult(VkResult re);

VKAPI_ATTR VkBool32 VKAPI_CALL debug_callback(
  VkDebugUtilsMessageSeverityFlagBitsEXT message_severety,
  VkDebugUtilsMessageTypeFlagsEXT message_type,
  const VkDebugUtilsMessengerCallbackDataEXT* p_callback_data,
  void *p_user_data);

bool is_device_suitable(VkPhysicalDevice device);

#endif
