#======================================
# Glad Library
#======================================
add_library(glad STATIC glad/src/gl.c)
target_include_directories(glad PUBLIC glad/include)

add_library(glad_gles2 STATIC glad/src/gles2.c)
target_include_directories(glad_gles2 PUBLIC glad/include)

if(UNIX)
add_library(glad_egl STATIC glad/src/egl.c)
target_include_directories(glad_egl PUBLIC glad/include)

add_library(glad_glx STATIC glad/src/glx.c)
target_include_directories(glad_glx PUBLIC glad/include)
endif()

if (WIN32)
add_library(glad_wgl STATIC glad/src/wgl.c)
target_include_directories(glad_wgl PUBLIC glad/include)
endif()

message(STATUS "GLAD library added")
#======================================
