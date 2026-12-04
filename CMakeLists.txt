# SPDX-License-Identifier: Apache-2.0
#
# Module CMake entry point (see zephyr/module.yml). Zephyr calls
# add_subdirectory() on this folder for every build in the workspace, so
# everything here is guarded by CONFIG_RAVENODE.

if(CONFIG_RAVENODE)
  # core/ is plain CMake with no Zephyr calls, so it also builds on its own
  # (see core/CMakeLists.txt). It defines the target `ravenode_core`.
  add_subdirectory(core)

  # zephyr_interface is the INTERFACE library every Zephyr source file links
  # against; zephyr_link_libraries() adds to it, which makes the core's public
  # headers (<ravenode/...>) visible to the app and to port code.
  zephyr_link_libraries(ravenode_core)
endif()
