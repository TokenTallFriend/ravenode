# SPDX-License-Identifier: Apache-2.0
#
# ravenode reference node: 2 channels in, 2 channels out.
#
# find_package(Zephyr) pulls in the whole Zephyr build: it reads prj.conf
# (Kconfig), the board devicetree plus boards/<board>.overlay, and every
# module in the workspace (including ravenode, via zephyr/module.yml).

cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(node_2x2 LANGUAGES C)

target_sources(app PRIVATE src/main.c)
