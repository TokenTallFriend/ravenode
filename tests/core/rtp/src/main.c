/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Placeholder suite for the core's shared types (M1). Real module suites
 * (rtp, sdp, ...) arrive in M2.
 */

#include <zephyr/ztest.h>

#include <ravenode/rn_rtp.h>

#include <stdlib.h>
#include <zephyr/net/net_ip.h>

struct rn_rtp_fixture {
	rn_rtp_t header;
	uint8_t len;
	char buf[12 + 16 * 4 + 4 +
		 2]; // 12 header bytes + 16 CSRCs + Extension header + 2 random extension bytes
};

static void *rtp_setup(void)
{
	struct rn_rtp_fixture *fixture = malloc(sizeof(struct rn_rtp_fixture));
	zassume_not_null(fixture, NULL);
	return fixture;
}

static void rtp_before(void *f)
{
	struct rn_rtp_fixture *fixture = (struct rn_rtp_fixture *)f;
	memset(fixture, 0, sizeof(struct rn_rtp_fixture)); // set every value back to 0
}

// just prints all the debug information I need to see afterwards
static void rtp_after(void *f)
{
	struct rn_rtp_fixture *fixture = (struct rn_rtp_fixture *)f;
	for (int i = 0; i < sizeof(fixture->buf); i++) {
		if (i % 4 == 0) {
			printk("\n%d:\t\t", i);
		}
		printk("%x\t\t", (uint8_t)fixture->buf[i]);
	}

	printk("\n\nLen:\t\t\t%u\n", fixture->len);
	printk("CC:\t\t\t\t%u\n", fixture->header.cc);
	printk("CSRC:\n");
	for (int i = 0; i < 16; i++) {
		if (i % 4 == 0) {
			printk("\n%d:\t\t", i);
		}
		printk("%x\t\t", (uint32_t)fixture->header.csrc[i]);
	}
	printk("\n");
	printk("ext:\t\t\t%u\n", fixture->header.ext);
	printk("ext_len:\t\t%u\n", fixture->header.ext_len);
	printk("ext_prof:\t\t%u\n", fixture->header.ext_prof);
	printk("head_len:\t\t%u\n", fixture->header.head_len);
	printk("mark:\t\t\t%u\n", fixture->header.mark);
	printk("pad:\t\t\t%u\n", fixture->header.pad);
	printk("PT:\t\t\t\t%u\n", fixture->header.pt);
	printk("Seq_num:\t\t%u\n", fixture->header.seq_num);
	printk("SSRC:\t\t\t%u\n", fixture->header.ssrc);
	printk("TS:\t\t\t\t%u\n", fixture->header.ts);
	printk("Vers:\t\t\t%u\n\n", fixture->header.vers);
}

static void rtp_teardown(void *f)
{
	free(f);
}

/*
 * ZTEST_SUITE(name, predicate, setup, before, after, teardown) registers a
 * suite; every ZTEST(name, case) below belongs to it. NULL = no fixture.
 */
ZTEST_SUITE(rn_rtp, NULL, rtp_setup, rtp_before, rtp_after, rtp_teardown);

ZTEST_F(rn_rtp, test_rtp_head_len)
{
	fixture->len = 11;
	zassert_equal(rn_rtp_parse(&fixture->header, fixture->buf, fixture->len), -1,
		      "RTP header should be at least 12 bits.");
}

ZTEST_F(rn_rtp, test_rtp_wrong_vers)
{
	fixture->len = 12;
	fixture->buf[0] = 0xC0; // should set version to 3
	zassert_equal(rn_rtp_parse(&fixture->header, fixture->buf, fixture->len), -2,
		      "RTP version between 0-2.");
}

ZTEST_F(rn_rtp, test_rtp_wrong_cc)
{
	fixture->len = 13;
	fixture->buf[0] = 0xB4;
	int err = rn_rtp_parse(&fixture->header, fixture->buf, fixture->len);
	zassert_equal(
		err, -3,
		"RTP Length too small for number of CSRCs. Err: %d, buf[0-3] %x %x %x %x, vers: %d",
		err, *fixture->buf, *(fixture->buf + 1), *(fixture->buf + 2), *(fixture->buf + 3),
		fixture->header.vers);
}

ZTEST_F(rn_rtp, test_rtp_no_cc_no_flags)
{
	fixture->len = 12;
	fixture->buf[0] = 0x80; // version 2, no extension, no payload, no CC
	fixture->buf[1] = 0x06; // no marker, PT = 6
	uint16_t seq_num =
		net_htons(2029); // sequence number 29, guaranteed in network (big-endian) order
	memcpy(fixture->buf + 2, &seq_num, sizeof(uint16_t));
	uint32_t timestamp = net_htonl(12345); // timestamp = 12345
	memcpy(fixture->buf + 4, &timestamp, sizeof(uint32_t));
	uint32_t ssrc = net_htonl(2468); // SSRC = 2468
	memcpy(fixture->buf + 8, &ssrc, sizeof(uint32_t));

	int err = rn_rtp_parse(&fixture->header, fixture->buf, fixture->len);

	zexpect_equal(err, 0, "Should not error.");
	zexpect_equal(fixture->header.cc, 0, "CC should be 0.");
	zexpect_equal(fixture->header.ext, false, "ext should be false.");
	zexpect_equal(fixture->header.ext_len, 0, "Extension length should be 0 (unused).");
	zexpect_equal(fixture->header.ext_prof, 0, "Extension profile should be 0 (unused).");
	zexpect_equal(fixture->header.mark, false, "Mark should be 0.");
	zexpect_equal(fixture->header.pad, false, "Pad should be 0.");
	zexpect_equal(fixture->header.pt, 6, "Payload Type should be 6.");
	zexpect_equal(fixture->header.seq_num, 2029, "Sequence number should be 2029.");
	zexpect_equal(fixture->header.ssrc, 2468, "SSRC should be 2468.");
	zexpect_equal(fixture->header.head_len, 12, "Length of the header should be 12.");
	zexpect_equal(fixture->header.ts, 12345, "Timestamp should be 12345.");
	zexpect_equal(fixture->header.vers, 2, "Version should be 2.");
}

ZTEST_F(rn_rtp, test_rtp_yes_cc_no_flags)
{
	fixture->len = 24;
	fixture->buf[0] = 0x83; // version 2, no extension, no payload, 3 CC!
	fixture->buf[1] = 0x06; // no marker, PT = 6
	uint16_t seq_num =
		net_htons(7492); // sequence number 29, guaranteed in network (big-endian) order
	memcpy(fixture->buf + 2, &seq_num, sizeof(uint16_t));
	uint32_t timestamp = net_htonl(12345); // timestamp = 12345
	memcpy(fixture->buf + 4, &timestamp, sizeof(uint32_t));
	uint32_t ssrc = net_htonl(2468); // SSRC = 2468
	memcpy(fixture->buf + 8, &ssrc, sizeof(uint32_t));
	uint32_t csrc[] = {net_htonl(0x1122), net_htonl(0x3344), net_htonl(0x5566)};
	memcpy(fixture->buf + 12, csrc, sizeof(csrc));

	int err = rn_rtp_parse(&fixture->header, fixture->buf, fixture->len);

	zexpect_equal(err, 0, "Should not error.");
	zexpect_equal(fixture->header.cc, 3, "CC should be 3.");
	// testing each item in a CSRC array
	for (int i = 0; i < 16; i++) {
		uint32_t expected_value =
			(i < sizeof(csrc) / sizeof(uint32_t)) ? net_ntohl(csrc[i]) : 0U;
		zexpect_equal(fixture->header.csrc[i], expected_value,
			      "Value of CSRC array element %d should be %u.", i, expected_value);
	}
	zexpect_equal(fixture->header.ext, false, "ext should be false.");
	zexpect_equal(fixture->header.ext_len, 0, "Extension length should be 0 (unused).");
	zexpect_equal(fixture->header.ext_prof, 0, "Extension profile should be 0 (unused).");
	zexpect_equal(fixture->header.mark, false, "Mark should be 0.");
	zexpect_equal(fixture->header.pad, false, "Pad should be 0.");
	zexpect_equal(fixture->header.pt, 6, "Payload Type should be 6.");
	zexpect_equal(fixture->header.seq_num, 7492, "Sequence number should be 7492.");
	zexpect_equal(fixture->header.ssrc, 2468, "SSRC should be 2468.");
	zexpect_equal(fixture->header.head_len, 24, "Length of the header should be 24.");
	zexpect_equal(fixture->header.ts, 12345, "Timestamp should be 12345.");
	zexpect_equal(fixture->header.vers, 2, "Version should be 2.");
}

ZTEST_F(rn_rtp, test_rtp_no_cc_no_ext)
{
	fixture->len = 12;
	fixture->buf[0] = 0xA0; // version 2, yes padding, no extension, no CC
	fixture->buf[1] = 0x86; // yes marker, PT = 6
	uint16_t seq_num =
		net_htons(7492); // sequence number 29, guaranteed in network (big-endian) order
	memcpy(fixture->buf + 2, &seq_num, sizeof(uint16_t));
	uint32_t timestamp = net_htonl(12345); // timestamp = 12345
	memcpy(fixture->buf + 4, &timestamp, sizeof(uint32_t));
	uint32_t ssrc = net_htonl(2468); // SSRC = 2468
	memcpy(fixture->buf + 8, &ssrc, sizeof(uint32_t));
	uint32_t csrc[] = {};
	memcpy(fixture->buf + 12, csrc, sizeof(csrc));

	int err = rn_rtp_parse(&fixture->header, fixture->buf, fixture->len);

	zexpect_equal(err, 0, "Should not error.");
	zexpect_equal(fixture->header.cc, 0, "CC should be 0.");
	// testing each item in a CSRC array
	for (int i = 0; i < 16; i++) {
		uint32_t expected_value =
			(i < sizeof(csrc) / sizeof(uint32_t)) ? net_ntohl(csrc[i]) : 0U;
		zexpect_equal(fixture->header.csrc[i], expected_value,
			      "Value of CSRC array element %d should be %u.", i, expected_value);
	}
	zexpect_equal(fixture->header.ext, 0, "ext should be false.");
	zexpect_equal(fixture->header.ext_len, 0, "Extension length should be 0 (unused).");
	zexpect_equal(fixture->header.ext_prof, 0, "Extension profile should be 0 (unused).");
	zexpect_not_equal(fixture->header.mark, 0, "Mark should be true.");
	zexpect_not_equal(fixture->header.pad, 0, "Pad should be true.");
	zexpect_equal(fixture->header.pt, 6, "Payload Type should be 6.");
	zexpect_equal(fixture->header.seq_num, 7492, "Sequence number should be 7492.");
	zexpect_equal(fixture->header.ssrc, 2468, "SSRC should be 2468.");
	zexpect_equal(fixture->header.head_len, 12, "Length of the header should be 12.");
	zexpect_equal(fixture->header.ts, 12345, "Timestamp should be 12345.");
	zexpect_equal(fixture->header.vers, 2, "Version should be 2.");
}

ZTEST_F(rn_rtp, test_rtp_ext)
{
	fixture->len = 24;
	fixture->buf[0] = 0x90; // version 2, no padding, yes extension, no CC
	fixture->buf[1] = 0x06; // no marker, PT = 6
	uint16_t seq_num =
		net_htons(7492); // sequence number 29, guaranteed in network (big-endian) order
	memcpy(fixture->buf + 2, &seq_num, sizeof(uint16_t));
	uint32_t timestamp = net_htonl(12345); // timestamp = 12345
	memcpy(fixture->buf + 4, &timestamp, sizeof(uint32_t));
	uint32_t ssrc = net_htonl(2468); // SSRC = 2468
	memcpy(fixture->buf + 8, &ssrc, sizeof(uint32_t));
	uint32_t csrc[] = {};
	memcpy(fixture->buf + 12, csrc, sizeof(csrc));
	uint16_t ext[] = {net_htons(0x1123), net_htons(2),
			  net_htons(0x1317)}; // profile specific = 0x1123, length = 2, random
					      // extension nonsense = 0x1317
	memcpy(fixture->buf + sizeof(csrc) + 12, ext, sizeof(ext));

	int err = rn_rtp_parse(&fixture->header, fixture->buf, fixture->len);

	zexpect_equal(err, 0, "Should not error.");
	zexpect_equal(fixture->header.cc, 0, "CC should be 0.");
	// testing each item in a CSRC array
	for (int i = 0; i < 16; i++) {
		uint32_t expected_value =
			(i < sizeof(csrc) / sizeof(uint32_t)) ? net_ntohl(csrc[i]) : 0U;
		zexpect_equal(fixture->header.csrc[i], expected_value,
			      "Value of CSRC array element %d should be %u.", i, expected_value);
	}
	zexpect_not_equal(fixture->header.ext, 0, "ext should be true (!=0).");
	zexpect_equal(fixture->header.ext_len, 2, "Extension length should be 2.");
	zexpect_equal(fixture->header.ext_prof, 4387, "Extension profile should be 4387");
	zexpect_equal(fixture->header.mark, 0, "Mark should be 0.");
	zexpect_equal(fixture->header.pad, 0, "Pad should be 0.");
	zexpect_equal(fixture->header.pt, 6, "Payload Type should be 6.");
	zexpect_equal(fixture->header.seq_num, 7492, "Sequence number should be 7492.");
	zexpect_equal(fixture->header.ssrc, 2468, "SSRC should be 2468.");
	zexpect_equal(fixture->header.ts, 12345, "Timestamp should be 12345.");
	zexpect_equal(fixture->header.head_len, 24, "Length of the header should be 18.");
	zexpect_equal(fixture->header.vers, 2, "Version should be 2.");
}
