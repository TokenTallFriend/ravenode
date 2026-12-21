/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Placeholder suite for the core's shared types (M1). Real module suites
 * (rtp, sdp, ...) arrive in M2.
 */

#include <zephyr/ztest.h>

#include <ravenode/rn_types.h>

/*
 * ZTEST_SUITE(name, predicate, setup, before, after, teardown) registers a
 * suite; every ZTEST(name, case) below belongs to it. NULL = no fixture.
 */
ZTEST_SUITE(rn_types, NULL, NULL, NULL, NULL, NULL);

ZTEST(rn_types, test_ns_is_signed_64bit)
{
	zassert_equal(sizeof(rn_ns_t), 8, "rn_ns_t must be 64 bits");
	zassert_true((rn_ns_t)-1 < 0, "rn_ns_t must be signed");
}

ZTEST(rn_types, test_clock_id_is_eui64)
{
	rn_clock_id_t id;

	zassert_equal(RN_CLOCK_ID_LEN, 8);
	zassert_equal(sizeof(id.id), RN_CLOCK_ID_LEN);
	zassert_equal(sizeof(id), RN_CLOCK_ID_LEN, "no padding expected");
}
