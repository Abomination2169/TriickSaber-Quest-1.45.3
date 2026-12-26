cmake_minimum_required(VERSION 3.25)
file(READ "${CMAKE_CURRENT_SOURCE_DIR}/qpm2.json" QPM_MANIFEST)
string(JSON COMPILE_ID GET "${QPM_MANIFEST}" id)
string(JSON MOD_VERSION GET "${QPM_MANIFEST}" version)
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
  if(NOT DEFINED CMAKE_ANDROID_NDK)
    if(DEFINED ENV{ANDROID_NDK_HOME})
      set(CMAKE_ANDROID_NDK "$ENV{ANDROID_NDK_HOME}")
    elseif(DEFINED ENV{ANDROID_NDK_LATEST_HOME})
      set(CMAKE_ANDROID_NDK "$ENV{ANDROID_NDK_LATEST_HOME}")
    else()
      message(FATAL_ERROR "Run qpm2 ndk resolve or set ANDROID_NDK_HOME before building")
    endif()
  endif()
  file(TO_CMAKE_PATH "${CMAKE_ANDROID_NDK}" CMAKE_ANDROID_NDK)
  set(CMAKE_TOOLCHAIN_FILE "${CMAKE_ANDROID_NDK}/build/cmake/android.toolchain.cmake")
endif()
set(ANDROID_PLATFORM 24)
set(ANDROID_ABI arm64-v8a)
set(ANDROID_STL c++_static)
set(ANDROID_USE_LEGACY_TOOLCHAIN_FILE OFF)
project(${COMPILE_ID})
include(cmake/qpm-toolchain.cmake)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
file(GLOB_RECURSE cpp_file_list CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
file(GLOB_RECURSE c_file_list CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c")
add_library(${COMPILE_ID} SHARED ${cpp_file_list} ${c_file_list})
target_include_directories(${COMPILE_ID} PRIVATE include shared)
target_compile_definitions(${COMPILE_ID} PRIVATE MOD_ID="${COMPILE_ID}" VERSION="${MOD_VERSION}")
target_compile_options(${COMPILE_ID} PRIVATE -frtti -fexceptions -fvisibility=hidden -fPIE -fPIC -O3)
target_link_libraries(${COMPILE_ID} PRIVATE log)
qpm_apply_toolchain(${COMPILE_ID})
file(GLOB_RECURSE inline_hook_c CONFIGURE_DEPENDS extern/includes/beatsaber-hook/shared/inline-hook/*.c)
file(GLOB_RECURSE inline_hook_cpp CONFIGURE_DEPENDS extern/includes/beatsaber-hook/shared/inline-hook/*.cpp)
if(inline_hook_c OR inline_hook_cpp)
  target_sources(${COMPILE_ID} PRIVATE ${inline_hook_c} ${inline_hook_cpp})
endif()

# Keep an unstripped copy for native crash-symbolication, but package only
# the stripped runtime library. This mirrors the 1.45.3 release build.
add_custom_command(TARGET ${COMPILE_ID} POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_BINARY_DIR}/debug"
  COMMAND ${CMAKE_COMMAND} -E copy
          "$<TARGET_FILE:${COMPILE_ID}>"
          "${CMAKE_BINARY_DIR}/debug/$<TARGET_FILE_NAME:${COMPILE_ID}>"
  COMMAND "${CMAKE_STRIP}" --strip-all "$<TARGET_FILE:${COMPILE_ID}>"
  COMMENT "Preserve debug symbols and strip packaged native library"
  VERBATIM
)
