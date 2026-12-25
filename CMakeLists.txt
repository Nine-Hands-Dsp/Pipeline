cmake_minimum_required(VERSION 3.22)

# macOS : binaire universel (Apple Silicon + Intel), macOS 10.13 minimum (a fixer AVANT project())
if(APPLE)
  set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "" FORCE)
  set(CMAKE_OSX_DEPLOYMENT_TARGET "10.13" CACHE STRING "" FORCE)
endif()

project(Pipeline VERSION 1.10.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Windows : runtime C++ statique (pas de redistribuable Visual C++ a installer)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# JUCE : dossier local si JUCE_DIR est fourni, sinon telechargement automatique
set(JUCE_DIR "" CACHE PATH "Copie locale de JUCE (optionnel)")
if(JUCE_DIR AND EXISTS "${JUCE_DIR}/CMakeLists.txt")
  add_subdirectory(${JUCE_DIR} JUCE)
elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/JUCE/CMakeLists.txt")
  add_subdirectory(JUCE)                 # dossier JUCE/ a cote de CMakeLists.txt
else()
  include(FetchContent)
  # archive zip (sans git : le clonage par FetchContent echoue sur certains PC)
  FetchContent_Declare(JUCE
    URL https://github.com/juce-framework/JUCE/archive/refs/tags/8.0.15.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
  FetchContent_MakeAvailable(JUCE)
endif()

# visuel integre au plugin (aucun fichier externe a l'execution)
juce_add_binary_data(PipelineAssets SOURCES
  background.png controls.png glow_led.png led_on.png NineHandsLogo.svg PipelineWaves.svg
  assets/knob/knob_shadow.png assets/knob/knob_crown_strip.png assets/knob/knob_cap.png assets/knob/knob_marker.png
  assets/knob/knob_marker_nodot.png assets/knob/knob_highlight.png
  assets/fonts/Poppins-Medium.ttf assets/fonts/Poppins-Bold.ttf assets/fonts/Poppins-Light.ttf
  assets/fonts/BarlowCondensed-SemiBold.ttf assets/fonts/BarlowCondensed-Bold.ttf)
set_target_properties(PipelineAssets PROPERTIES POSITION_INDEPENDENT_CODE TRUE)

juce_add_plugin(Pipeline
  COMPANY_NAME "Nine Hands DSP"
  PLUGIN_MANUFACTURER_CODE Wiga
  PLUGIN_CODE WgPl
  BUNDLE_ID com.studiowiga.pipeline
  FORMATS VST3
  VST3_CATEGORIES Fx Modulation
  PRODUCT_NAME "Pipeline"
  VERSION ${PROJECT_VERSION}
  DESCRIPTION "8-mode pitch vibrato - single pedal format"
  IS_SYNTH FALSE
  NEEDS_MIDI_INPUT TRUE
  NEEDS_MIDI_OUTPUT FALSE
  IS_MIDI_EFFECT FALSE
  EDITOR_WANTS_KEYBOARD_FOCUS FALSE
  COPY_PLUGIN_AFTER_BUILD FALSE)

target_sources(Pipeline PRIVATE PluginProcessor.cpp PluginEditor.cpp)


# verrou de taille de la fenetre du DAW (jamais sous 60 %, jamais au-dela de 150 %)
if(APPLE)
  target_sources(Pipeline PRIVATE WindowMinSize.mm)
  target_link_libraries(Pipeline PRIVATE "-framework Cocoa")
else()
  target_sources(Pipeline PRIVATE WindowMinSize.cpp)
endif()
if(WIN32)
  target_link_libraries(Pipeline PRIVATE comctl32 user32)
endif()
if(MSVC)
  target_compile_options(Pipeline PRIVATE /utf-8)
endif()

target_compile_definitions(Pipeline PUBLIC
  JUCE_WEB_BROWSER=0
  JUCE_USE_CURL=0
  JUCE_VST3_CAN_REPLACE_VST2=0
  JUCE_DISPLAY_SPLASH_SCREEN=0)

target_link_libraries(Pipeline
  PRIVATE
    PipelineAssets
    juce::juce_audio_utils
  PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags)
