project(
  'vulkan_learning',
  'c',
  version: '0.1',
  default_options : [
    'warning_level=3',
    'werror=true',
    'buildtype=debug',
    'debug=true',
    'c_std=gnu18'
  ]
)

deps = [
  dependency('glfw3'),
  dependency('cglm'),
  dependency('vulkan')
]

sources = [
  'src/main.c',
  'src/debug.c',
  'src/app.c'
]

vk = executable(
  'vk',
  sources,
  install: false,
  dependencies: deps,
  include_directories: include_directories('include')
)
