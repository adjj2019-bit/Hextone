# HEXTONE native apps (Windows and iPhone). Built free on GitHub's machines: see .github/workflows/native.yml
cmake_minimum_required(VERSION 3.22)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()
project(HEXTONE VERSION 2.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

include(FetchContent)
# JUCE 8 (app, audio devices, web view), the official NAM core for captures, and Eigen for NAM. Pinned versions.
FetchContent_Declare(juce URL https://github.com/juce-framework/JUCE/archive/refs/tags/8.0.15.tar.gz)
FetchContent_Declare(namcore URL https://github.com/sdatkinson/NeuralAmpModelerCore/archive/98e6836298529c130241c3a54fc990a2c841f3ec.tar.gz
                     SOURCE_SUBDIR no-cmake-here)
FetchContent_Declare(eigen URL https://github.com/PX4/eigen/archive/e7248b26a1ed53fa030c5c459f7ea095dfd276ac.tar.gz
                     SOURCE_SUBDIR no-cmake-here)
FetchContent_MakeAvailable(juce namcore eigen)

juce_add_gui_app(HEXTONE
    PRODUCT_NAME "HEXTONE"
    VERSION 2.1.0
    COMPANY_NAME "Dave Smethurst"
    BUNDLE_ID "io.github.adjj2019bit.hextone"
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/app/icon.png"
    NEEDS_WEBVIEW2 TRUE
    MICROPHONE_PERMISSION_ENABLED TRUE
    MICROPHONE_PERMISSION_TEXT "HEXTONE listens to your guitar through your amp or audio interface."
    BACKGROUND_AUDIO_ENABLED TRUE
    FILE_SHARING_ENABLED TRUE
    IPHONE_SCREEN_ORIENTATIONS UIInterfaceOrientationPortrait
    TARGETED_DEVICE_FAMILY "1,2"
    REQUIRES_FULL_SCREEN TRUE)

# The HEXTONE screens, served to the web view from inside the app
juce_add_binary_data(HxWebData SOURCES web/index.html web/hxbridge.js)

file(GLOB_RECURSE NAM_SOURCES CONFIGURE_DEPENDS "${namcore_SOURCE_DIR}/NAM/*.cpp")

target_sources(HEXTONE PRIVATE app/Main.cpp engine/hx_engine.cpp ${NAM_SOURCES})
if(CMAKE_SYSTEM_NAME STREQUAL "iOS")
    target_sources(HEXTONE PRIVATE app/IosAudio.mm)
endif()

target_include_directories(HEXTONE PRIVATE
    engine
    "${namcore_SOURCE_DIR}"
    "${namcore_SOURCE_DIR}/Dependencies"
    "${namcore_SOURCE_DIR}/Dependencies/nlohmann"
    "${eigen_SOURCE_DIR}")

target_compile_definitions(HEXTONE PRIVATE
    JUCE_WEB_BROWSER=1
    JUCE_USE_CURL=0
    JUCE_USE_WIN_WEBVIEW2_WITH_STATIC_LINKING=1
    JUCE_DISPLAY_SPLASH_SCREEN=0
    JUCE_ASIO=1
    NAM_SAMPLE_FLOAT
    NOMINMAX
    _USE_MATH_DEFINES)

if(MSVC)
    target_compile_options(HEXTONE PRIVATE /bigobj /utf-8)
endif()

target_link_libraries(HEXTONE PRIVATE
    HxWebData
    juce::juce_gui_extra
    juce::juce_audio_utils
    juce::juce_recommended_config_flags)
