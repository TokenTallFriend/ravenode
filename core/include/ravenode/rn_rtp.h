/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * RTP Header processing and creation.
 *
 * No support for extended headers as not defined by RTP/AVP, but will be ignored.
 */

#ifndef RAV_RTP
#define RAV_RTP

#include <ravenode/rn_types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct rn_rtp_header_t {
	// B1
	uint8_t vers: 2;
	uint8_t pad: 1;
	uint8_t ext: 1;
	uint8_t cc: 4;
	// B2
	uint8_t mark: 1;
	uint8_t pt: 7;
	// B3-B4
	uint16_t seq_num;
	// B5-B8
	uint32_t ts;
	// B9-B12
	uint32_t ssrc;
	// No CSRCs! Not supported
	// Extensions
	uint16_t ext_prof;
	uint16_t ext_len;
} rn_rtp_header_t;

static inline int rn_rtp_parse_header(rn_rtp_header_t *header, uint8_t *buf)
{

	// version
	header->vers = (buf[0] & 0xC0) >> 6; // get the version bits
	if (header->vers > 2) {
		return -1; // unrecognized version
	}

	// padding
	header->pad = (buf[0] & 0x20) >>
		      5; // get the padding bit and invert to make boolean logic correct

	// extension
	header->ext = (buf[0] & 0x10) >> 4;

	// # of contributors
	header->cc = buf[0] & 0x0F;

	// marker
	header->mark = (buf[1] & 0x80) >> 7;

	// payload type
	header->pt = buf[1] & 0x7F;

	// sequence number
	header->seq_num = rn_netswap_s(&buf[2]);

	// timestamp
	header->ts = rn_netswap_l(&buf[4]);

	// Synchronization Source (SSRC) Identifier
	header->ssrc = rn_netswap_l(&buf[8]);

	// Contributing Source (CSRS) Identifier- Sike! We don't support those

	// ignoring extensions, since RTP/AVP doesn't have any
	if (header->ext) {
		header->ext_prof = rn_netswap_s(&buf[12]); // write it down for diagnosing reasons
		header->ext_len = rn_netswap_s(&buf[14]);  // how many bits we're skipping
	}

	return 0;
}

static inline int rn_rtp_pack(rn_rtp_header_t *header, uint8_t *buf, uint16_t len)
{

	return 0;
}

#ifdef __cplusplus
}
#endif

#endif
