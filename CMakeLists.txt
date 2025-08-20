cmake_minimum_required(VERSION 3.22)

# Explicitly set compilers for Mac if needed
if(APPLE AND NOT CMAKE_C_COMPILER)
    set(CMAKE_C_COMPILER "/usr/bin/clang")
    set(CMAKE_CXX_COMPILER "/usr/bin/clang++")
endif()

project(VocalSaturatorPro VERSION 1.0.0 LANGUAGES C CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Configure for Mac builds
if(APPLE)
    set(CMAKE_OSX_DEPLOYMENT_TARGET "10.13" CACHE STRING "Minimum OS X deployment version")
    set(CMAKE_OSX_ARCHITECTURES "x86_64;arm64" CACHE STRING "Build architectures for Mac")
endif()

# Disable JUCE extras to avoid build issues
set(JUCE_BUILD_EXTRAS OFF CACHE BOOL "Build JUCE extras")
set(JUCE_BUILD_EXAMPLES OFF CACHE BOOL "Build JUCE examples")

# Add JUCE framework
add_subdirectory(JUCE)

# Create the audio plugin
juce_add_plugin(VocalSaturatorPro
    COMPANY_NAME "AudioDev Studio"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE ADEV
    PLUGIN_CODE VcSt
    FORMATS VST3 AU
    PRODUCT_NAME "VocalSaturator Pro"
    BUNDLE_ID com.audiodevstudio.vocalsaturatorpro
    PLUGIN_NAME "VocalSaturator Pro"
    PLUGIN_DESCRIPTION "Professional vocal saturation with 8 algorithms"
    PLUGIN_VERSION "1.0.0"
    VST3_CATEGORIES "Fx" "Distortion"
    AU_MAIN_TYPE "kAudioUnitType_Effect"
)

# Add all source files
target_sources(VocalSaturatorPro
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
        Source/DSP/SaturationProcessor.cpp
        Source/LookAndFeel/LookAndFeel.cpp
        Source/Components/KnobComponent.cpp
        Source/Components/VUMeter.cpp
        Source/Components/SaturationVisualization.cpp
        Source/Parameters.h
)

# Plugin compile definitions
target_compile_definitions(VocalSaturatorPro
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
        JUCE_REPORT_APP_USAGE=0
        JUCE_STRICT_REFCOUNTEDPOINTER=1
        JUCE_USE_CUSTOM_PLUGIN_STANDALONE_APP=0
        JUCE_MODAL_LOOPS_PERMITTED=0
        JUCE_COREGRAPHICS_DRAW_ASYNC=1
)

# Link required JUCE modules
target_link_libraries(VocalSaturatorPro
    PRIVATE
        juce::juce_audio_utils
        juce::juce_audio_processors
        juce::juce_dsp
        juce::juce_gui_basics
        juce::juce_graphics
        juce::juce_core
        juce::juce_data_structures
        juce::juce_events
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

# Include directories
target_include_directories(VocalSaturatorPro
    PRIVATE
        Source
)

# Mac-specific settings
if(APPLE)
    # Set bundle properties for AU and VST3
    set_target_properties(VocalSaturatorPro PROPERTIES
        BUNDLE TRUE
        BUNDLE_EXTENSION "component"
        MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/JUCE/extras/AudioPluginHost/Source/Info.plist"
    )
    
    # Link Mac frameworks
    target_link_libraries(VocalSaturatorPro PRIVATE
        "-framework Accelerate"
        "-framework AudioToolbox"
        "-framework AudioUnit"
        "-framework CoreAudio"
        "-framework CoreMIDI"
        "-framework Cocoa"
        "-framework Carbon"
        "-framework QuartzCore"
        "-framework Metal"
        "-framework MetalKit"
    )
endif()

# Compiler flags
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|AppleClang")
    target_compile_options(VocalSaturatorPro PRIVATE
        -Wall
        -Wextra
        -Wno-unused-parameter
        -Wno-missing-field-initializers
        -Wno-sign-compare
        -Wno-switch-enum
        -Wno-unused-variable
        -Wno-deprecated-declarations
        -Wno-multichar
        -Wno-reorder
    )
endif()