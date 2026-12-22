cmake_minimum_required(VERSION 3.22)

project(MusicPlayer VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        9.0.7
    GIT_SHALLOW    TRUE)

FetchContent_MakeAvailable(JUCE)

juce_add_gui_app(MusicPlayer
    PRODUCT_NAME "Music Player")

target_sources(MusicPlayer
    PRIVATE
        Source/Main.cpp
        Source/audio/PlayerEngine.cpp
        Source/ui/MainComponent.cpp
        Source/ui/TransportBar.cpp)

target_include_directories(MusicPlayer PRIVATE Source)

target_link_libraries(MusicPlayer
    PRIVATE
        juce::juce_audio_devices
        juce::juce_audio_formats
        juce::juce_gui_basics
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags)