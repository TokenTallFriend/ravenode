/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Placeholder suite for the core's shared types (M1). Real module suites
 * (rtp, sdp, ...) arrive in M2.
 */

#include <zephyr/ztest.h>

#include <ravenode/rn_rtp.h>

#include <stdlib.h>
#include<zephyr/net/net_ip.h>

struct rn_rtp_fixture 
{
	rn_rtp_t header;
	uint8_t len;
	char buf[12 + 16*4 + 4 + 2]; // 12 header bytes + 16 CSRCs + Extension header + 2 random extension bytes
};

static void *rtp_setup(void)
{
	struct rn_rtp_fixture* fixture = malloc(sizeof(struct rn_rtp_fixture));
	zassume_not_null(fixture, NULL);
	return fixture;
}

static void rtp_before(void* f)
{
	struct rn_rtp_fixture* fixture = (struct rn_rtp_fixture*) f;
	memset(fixture, 0, sizeof(struct rn_rtp_fixture));	// set every value back to 0
}

static void rtp_teardown(void* f)
{
	free(f);
}

/*
 * ZTEST_SUITE(name, predicate, setup, before, after, teardown) registers a
 * suite; every ZTEST(name, case) below belongs to it. NULL = no fixture.
 */
ZTEST_SUITE(rn_rtp, NULL, rtp_setup, rtp_before, NULL, rtp_teardown);

ZTEST_F(rn_rtp, test_rtp_head_len)
{
	fixture->len = 11;
	zassert_equal(rn_rtp_proc(&fixture->header, fixture->buf, fixture->len), -1, "RTP header should be at least 12 bits.");
}

ZTEST_F(rn_rtp, test_rtp_wrong_vers)
{
	fixture->len = 12;
	fixture->buf[0] = 0xC0;	// should set version to 3
	zassert_equal(rn_rtp_proc(&fixture->header, fixture->buf, fixture->len), -2, "RTP version between 0-2.");
}

ZTEST_F(rn_rtp, test_rtp_wrong_cc)
{
	fixture->len = 13;
	fixture->buf[0] = 0xB4;
	int err = rn_rtp_proc(&fixture->header, fixture->buf, fixture->len);
	zassert_equal(err, -3, "RTP Length too small for number of CSRCs. Err: %d, buf[0-3] %x %x %x %x, vers: %d", err, *fixture->buf, *(fixture->buf+1), *(fixture->buf+2), *(fixture->buf+3), fixture->header.vers);
}

ZTEST_F(rn_rtp, test_rtp_no_cc_no_flags)
{
	fixture->len = 12;
	fixture->buf[0] = 0x80;	// version 2, no extension, no payload
	fixture->buf[1] = 0x06; // no marker, PT = 6
	uint16_t seq_num = net_htons(2029);						// sequence number 29, guaranteed in network (big-endian) order
	memcpy(fixture->buf + 2, &seq_num, sizeof(uint16_t));
	uint32_t timestamp = net_htonl(12345);					// timestamp = 12345
	memcpy(fixture->buf + 4, &timestamp, sizeof(uint32_t));
	uint32_t ssrc = net_htonl(2468);						// SSRC = 2468
	memcpy(fixture->buf + 8, &ssrc, sizeof(uint32_t));
	
	int err = rn_rtp_proc(&fixture->header, fixture->buf, fixture->len);

	zexpect_equal(err, 0, "Should not error. Err: %d", err);
	zexpect_equal(fixture->header.cc, 0, "CC should be 0. CC: %u", fixture->header.cc);
	zexpect_equal(fixture->header.ext, false, "ext should be false. Ext: %u", fixture->header.ext);
	zexpect_equal(fixture->header.ext_len, 0, "Extension length should be 0 (unused). Ext_len: %u", fixture->header.ext_len);
	zexpect_equal(fixture->header.ext_prof, 0, "Extension profile should be 0 (unused). Ext_prof: %u", fixture->header.ext_prof);
	zexpect_equal(fixture->header.mark, false, "Mark should be 0. Mark: %u", fixture->header.mark);
	zexpect_equal(fixture->header.pad, false, "Pad should be 0. Pad: %u", fixture->header.pad);
	zexpect_equal(fixture->header.pt, 6, "Payload Type should be 6. PT: %u", fixture->header.pt);
	zexpect_equal(fixture->header.seq_num, 2029, "Sequence number should be 2029. Seq_num: %u", fixture->header.seq_num);
	zexpect_equal(fixture->header.ssrc, 2468, "SSRC should be 2468. SSRC: %u", fixture->header.ssrc);
	zexpect_equal(fixture->header.ts, 12345, "Timestamp should be 12345. TS: %u", fixture->header.ts);
	zexpect_equal(fixture->header.vers, 2, "Version should be 2. Vers: %u", fixture->header.vers);

	for (int i = 0; i < sizeof(fixture->buf); i++)
	{
		if (i % 4 == 0)
		{
			printk("\n%d:\t\t", i);
		}
		printk("%x\t\t", fixture->buf[i]);
	}
}