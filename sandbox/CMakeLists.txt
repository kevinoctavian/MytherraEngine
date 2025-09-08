project(
  MyTherraSandbox
  VERSION 0.1.0
  DESCRIPTION "Game engine written in C++ for 2D and 3D games"
  HOMEPAGE_URL "https://github.com/kevinoctavian/MyTherraEngine"
  LANGUAGES C CXX)

set(CMAKE_CXX_STANDART 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_executable(sandbox src/main.cpp)
target_link_libraries(sandbox PRIVATE MytherraEngine)