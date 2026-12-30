# One of the Mini-Series as a WCLAP, CIRCUIT_FORGE_BUNDLE says which: 3-band-eq, 3-band-splitter or ping-pong-pan.
# See docs/dpf.md in circuit-forge.
cmake_minimum_required(VERSION 3.25)
project(mini-series VERSION 1.0.0 LANGUAGES C CXX ASM)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CIRCUIT_FORGE "${CMAKE_CURRENT_LIST_DIR}/../../circuit-forge" CACHE PATH "circuit-forge checkout")
set(CIRCUIT_FORGE_BUNDLE "3-band-eq" CACHE STRING "Which plugin")

set(ROOT "${CMAKE_CURRENT_LIST_DIR}/..")
set(CIRCUIT_FORGE_DPF "${ROOT}/dpf")
include("${CIRCUIT_FORGE}/cmake/circuit-forge-dpf.cmake")

if(CIRCUIT_FORGE_BUNDLE STREQUAL "3-band-eq")
    set(NAME 3BandEQ)
elseif(CIRCUIT_FORGE_BUNDLE STREQUAL "3-band-splitter")
    set(NAME 3BandSplitter)
elseif(CIRCUIT_FORGE_BUNDLE STREQUAL "ping-pong-pan")
    set(NAME PingPongPan)
else()
    message(FATAL_ERROR "No plugin is called ${CIRCUIT_FORGE_BUNDLE}")
endif()

# its description, as in port.toml
file(READ "${CMAKE_CURRENT_LIST_DIR}/port.toml" PORT)
string(REGEX MATCH "\\[bundle\\.${CIRCUIT_FORGE_BUNDLE}\\][^[]*description = \"([^\"]*)\"" _ "${PORT}")
set(DESCRIPTION "${CMAKE_MATCH_1}")

set(SRC "${ROOT}/plugins/${NAME}")
set(BUNDLE "${CMAKE_BINARY_DIR}/${CIRCUIT_FORGE_BUNDLE}.wclap")
if(EMSCRIPTEN)
    add_executable(mini "${SRC}/DistrhoArtwork${NAME}.cpp" "${SRC}/DistrhoUI${NAME}.cpp")
    target_include_directories(mini PRIVATE "${CMAKE_CURRENT_LIST_DIR}")
    target_compile_definitions(mini PRIVATE MINI_ABOUT_OVERLAY)
    circuit_forge_dpf_editor(mini BUNDLE "${BUNDLE}" INFO "${SRC}")
else()
    # Without -ffast-math, which the original's own build has: MiniSafety.hpp needs it off
    add_executable(mini "${SRC}/DistrhoPlugin${NAME}.cpp")
    target_compile_definitions(mini PRIVATE WCLAP_DPF_VERSION="${PROJECT_VERSION}" WCLAP_DPF_DESCRIPTION="${DESCRIPTION}")
    circuit_forge_dpf_module(mini BUNDLE "${BUNDLE}" INFO "${SRC}")
endif()
