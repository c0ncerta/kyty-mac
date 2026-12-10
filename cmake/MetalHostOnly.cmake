# A deliberately small build graph: no loader, guest CPU, x86 assembler,
# FFmpeg, Qt or MoltenVK. The native host backend uses Vulkan/SPIR-V headers
# as shared data types; no Vulkan runtime is needed to link these tests.
if(NOT BUILD_TESTING)
    message(FATAL_ERROR "KYTY_METAL_HOST_ONLY requires BUILD_TESTING=ON")
endif()
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_SYSTEM_ICONV ON CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
add_subdirectory("${KYTY_THIRD_PARTY_DIR}/SDL3" "${PROJECT_BINARY_DIR}/3rdparty/SDL3" EXCLUDE_FROM_ALL)

set(FMT_DOC OFF CACHE BOOL "" FORCE)
set(FMT_INSTALL OFF CACHE BOOL "" FORCE)
set(FMT_TEST OFF CACHE BOOL "" FORCE)
add_subdirectory("${KYTY_THIRD_PARTY_DIR}/fmt" "${PROJECT_BINARY_DIR}/3rdparty/fmt" EXCLUDE_FROM_ALL)

set(SPIRV_SKIP_TESTS ON CACHE BOOL "" FORCE)
set(SPIRV_SKIP_EXECUTABLES ON CACHE BOOL "" FORCE)
set(SKIP_SPIRV_TOOLS_INSTALL ON CACHE BOOL "" FORCE)
set(SPIRV_WERROR OFF CACHE BOOL "" FORCE)
set(SPIRV-Headers_SOURCE_DIR "${KYTY_THIRD_PARTY_DIR}/SPIRV-Headers" CACHE PATH "" FORCE)
add_subdirectory("${KYTY_THIRD_PARTY_DIR}/SPIRV-Tools" "${PROJECT_BINARY_DIR}/3rdparty/SPIRV-Tools" EXCLUDE_FROM_ALL)
add_library(spirv-tools ALIAS SPIRV-Tools-static)

add_library(Vulkan-Headers INTERFACE)
add_library(Vulkan::Headers ALIAS Vulkan-Headers)
target_include_directories(Vulkan-Headers INTERFACE "${KYTY_THIRD_PARTY_DIR}/Vulkan-Headers/include")

include("${CMAKE_CURRENT_LIST_DIR}/SpirvCross.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/GeneratedShaders.cmake")
set(inc_headers "${KYTY_SOURCE_DIR}" "${PROJECT_BINARY_DIR}")
add_custom_target(kyty_tests ALL)
include("${CMAKE_CURRENT_LIST_DIR}/MetalHostTests.cmake")
