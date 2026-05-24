cmake_minimum_required(VERSION 4.3)

project(xxxyeta)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(IMGUI_PATH ${CMAKE_CURRENT_SOURCE_DIR}/imgui)
file(GLOB IMGUI ${IMGUI_PATH}/*.cpp)

set(SDK_PATH ${CMAKE_CURRENT_SOURCE_DIR}/sdk)
file(GLOB SDK ${SDK_PATH}/*.cpp)

set(UTILS_PATH ${CMAKE_CURRENT_SOURCE_DIR}/utils)
file(GLOB UTILS ${UTILS_PATH}/*.cpp)

file(GLOB SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp)
include_directories(${CMAKE_CURRENT_SOURCE_DIR})

add_executable(
  ${CMAKE_PROJECT_NAME}
  WIN32
  ${SOURCES}
  ${SDK}
  ${UTILS}
  ${IMGUI}
)

target_link_libraries(
  ${CMAKE_PROJECT_NAME}
  PRIVATE
  dxgi.lib
  d3d11.lib
  dxguid.lib
  ntdll.lib
  winhttp.lib
)

set_target_properties(
  ${CMAKE_PROJECT_NAME}
  PROPERTIES
  CXX_VISIBILITY_PRESET hidden
  VISIBILITY_INLINES_HIDDEN ON
  CXX_EXTENSIONS OFF
)

target_compile_options(
  ${CMAKE_PROJECT_NAME}
  PUBLIC
  -DNDEBUG
)