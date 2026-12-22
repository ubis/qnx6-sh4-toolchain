/* SPDX-License-Identifier: 0BSD */
/* SH has no I/O space: registers are memory, mapped with mmap_device_io() or mmap_device_memory() */
#ifndef _HW_INOUT_H_INCLUDED
#define _HW_INOUT_H_INCLUDED

#include <stdint.h>
#include <sys/types.h>

static __inline__ uint8_t in8(uintptr_t port)
{
	return *(volatile uint8_t *)port;
}

static __inline__ uint16_t in16(uintptr_t port)
{
	return *(volatile uint16_t *)port;
}

static __inline__ uint32_t in32(uintptr_t port)
{
	return *(volatile uint32_t *)port;
}

static __inline__ void out8(uintptr_t port, uint8_t v)
{
	*(volatile uint8_t *)port = v;
}

static __inline__ void out16(uintptr_t port, uint16_t v)
{
	*(volatile uint16_t *)port = v;
}

static __inline__ void out32(uintptr_t port, uint32_t v)
{
	*(volatile uint32_t *)port = v;
}

/* the CPU is little-endian */
#define inle16(p)     in16(p)
#define inle32(p)     in32(p)
#define outle16(p, v) out16((p), (v))
#define outle32(p, v) out32((p), (v))
#define inbe16(p)     __builtin_bswap16(in16(p))
#define inbe32(p)     __builtin_bswap32(in32(p))
#define outbe16(p, v) out16((p), __builtin_bswap16(v))
#define outbe32(p, v) out32((p), __builtin_bswap32(v))

#endif /* _HW_INOUT_H_INCLUDED */
