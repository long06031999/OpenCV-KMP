cmake_minimum_required(VERSION 3.22.1)
project(opencv_processor C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Locate OpenCV Android SDK.
# Priority: OPENCV_ANDROID_SDK env var → opencv-android-sdk in project root.
if(DEFINED ENV{OPENCV_ANDROID_SDK})
    set(OPENCV_SDK_PATH "$ENV{OPENCV_ANDROID_SDK}")
else()
    get_filename_component(
        PROJECT_ROOT
        "${CMAKE_CURRENT_SOURCE_DIR}/../../../../"
        ABSOLUTE
    )
    set(OPENCV_SDK_PATH "${PROJECT_ROOT}/opencv-android-sdk")
endif()

set(OpenCV_STATIC ON)
set(OpenCV_DIR "${OPENCV_SDK_PATH}/sdk/native/jni")
find_package(OpenCV REQUIRED core imgproc imgcodecs)

add_library(opencv_processor SHARED opencv_jni.cpp)

target_include_directories(opencv_processor PRIVATE ${OpenCV_INCLUDE_DIRS})

target_link_libraries(opencv_processor
    ${OpenCV_LIBS}
    android
    log
    jnigraphics
)
