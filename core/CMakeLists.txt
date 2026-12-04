# SPDX-License-Identifier: Apache-2.0
#
# Portable ravenode core. Plain CMake only: no zephyr_* functions here, so the
# core can be built and tested without Zephyr (and later by a bare-metal port).
#
# Used two ways:
#   - from Zephyr, via the module's top-level CMakeLists.txt
#   - standalone:  cmake -S core -B build-core && cmake --build build-core
#     The standalone build compiles each public header on its own with strict
#     warnings, which proves the headers are self-contained and OS-free.

cmake_minimum_required(VERSION 3.20)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  project(ravenode_core LANGUAGES C)
  set(RAVENODE_CORE_STANDALONE ON)
endif()

# Public headers. Each core module (rn_rtp, rn_sdp, ...) becomes its own
# library target here as it is implemented, linking ravenode_core for headers.
add_library(ravenode_core INTERFACE)
target_include_directories(ravenode_core INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

if(RAVENODE_CORE_STANDALONE)
  set(CMAKE_C_STANDARD 17)
  set(CMAKE_C_STANDARD_REQUIRED ON)
  set(CMAKE_C_EXTENSIONS OFF)

  # Generate one translation unit per public header that includes only it.
  file(GLOB rn_public_headers CONFIGURE_DEPENDS
       ${CMAKE_CURRENT_SOURCE_DIR}/include/ravenode/*.h)
  set(rn_header_checks)
  foreach(hdr ${rn_public_headers})
    get_filename_component(name ${hdr} NAME_WE)
    set(src ${CMAKE_CURRENT_BINARY_DIR}/header_check/${name}.c)
    file(CONFIGURE OUTPUT ${src} CONTENT "#include <ravenode/${name}.h>\n")
    list(APPEND rn_header_checks ${src})
  endforeach()

  add_library(ravenode_core_header_check OBJECT ${rn_header_checks})
  target_link_libraries(ravenode_core_header_check PRIVATE ravenode_core)
  target_compile_options(ravenode_core_header_check PRIVATE
    -Wall -Wextra -Wpedantic -Werror -ffreestanding)
endif()
