cmake_minimum_required(VERSION 3.22)

if(NOT DEFINED NOTE2FREQ_VERSION)
    set(NOTE2FREQ_VERSION "1.0.0")
endif()

project(Note2Freq VERSION ${NOTE2FREQ_VERSION})

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(APPLE)
    set(CMAKE_OSX_DEPLOYMENT_TARGET 10.13 CACHE STRING "Minimum macOS deployment target")
    set(CMAKE_OSX_ARCHITECTURES arm64 CACHE STRING "Build architecture")
endif()

add_subdirectory(JUCE)

juce_add_plugin(Note2Freq
    COMPANY_NAME "Leigh Pierce"
    BUNDLE_ID "com.LeighPierce.Note2Freq"
    PLUGIN_MANUFACTURER_CODE Manu
    PLUGIN_CODE Nf8x
    FORMATS AU VST3
    VST3_CATEGORIES Tools
    PRODUCT_NAME "Note2Freq"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

target_sources(Note2Freq PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)

juce_generate_juce_header(Note2Freq)

target_compile_definitions(Note2Freq PUBLIC
    JUCE_STRICT_REFCOUNTEDPOINTER=1
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_USE_CUSTOM_PLUGIN_STANDALONE_APP=0
    JUCE_DISPLAY_SPLASH_SCREEN=0
    JUCE_REPORT_APP_USAGE=0
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_LOAD_CURL_SYMBOLS_LAZILY=0
)

target_link_libraries(Note2Freq PRIVATE
    juce::juce_audio_utils
    juce::juce_audio_processors
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
