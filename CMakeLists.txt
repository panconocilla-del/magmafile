cmake_minimum_required(VERSION 3.22)
project(MagmaDrive VERSION 1.0.0)

include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
    GIT_SHALLOW ON)
FetchContent_MakeAvailable(JUCE)

set(MAGMA_FORMATS VST3 Standalone)
if(APPLE)
    list(APPEND MAGMA_FORMATS AU)
endif()

juce_add_plugin(MagmaDrive
    COMPANY_NAME "Magma Audio"
    PLUGIN_MANUFACTURER_CODE Mgma
    PLUGIN_CODE Mgdr
    FORMATS ${MAGMA_FORMATS}
    PRODUCT_NAME "Magma Drive"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE)

target_sources(MagmaDrive PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
    Source/VolcanoScene.cpp)

target_compile_definitions(MagmaDrive PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(MagmaDrive
    PRIVATE juce::juce_audio_utils juce::juce_dsp
    PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_warning_flags)
