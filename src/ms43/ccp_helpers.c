/* ccp_helpers.c - CAN Calibration Protocol (CCP) ODT, address-range, and DPP helpers */
#include "ms43.h"
#include "globals.h"
#include "protos.h"

inline bit nzb(uint8 x) { return x != 0; }
struct rec16 {
	uint8  f0;
	uint8  f1;
	uint16 fw[7];
};

extern uint8 ZEROS_FF1C;
extern uint8 x_EE15E[];
void ccp_odt_init(struct rec16 *p, uint16 count, uint16 idx) /* 430069: 0x46DAC; name inferred */
{
	while (count-- != 0) {
		p->f1 = (uint8)idx++;
		p->f0 = ZEROS_FF1C;
		p->fw[6] = VSEL(0x5E7C, 0x59D0);
		p->fw[5] = VSEL(0x5E7C, 0x59D0);
		p->fw[4] = VSEL(0x5E7C, 0x59D0);
		p->fw[3] = VSEL(0x5E7C, 0x59D0);
		p->fw[2] = VSEL(0x5E7C, 0x59D0);
		p->fw[1] = VSEL(0x5E7C, 0x59D0);
		p->fw[0] = VSEL(0x5E7C, 0x59D0);
		p++;
	}
}

/* ccp_copy_id_segments (037 f37_4BAAA): copies the byte runs of the {pointer, length} list at 0x6DE80 (037 0x6D9D4, ended by a
 * zero length) to dst; returns the byte count */
struct cpseg {
	const uint8 *p;
	uint16 n;
};
uint16 ccp_copy_id_segments(uint8 *dst) /* 430069: 0x46DE8; name inferred */
{
	const struct cpseg *d;
	uint16 n, cnt;
	const uint8 *s;
	d = (const struct cpseg *)VSEL(0x5E80, 0x59D4);
	cnt = 0;
	for (; d->n != 0; d++) {
		s = d->p;
		for (n = d->n; n != 0; n--) {
			uint8 c = *s++;
			*dst++ = c;
			cnt++;
		}
	}
	return cnt;
}

/* ccp_check_addr_range: the attribute byte of the range of c_6DEC2 (sel 0, 6 entries) or c_6DEA4 (3 entries) holding all of
   [addr, addr + len - 1], 0 if none; b_FD52_5 = its second byte is nonzero (left alone if none) */
struct addr_rng { const huge_uint8 *lo, *hi; uint8 attr, flag; };
extern const struct addr_rng c_6DEC2[], c_6DEA4[];
extern bit b_FD52_5;
uint8 ccp_check_addr_range(const huge_uint8 *addr, uint16 len, uint16 sel) /* 430069: 0x46E16; name inferred */
{
	const struct addr_rng *p;
	uint16 n;
	uint8 r;
	if (sel == 0) {
		n = 6;
		p = c_6DEC2;
	} else {
		n = 3;
		p = c_6DEA4;
	}
	r = 0;
	while (n != 0) {
		if (addr >= p->lo && addr <= p->hi && addr + len - 1 <= p->hi) {
			r = p->attr;
			b_FD52_5 = nzb(p->flag);
			break;
		}
		p++;
		n--;
	}
	return r;
}

uint8 ccp_find_odt_slot(uint16 a) /* 430069: 0x46EC8; name inferred */
{
	uint16 i;
	for (i = 0; i < 8; i++) {
		if (x_EE15E[i] == (uint8)a)
			break;
	}
	return (uint8)i;
}

/* ccp_far_to_near_addr (037 f37_4BBA2; called from 0x468B0): the near (DPP) address of the 24-bit address a: page a >> 14 is looked
   up among DPP0..DPP3 and the 14-bit offset gets that DPP's number in bits 14-15; 0 when no DPP holds the page.
   The parameter is read back from its stack home as two words. */
extern volatile uint16 DPP0_FE00, DPP1_FE02, DPP2_FE04, DPP3_FE06;
uint16 ccp_far_to_near_addr(uint32 a) /* 430069: 0x46EE0; name inferred */
{
	uint16 off, pg;

	off = ((uint16 *)&a)[0];
	pg = ((uint16 *)&a)[1] << 2;
	pg |= _rol(0xC000 & off, 2);
	off &= 0x3FFF;
	if (pg != DPP0_FE00) {
		if (pg != DPP1_FE02) {
			if (pg != DPP2_FE04) {
				if (pg != DPP3_FE06)
					goto none;
				off |= 0xC000;
			} else
				off |= 0x8000;
		} else
			off |= 0x4000;
	}
	goto done;
none:
	off = 0;
done:
	return off;
}
