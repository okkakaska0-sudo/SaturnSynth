cmake_minimum_required(VERSION 3.22)

project(VocalSaturatorPro VERSION 1.0.0)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Override JUCE paths configuration to avoid X11 build dependency
set(JUCE_BUILD_EXTRAS OFF)
set(JUCE_BUILD_EXAMPLES OFF)

# Add JUCE as subdirectory but skip problematic tools
add_subdirectory(JUCE EXCLUDE_FROM_ALL)

# Create the audio plugin target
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
    FORMATS VST3
    PRODUCT_NAME "VocalSaturator Pro"
    BUNDLE_ID com.audiodevstudio.vocalsaturatorpro
    PLUGIN_NAME "VocalSaturator Pro"
    PLUGIN_DESCRIPTION "Professional vocal saturation with 8 algorithms"
    PLUGIN_VERSION "1.0.0"
    VST3_CATEGORIES "Fx" "Distortion"
)

# Source files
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

# Find system X11 libraries and headers
find_package(PkgConfig QUIET)
if(PkgConfig_FOUND)
    pkg_check_modules(X11 x11)
endif()

# Fallback: manually find X11 in Nix environment
if(NOT X11_FOUND)
    # Try to find X11 libraries in nix store
    execute_process(
        COMMAND find /nix/store -name "libX11.so*" -type f
        OUTPUT_VARIABLE X11_LIBS_SEARCH
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
    )
    
    if(X11_LIBS_SEARCH)
        string(REGEX REPLACE "/[^/]*$" "" X11_LIB_DIR ${X11_LIBS_SEARCH})
        get_filename_component(X11_INCLUDE_PARENT ${X11_LIB_DIR} DIRECTORY)
        set(X11_INCLUDE_DIR "${X11_INCLUDE_PARENT}/include")
        
        if(EXISTS "${X11_INCLUDE_DIR}/X11/Xlib.h")
            set(X11_INCLUDE_DIRS ${X11_INCLUDE_DIR})
            set(X11_LIBRARIES "-L${X11_LIB_DIR}" "-lX11")
            set(X11_FOUND TRUE)
            message(STATUS "Found X11 manually: ${X11_INCLUDE_DIR}")
        endif()
    endif()
endif()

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
        JUCE_JACK=0
        JUCE_ALSA=1
        LINUX=1
)

# Link libraries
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

# Add X11 support if found
if(X11_FOUND)
    target_include_directories(VocalSaturatorPro PRIVATE ${X11_INCLUDE_DIRS})
    target_link_libraries(VocalSaturatorPro PRIVATE ${X11_LIBRARIES})
    message(STATUS "X11 support enabled for VocalSaturatorPro")
endif()

# Add system libraries
target_link_libraries(VocalSaturatorPro PRIVATE
    asound
    pthread
    rt
    dl
    freetype
)

# Compiler flags
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(VocalSaturatorPro PRIVATE
        -Wall
        -Wextra
        -Wno-unused-parameter
        -Wno-missing-field-initializers
        -Wno-sign-compare
        -Wno-switch-enum
        -Wno-unused-variable
        -Wno-unused-but-set-variable
        -Wno-deprecated-declarations
        -Wno-multichar
        -Wno-reorder
    )
endif()

# Set properties
set_target_properties(VocalSaturatorPro PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)