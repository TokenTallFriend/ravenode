/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * RTP Header processing and creation.
 *
 * No support for extended headers as not defined by RTP/AVP, but will be ignored.
 */
#ifndef RAV_SDP
#define RAV_SDP

#include <ravenode/rn_types.h>

#ifdef __cplusplus
extern "C" {
#endif

enum rn_net_type {
	IN
};

enum rn_addr_type {
	IP4,
	IP6
};

enum rn_bwtype {
	CT,
	AS
};

typedef uint16_t rn_ip_t[4];
typedef uint16_t rn_phone_t[4];
typedef char rn_sdp_s_t[20];
typedef char rn_sdp_i_t[64];
typedef char rn_sdp_u_t[64];
typedef char rn_sdp_e_t[64];
typedef char rn_sdp_t_t[20];

typedef struct {
	rn_net_type nt;
	rn_addr_type at;
	rn_ip_t ip;
} rn_sdp_c_t;

typedef struct {
	char user[20];
	char sess_id[16];
	char sess_v[16];
	rn_sdp_c_t c;
} rn_sdp_o_t;

typedef struct {
	rn_bwtype bwt;
	float bw;
} rn_sdp_b_t;

typedef struct {

} rn_sdp_a_t;

enum rn_media {
	audio,
	video,
	text,
	application,
	message
};

enum rn_proto {
	UDP,
	RTP_AVP,
	RTP_SAVP,
	RTP_SAVPF
};

typedef struct {
	rn_media media;
	uint16_t port; // if there's a slash, simply allocate as a separate media item
	rn_proto proto;
} rn_sdp_m_t;

typedef struct {
	rn_sdp_m_t m;
	rn_sdp_i_t i;
	rn_sdp_c_t c;
	rn_sdp_b_t b;
	rn_sdp_a_t a[4];
} rn_sdp_media_t;

typedef struct {
	uint8_t v;             // version
	rn_sdp_o_t o;          // originator
	rn_sdp_s_t s;          // session name
	rn_sdp_i_t i;          // session information
	rn_sdp_u_t u;          // URI of description
	rn_sdp_e_t e;          // email address
	rn_phone_t p;          // phone number
	rn_sdp_c_t c;          // session-wide connection information
	rn_sdp_b_t b[2];       // session-wide bandwidth
	rn_sdp_t_t t;          // time repeating
	rn_sdp_a_t a[8];       // different attributes
	rn_sdp_media_t med[4]; // all the different media sources, 4 total
} rn_sdp_t;

static inline int rn_sdp_parse(uint8_t *buf, uint32_t len)
{
}

#ifdef __cplusplus
}
#endif

#endif
