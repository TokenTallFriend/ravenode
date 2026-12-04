/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * ravenode node_2x2 sample. M1: boots and prints a banner.
 */

/*
 * zephyr/app_version.h is generated at build time from this sample's VERSION
 * file. The build system writes it because a file named VERSION sits next to
 * the app's CMakeLists.txt.
 */
#include <zephyr/app_version.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include <ravenode/rn_types.h>

/* Registers this file as log source "node_2x2"; LOG_INF below tags its output. */
LOG_MODULE_REGISTER(node_2x2, LOG_LEVEL_INF);

int main(void)
{
	/* CONFIG_BOARD_TARGET is the full board target given to `west build -b`. */
	LOG_INF("ravenode node_2x2 %s on %s", APP_VERSION_EXTENDED_STRING, CONFIG_BOARD_TARGET);

	return 0;
}
