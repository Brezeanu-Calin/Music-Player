cmake_minimum_required(VERSION 3.22)

project(MusicPlayer VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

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
    PRODUCT_NAME "Music Player"
    ICON_BIG Resources/icon.png)

target_sources(MusicPlayer
    PRIVATE
        Source/Main.cpp
        Source/audio/EqFilters.cpp
        Source/audio/EqSettings.cpp
        Source/audio/Equaliser.cpp
        Source/audio/PlayerEngine.cpp
        Source/audio/SpectrumAnalyser.cpp
        Source/library/Library.cpp
        Source/library/LibraryStore.cpp
        Source/library/PlayQueue.cpp
        Source/ui/Dialogs.cpp
        Source/ui/EqGraph.cpp
        Source/ui/EqualiserView.cpp
        Source/ui/IconButton.cpp
        Source/ui/MainComponent.cpp
        Source/ui/NeonLookAndFeel.cpp
        Source/ui/PlaylistSidebar.cpp
        Source/ui/PlaylistView.cpp
        Source/ui/TransportBar.cpp)

target_include_directories(MusicPlayer PRIVATE Source)

target_link_libraries(MusicPlayer
    PRIVATE
        juce::juce_audio_devices
        juce::juce_audio_formats
        juce::juce_dsp
        juce::juce_gui_basics
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags)

juce_add_console_app(MusicPlayerTests)

target_sources(MusicPlayerTests
    PRIVATE
        Source/audio/EqFilters.cpp
        Source/audio/EqSettings.cpp
        Source/audio/Equaliser.cpp
        Source/library/Library.cpp
        Source/library/LibraryStore.cpp
        Source/library/PlayQueue.cpp
        Tests/EqualiserTests.cpp
        Tests/LibraryTests.cpp
        Tests/PlayQueueTests.cpp)

target_include_directories(MusicPlayerTests PRIVATE Source)

target_link_libraries(MusicPlayerTests
    PRIVATE
        juce::juce_audio_basics
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags)
