cmake_minimum_required(VERSION 3.22)

option(QUEST "Build for Quest" ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include")

add_compile_options(-frtti -fexceptions -fvisibility=hidden -fPIE -fPIC)

include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/utils.cmake")
include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/qpm.cmake")

if(CMAKE_BUILD_TYPE STREQUAL "RELEASE" OR CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo" OR CMAKE_BUILD_TYPE STREQUAL "MinSizeRel")
  add_compile_options(-O3 -flto)
  set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE)
endif()

if(CMAKE_BUILD_TYPE STREQUAL "DEBUG" OR CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
  add_compile_options(-g)
endif()

if(QUEST)
  include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/targets/quest.cmake")
endif()

include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/strip.cmake")

project(BurnMarks VERSION ${PACKAGE_VERSION})
add_compile_definitions(MOD_ID="${CMAKE_PROJECT_NAME}" VERSION="${CMAKE_PROJECT_VERSION}")
set(COMPILE_ID ${CMAKE_PROJECT_NAME})

RECURSE_FILES(cpp_file_list ${SOURCE_DIR}/*.cpp)
RECURSE_FILES(c_file_list ${SOURCE_DIR}/*.c)

add_library(${CMAKE_PROJECT_NAME} SHARED ${cpp_file_list} ${c_file_list})
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE -llog)
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE ${INCLUDE_DIR} ${SHARED_DIR})

RECURSE_FILES(inline_hook_c ${EXTERN_DIR}/includes/beatsaber-hook/shared/inline-hook/*.c)
RECURSE_FILES(inline_hook_cpp ${EXTERN_DIR}/includes/beatsaber-hook/shared/inline-hook/*.cpp)
target_sources(${COMPILE_ID} PRIVATE ${inline_hook_c} ${inline_hook_cpp})