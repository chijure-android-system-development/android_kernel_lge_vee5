/* Hop Limit modification target for ip6tables
 * Maciej Soltysiak <solt@dns.toxicfilms.tv>
 * Based on ipt_TTL.h by Harald Welte <laforge@netfilter.org> */

#ifndef _IP6T_HL_H_TARGET
#define _IP6T_HL_H_TARGET

#include <linux/types.h>

enum {
	IP6T_HL_SET = 0,
	IP6T_HL_INC,
	IP6T_HL_DEC
};

#define IP6T_HL_MAXMODE	IP6T_HL_DEC

struct ip6t_HL_info {
	__u8	mode;
	__u8	hop_limit;
};

#endif /* _IP6T_HL_H_TARGET */
