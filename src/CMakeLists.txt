file(GLOB Core_Source ${CMAKE_SOURCE_DIR}/src/Core/**/*.cpp)

message(${Core_Source})

add_library(MytherraEngine STATIC
  ${Core_Source}
  Main/Main.cpp
  Platform/Linux/DisplayManagerX11.cpp
  Platform/Linux/GLManagerX11.cpp
  Platform/Linux/OSLinux.cpp
)

target_include_directories(
  MytherraEngine PUBLIC
  ${CMAKE_SOURCE_DIR}/include

  PRIVATE
  glad # glad opengl core headers
)

target_link_libraries(
  MytherraEngine PRIVATE
  glad
)

if (WIN32)
  target_link_libraries(
    MytherraEngine PRIVATE
    glad_wgl
  )

  add_executable(${PROJECT_NAME}_windows Platform/Windows/Mytherra_windows.cpp)
elseif(UNIX)
  target_link_libraries(
    MytherraEngine PRIVATE
    glad_egl
    glad_glx
    X11 
  )

  add_executable(linux_x64_debug Platform/Linux/Mytherra_linux.cpp)
  target_include_directories(
    linux_x64_debug PUBLIC
    MytherraEngine
  )
  target_link_libraries(
    linux_x64_debug PRIVATE
    MytherraEngine
  )
else()
  message(FATAL_ERROR "Unsupported platform")
endif()

message(STATUS "MytherraEngine library added")
