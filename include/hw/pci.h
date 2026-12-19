/* SPDX-License-Identifier: 0BSD */
/* struct pci_dev_info is 208 bytes */
#ifndef _HW_PCI_H_INCLUDED
#define _HW_PCI_H_INCLUDED

#include <sys/types.h>
#include <_qnx.h>

struct pci_dev_info {
	_Uint16t DeviceId;
	_Uint16t VendorId;
	_Uint16t SubsystemId;
	_Uint16t SubsystemVendorId;
	_Uint8t  BusNumber;
	_Uint8t  DevFunc;
	_Uint8t  Revision;
	_Uint8t  Rsvd[5];
	_Uint32t Class;
	_Uint32t Irq;
	_Uint64t CpuIoTranslation;
	_Uint64t CpuMemTranslation;
	_Uint64t CpuIsaTranslation;
	_Uint64t CpuBmstrTranslation;
	_Uint64t PciBaseAddress[6];
	_Uint64t CpuBaseAddress[6];
	_Uint32t BaseAddressSize[6];
	_Uint64t PciRom;
	_Uint64t CpuRom;
	_Uint32t RomSize;
	_Uint32t Rsvd1[3];
};

#define PCI_SUCCESS          0x00
#define PCI_DEVICE_NOT_FOUND 0x86
#define PCI_BAD_VENDOR_ID    0x83

#define PCI_SHARE         0x00000001
#define PCI_SEARCH_VEND   0x00000010
#define PCI_SEARCH_VENDEV 0x00000020
#define PCI_SEARCH_CLASS  0x00000040
#define PCI_SEARCH_BUSDEV 0x00000080
#define PCI_INIT_IRQ      0x00010000
#define PCI_INIT_ROM      0x00020000
#define PCI_INIT_BASE0    0x00040000
#define PCI_INIT_BASE1    0x00080000
#define PCI_INIT_BASE2    0x00100000
#define PCI_INIT_BASE3    0x00200000
#define PCI_INIT_BASE4    0x00400000
#define PCI_INIT_BASE5    0x00800000
#define PCI_INIT_ALL      0x00fd0000
#define PCI_MASTER_ENABLE 0x01000000

#define PCI_IS_IO(a)    (!!((a) & 1))
#define PCI_IS_MEM(a)   (!((a) & 1))
#define PCI_IO_ADDR(a)  ((a) & ~0x3ull)
#define PCI_MEM_ADDR(a) ((a) & ~0xfull)

/* configuration space: offsets of the standard header and command bits (PCI spec) */
#define PCI_CMD        0x04
#define PCI_STAT       0x06
#define PCI_BAR0       0x10
#define PCI_CMD_IO     0x0001
#define PCI_CMD_MEM    0x0002
#define PCI_CMD_MASTER 0x0004

__QNX_BEGIN_DECLS
int   pci_attach(unsigned);
int   pci_detach(unsigned);
void *pci_attach_device(void *, unsigned, unsigned short, void *);
int   pci_detach_device(void *);
int   pci_find_device(unsigned, unsigned, unsigned, unsigned *, unsigned *);
int   pci_find_class(unsigned long, unsigned, unsigned *, unsigned *);
int   pci_present(unsigned *, unsigned *, unsigned *);
int   pci_read_config(void *, unsigned, unsigned, size_t, void *);
int   pci_write_config(void *, unsigned, unsigned, size_t, const void *);
int pci_read_config_bus(unsigned, unsigned, unsigned, unsigned, size_t, void *);
int pci_write_config_bus(unsigned, unsigned, unsigned, unsigned, size_t,
                         const void *);
__QNX_END_DECLS

#define pci_read_config8(b, df, off, cnt, buf) \
	pci_read_config_bus((b), (df), (off), (cnt), 1, (buf))
#define pci_read_config16(b, df, off, cnt, buf) \
	pci_read_config_bus((b), (df), (off), (cnt), 2, (buf))
#define pci_read_config32(b, df, off, cnt, buf) \
	pci_read_config_bus((b), (df), (off), (cnt), 4, (buf))
#define pci_write_config8(b, df, off, cnt, buf) \
	pci_write_config_bus((b), (df), (off), (cnt), 1, (buf))
#define pci_write_config16(b, df, off, cnt, buf) \
	pci_write_config_bus((b), (df), (off), (cnt), 2, (buf))
#define pci_write_config32(b, df, off, cnt, buf) \
	pci_write_config_bus((b), (df), (off), (cnt), 4, (buf))

#endif /* _HW_PCI_H_INCLUDED */
