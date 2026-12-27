# string-machine as a WCLAP, see docs/dpf.md in circuit-forge
cmake_minimum_required(VERSION 3.25)
project(string-machine VERSION 0.1.1 LANGUAGES C CXX ASM)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CIRCUIT_FORGE "${CMAKE_CURRENT_LIST_DIR}/../../circuit-forge" CACHE PATH "circuit-forge checkout")

set(ROOT "${CMAKE_CURRENT_LIST_DIR}/..")
set(PLUGIN "${ROOT}/plugins/string-machine")
set(CIRCUIT_FORGE_DPF "${ROOT}/dpf")
include("${CIRCUIT_FORGE}/cmake/circuit-forge-dpf.cmake")

set(BUNDLE "${CMAKE_BINARY_DIR}/string-machine.wclap")
if(EMSCRIPTEN)
    add_executable(string-machine
        "${PLUGIN}/StringMachineUI.cpp"
        "${PLUGIN}/Artwork.cpp"
        "${ROOT}/sources/ui/components/KnobSkin.cpp"
        "${ROOT}/sources/ui/components/SkinSlider.cpp"
        "${ROOT}/sources/ui/components/SkinToggleButton.cpp"
        "${ROOT}/sources/ui/components/SkinTriggerButton.cpp"
        "${ROOT}/sources/ui/components/SkinIndicator.cpp"
        "${ROOT}/sources/ui/components/PlotView.cpp"
        "${ROOT}/sources/ui/components/PresetMenu.cpp"
        "${ROOT}/sources/ui/FontEngine.cpp"
        "${ROOT}/sources/ui/Cairo++.cpp"
        "${ROOT}/sources/dsp/AHDSREnvelope.cpp" # for its picture
        cairo/cairo.cpp)
    target_include_directories(string-machine PRIVATE cairo)
    circuit_forge_dpf_editor(string-machine BUNDLE "${BUNDLE}" INFO "${PLUGIN}/meta")
else()
    # Without -ffast-math, which the original's own build has: the guards against infinity and not-a-number need it off
    add_executable(string-machine
        "${PLUGIN}/StringMachinePlugin.cpp"
        "${ROOT}/sources/StringOsc.cpp"
        "${ROOT}/sources/StringSynth.cpp"
        "${ROOT}/sources/StringFilters.cpp"
        "${ROOT}/sources/SolinaChorusStereo.cpp"
        "${ROOT}/sources/MidiDefs.cpp"
        "${ROOT}/sources/bbd/bbd_line.cpp"
        "${ROOT}/sources/bbd/bbd_filter.cpp"
        "${ROOT}/sources/dsp/AHDSREnvelope.cpp"
        "${ROOT}/sources/dsp/Delay3PhaseStereo.cpp"
        "${ROOT}/sources/dsp/OnePoleFilter.cpp"
        "${ROOT}/gen/dsp/Delay3PhaseDigitalStereo.cpp"
        "${ROOT}/gen/dsp/LFO3PhaseDual.cpp"
        "${ROOT}/gen/dsp/StringFiltersHighshelf.cpp"
        "${ROOT}/gen/dsp/NoiseLFO.cpp"
        "${ROOT}/gen/dsp/PwmOscillator.cpp"
        "${ROOT}/gen/dsp/AsymWaveshaper.cpp")
    target_compile_definitions(string-machine PRIVATE WCLAP_DPF_VERSION="${PROJECT_VERSION}"
        WCLAP_DPF_DESCRIPTION="Emulation of an electronic string ensemble synthesizer")
    circuit_forge_dpf_module(string-machine BUNDLE "${BUNDLE}" INFO "${PLUGIN}/meta")
endif()
target_sources(string-machine PRIVATE "${PLUGIN}/StringMachineShared.cpp" "${PLUGIN}/StringMachinePresets.cpp")
target_include_directories(string-machine PRIVATE "${PLUGIN}" "${ROOT}/sources" "${ROOT}/gen"
    "${ROOT}/thirdparty/blink" "${ROOT}/thirdparty/pl_list")
