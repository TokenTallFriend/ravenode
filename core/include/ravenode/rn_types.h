/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Basic types shared by every ravenode core module.
 *
 * Only freestanding C headers may be included in core/ (no OS, no Zephyr).
 */

#ifndef RAVENODE_RN_TYPES_H_
#define RAVENODE_RN_TYPES_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** PTP time in nanoseconds since the PTP epoch (1970-01-01 00:00:00 TAI). Never UTC. */
typedef int64_t rn_ns_t;

/** Length in bytes of an IEEE 1588 clockIdentity (EUI-64). */
#define RN_CLOCK_ID_LEN 8

/** IEEE 1588 clockIdentity, e.g. of the current grandmaster. */
typedef struct {
	uint8_t id[RN_CLOCK_ID_LEN];
} rn_clock_id_t;

// hacky network tricks
static inline uint16_t rn_netswap_s(uint8_t *x)
{
	return (uint16_t)(x[0] << 8 | x[1]);
}
static inline uint32_t rn_netswap_l(uint8_t *x)
{
	return (uint32_t)(x[0] << 24 | x[1] << 16 | x[2] << 8 | x[3]);
}

#ifdef __cplusplus
}
#endif

#endif /* RAVENODE_RN_TYPES_H_ */
