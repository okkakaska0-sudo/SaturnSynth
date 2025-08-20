cmake_minimum_required(VERSION 3.22)

project(VocalSaturatorPro VERSION 1.0.0)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add JUCE
add_subdirectory(JUCE)

# Create plugin target with full GUI support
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
    FORMATS AU VST3
    PRODUCT_NAME "VocalSaturator Pro"
    BUNDLE_ID com.audiodevstudio.vocalsaturatorpro
    PLUGIN_NAME "VocalSaturator Pro"
    PLUGIN_DESCRIPTION "Professional vocal saturation with 8 algorithms"
    PLUGIN_VERSION "1.0.0"
    VST3_CATEGORIES "Fx" "Distortion"
    AU_MAIN_TYPE "kAudioUnitType_Effect"
    AU_SANDBOX_SAFE TRUE
)

# All source files for complete plugin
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

# Compile definitions for Mac plugin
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
)

# Link libraries for full plugin with GUI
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

# macOS specific settings for AU and VST3
if(APPLE)
    set_target_properties(VocalSaturatorPro PROPERTIES
        XCODE_ATTRIBUTE_MACOSX_DEPLOYMENT_TARGET "10.15"
        XCODE_ATTRIBUTE_CLANG_ENABLE_OBJC_ARC YES
        XCODE_ATTRIBUTE_CODE_SIGN_IDENTITY ""
        XCODE_ATTRIBUTE_CODE_SIGNING_REQUIRED NO
    )
    
    # Enable both AU and VST3 for Mac
    target_compile_definitions(VocalSaturatorPro PUBLIC
        JucePlugin_Build_VST3=1
        JucePlugin_Build_AU=1
        JucePlugin_Build_Standalone=0
    )
endif()

# Linux settings (for testing compilation only - won't produce Mac plugins)
if(UNIX AND NOT APPLE)
    target_compile_definitions(VocalSaturatorPro PUBLIC
        JucePlugin_Build_VST3=1
        JucePlugin_Build_AU=0
        JucePlugin_Build_Standalone=0
    )
    
    set_target_properties(VocalSaturatorPro PROPERTIES
        POSITION_INDEPENDENT_CODE ON
    )
endif()

# Compiler-specific options
if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" OR CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
    target_compile_options(VocalSaturatorPro PRIVATE
        -Wall
        -Wextra
        -Wno-unused-parameter
        -Wno-missing-field-initializers
        -Wno-sign-compare
        -Wno-switch-enum
    )
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(VocalSaturatorPro PRIVATE
        -Wall
        -Wextra
        -Wno-unused-parameter
        -Wno-missing-field-initializers
        -Wno-sign-compare
        -Wno-switch-enum
        -Wno-unused-variable
        -Wno-unused-but-set-variable
    )
endif()