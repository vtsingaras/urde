# Android toolchain file for Metaforce
# Based on official Android NDK toolchain

set(CMAKE_SYSTEM_NAME Android)
set(CMAKE_SYSTEM_VERSION 24)
set(CMAKE_ANDROID_API 24)
set(CMAKE_ANDROID_API_MIN 24)

# Set Android ABI
if(NOT ANDROID_ABI)
    set(ANDROID_ABI arm64-v8a)
endif()

# Set Android NDK
if(NOT ANDROID_NDK)
    if(DEFINED ENV{ANDROID_NDK})
        set(ANDROID_NDK $ENV{ANDROID_NDK})
    elseif(DEFINED ENV{ANDROID_NDK_HOME})
        set(ANDROID_NDK $ENV{ANDROID_NDK_HOME})
    else()
        message(FATAL_ERROR "ANDROID_NDK not set. Please set ANDROID_NDK environment variable or pass -DANDROID_NDK=<path>")
    endif()
endif()

# Validate NDK path
if(NOT EXISTS "${ANDROID_NDK}")
    message(FATAL_ERROR "Android NDK not found at: ${ANDROID_NDK}")
endif()

# Set Android STL
if(NOT ANDROID_STL)
    set(ANDROID_STL c++_shared)
endif()

# Set Android platform
if(NOT ANDROID_PLATFORM)
    set(ANDROID_PLATFORM android-${CMAKE_ANDROID_API})
endif()

# Use NDK's toolchain file
set(CMAKE_TOOLCHAIN_FILE "${ANDROID_NDK}/build/cmake/android.toolchain.cmake" CACHE FILEPATH "Android toolchain file")

# Android-specific settings
set(ANDROID TRUE)
set(UNIX TRUE)
set(LINUX TRUE)

# Compiler flags
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fPIC")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fPIC -std=c++20 -frtti -fexceptions")

# Disable features not available on Android
set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build shared libraries" FORCE)

# Android-specific definitions
add_definitions(-DANDROID -D__ANDROID__)
