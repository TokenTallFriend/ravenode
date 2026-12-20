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

typedef struct rn_rtp_t
{
    uint32_t csrc[16];
    uint32_t ts, ssrc;
    uint16_t seq_num, ext_len, ext_prof;
    uint8_t vers, cc, pt;
    bool pad, ext, mark;
} rn_rtp_t;

static inline int rn_rtp_proc(rn_rtp_t* header, uint8_t* buf, uint16_t len)
{
    if (len < 12)   // packet is too short to be valid
    {
        return -1;
    }

    // version
    header->vers = (*buf & 0xC0) >> 6; // get the version bits
    if (header->vers > 2)
    {
        return -2;  // unrecognized version
    }

    // padding
    header->pad = (bool) (*buf & 0x20);   // get the padding bit and invert to make boolean logic correct

    // extension
    header->ext = (bool) (*buf & 0x10);

    // # of contributors
    header->cc = *buf & 0x0F;
    if (len < (header->cc * 4) + 12)   // packet is too short to be valid with contributing sources
    {
        return -3;
    }

    // marker
    header->mark = (bool) (*(buf+1) & 0x80);

    // payload type
    header->pt = *(buf+1) & 0x7F;

    // sequence number
    header->seq_num = (*(buf+2) << 8) | (*(buf+3));

    // timestamp
    header->ts = *(buf+4) << 24 | *(buf+5) << 16 | *(buf+6) << 8 | *(buf+7);

    // Synchronization Source (SSRC) Identifier
    header->ssrc = *(buf+8) << 24 | *(buf+9) << 16 | *(buf+10) << 8 | *(buf+11);

    // Contributing Source (CSRS) Identifier
    for (uint8_t i = 0; i < header->cc; i++)
    {
        header->csrc[i] = *(buf + 12 + 4*i) << 24 | *(buf + 13 + 4*i) << 16 | *(buf + 14 + 4*i) << 8 | *(buf + 15 + 4*i);
    }

    // ignoring extensions, since RTP/AVP doesn't have any
    if (header->ext)
    {
        header->ext_prof = *(buf + 12 + 4 * header->cc) << 8 | *(buf + 13 + 4 * header->cc);    // write it down for diagnosing reasongs
        header->ext_len = *(buf + 14 + 4 * header->cc) << 8 | *(buf + 15 + 4 * header->cc);     // how many bits we're skipping
    }
    
    return 0;
}

#ifdef __cplusplus
}
#endif

#endif