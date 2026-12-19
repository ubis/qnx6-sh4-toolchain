/* SPDX-License-Identifier: 0BSD */
#ifndef _SYS_USBDI_H_INCLUDED
#define _SYS_USBDI_H_INCLUDED

#include <sys/types.h>
#include <_qnx.h>

#define USB_VERSION  0x0110
#define USBD_VERSION 0x0101

#define USBD_CONNECT_WILDCARD 0xffffffffu
#define USBD_CONNECT_WAIT     60
#define USBD_TIME_DEFAULT     0
#define USBD_TIME_INFINITY    0xffffffffu

#define URB_DIR_IN        0x00000001
#define URB_DIR_OUT       0x00000002
#define URB_DIR_NONE      0x00000003
#define URB_SHORT_XFER_OK 0x00000004
#define URB_ISOCH_ASAP    0x00000010

#define USBD_URB_STATUS_MASK 0xff000000u
#define USBD_STATUS_INPROG   0x00000000u
#define USBD_STATUS_CMP      0x01000000u
#define USBD_STATUS_CMP_ERR  0x02000000u
#define USBD_STATUS_TIMEOUT  0x04000000u
#define USBD_STATUS_ABORTED  0x08000000u

#define USBD_RESET_DEVICE 0x00000001

/* USB 2.0 chapter 9 */
#define USB_DESC_DEVICE           0x01
#define USB_DESC_CONFIGURATION    0x02
#define USB_DESC_STRING           0x03
#define USB_DESC_INTERFACE        0x04
#define USB_DESC_ENDPOINT         0x05
#define USB_DESC_DEVICE_QUALIFIER 0x06
#define USB_ENDPOINT_IN           0x80
#define USB_ENDPOINT_OUT          0x00
#define USB_ATTRIB_CONTROL        0x00
#define USB_ATTRIB_ISOCHRONOUS    0x01
#define USB_ATTRIB_BULK           0x02
#define USB_ATTRIB_INTERRUPT      0x03
#define USB_CLASS_AUDIO           0x01
#define USB_CLASS_COMM            0x02
#define USB_CLASS_HID             0x03
#define USB_CLASS_MASS_STORAGE    0x08
#define USB_CLASS_HUB             0x09
#define USB_CLASS_CDC_DATA        0x0a
#define USB_CLASS_VENDOR_SPEC     0xff
#define USB_TYPE_STANDARD         0x00
#define USB_TYPE_CLASS            0x20
#define USB_TYPE_VENDOR           0x40
#define USB_RECIPIENT_DEVICE      0x00
#define USB_RECIPIENT_INTERFACE   0x01
#define USB_RECIPIENT_ENDPOINT    0x02

typedef struct usbd_device_descriptor {
	_Uint8t  bLength;
	_Uint8t  bDescriptorType;
	_Uint16t bcdUSB;
	_Uint8t  bDeviceClass;
	_Uint8t  bDeviceSubClass;
	_Uint8t  bDeviceProtocol;
	_Uint8t  bMaxPacketSize0;
	_Uint16t idVendor;
	_Uint16t idProduct;
	_Uint16t bcdDevice;
	_Uint8t  iManufacturer;
	_Uint8t  iProduct;
	_Uint8t  iSerialNumber;
	_Uint8t  bNumConfigurations;
} __attribute__((__packed__)) usbd_device_descriptor_t;

typedef struct usbd_configuration_descriptor {
	_Uint8t  bLength;
	_Uint8t  bDescriptorType;
	_Uint16t wTotalLength;
	_Uint8t  bNumInterfaces;
	_Uint8t  bConfigurationValue;
	_Uint8t  iConfiguration;
	_Uint8t  bmAttributes;
	_Uint8t  MaxPower;
} __attribute__((__packed__)) usbd_configuration_descriptor_t;

typedef struct usbd_interface_descriptor {
	_Uint8t bLength;
	_Uint8t bDescriptorType;
	_Uint8t bInterfaceNumber;
	_Uint8t bAlternateSetting;
	_Uint8t bNumEndpoints;
	_Uint8t bInterfaceClass;
	_Uint8t bInterfaceSubClass;
	_Uint8t bInterfaceProtocol;
	_Uint8t iInterface;
} __attribute__((__packed__)) usbd_interface_descriptor_t;

typedef struct usbd_endpoint_descriptor {
	_Uint8t  bLength;
	_Uint8t  bDescriptorType;
	_Uint8t  bEndpointAddress;
	_Uint8t  bmAttributes;
	_Uint16t wMaxPacketSize;
	_Uint8t  bInterval;
} __attribute__((__packed__)) usbd_endpoint_descriptor_t;

typedef struct usbd_descriptor_generic {
	_Uint8t bLength;
	_Uint8t bDescriptorType;
} __attribute__((__packed__)) usbd_descriptor_generic_t;

typedef union usbd_descriptors {
	usbd_descriptor_generic_t       generic;
	usbd_device_descriptor_t        device;
	usbd_configuration_descriptor_t configuration;
	usbd_interface_descriptor_t     interface;
	usbd_endpoint_descriptor_t      endpoint;
} usbd_descriptors_t;

struct usbd_connection;
struct usbd_device;
struct usbd_pipe;
struct usbd_urb;
struct usbd_desc_node;

typedef struct usbd_device_ident {
	_Uint32t vendor;
	_Uint32t device;
	_Uint32t dclass;
	_Uint32t subclass;
	_Uint32t protocol;
} usbd_device_ident_t;

typedef struct usbd_device_instance {
	_Uint8t             path;
	_Uint8t             devno;
	_Uint16t            generation;
	usbd_device_ident_t ident;
	_Uint32t            config;
	_Uint32t            iface;
	_Uint32t            alternate;
} usbd_device_instance_t;

typedef struct usbd_funcs {
	_Uint32t nentries;
	void (*insertion)(struct usbd_connection *, usbd_device_instance_t *);
	void (*removal)(struct usbd_connection *, usbd_device_instance_t *);
	void (*event)(struct usbd_connection *, usbd_device_instance_t *,
	              _Uint16t);
} usbd_funcs_t;
#define _USBDI_NFUNCS \
	((sizeof(usbd_funcs_t) - sizeof(_Uint32t)) / sizeof(void *))

typedef struct usbd_connect_parm {
	const char          *path;
	_Uint16t             vusb;
	_Uint16t             vusbd;
	_Uint32t             flags;
	int                  argc;
	char               **argv;
	_Uint32t             evtbufsz;
	usbd_device_ident_t *ident;
	usbd_funcs_t        *funcs;
	_Uint16t             connect_wait;
	_Uint8t              evtprio;
	_Uint8t              __rsvd[13];
} usbd_connect_parm_t;

typedef struct usbd_hcd_info {
	_Uint16t vusb;
	_Uint16t vusbd;
	char     controller[8];
	_Uint32t capabilities;
	_Uint8t  ndev;
	_Uint8t  cindex;
	_Uint16t vhcd;
	_Uint32t max_td_io;
	_Uint8t  reserved[16];
} usbd_hcd_info_t;

__QNX_BEGIN_DECLS

int   usbd_connect(usbd_connect_parm_t *, struct usbd_connection **);
int   usbd_disconnect(struct usbd_connection *);
int   usbd_attach(struct usbd_connection *, usbd_device_instance_t *, size_t,
                  struct usbd_device **);
int   usbd_detach(struct usbd_device *);
void *usbd_device_extra(struct usbd_device *);
int   usbd_hcd_info(struct usbd_connection *, usbd_hcd_info_t *);

usbd_device_descriptor_t *usbd_device_descriptor(struct usbd_device *,
                                                 struct usbd_desc_node **);
usbd_configuration_descriptor_t *
usbd_configuration_descriptor(struct usbd_device *, _Uint8t,
                              struct usbd_desc_node **);
usbd_interface_descriptor_t *
usbd_interface_descriptor(struct usbd_device *, _Uint8t, _Uint8t, _Uint8t,
                          struct usbd_desc_node **);
usbd_endpoint_descriptor_t *usbd_endpoint_descriptor(struct usbd_device *,
                                                     _Uint8t, _Uint8t, _Uint8t,
                                                     _Uint8t,
                                                     struct usbd_desc_node **);
usbd_descriptors_t *usbd_parse_descriptors(struct usbd_device *,
                                           struct usbd_desc_node *, _Uint8t,
                                           int, struct usbd_desc_node **);
int   usbd_descriptor(struct usbd_device *, int, _Uint8t, _Uint16t, _Uint8t,
                      _Uint16t, _Uint8t *, size_t);
char *usbd_string(struct usbd_device *, _Uint8t, int);
int   usbd_select_config(struct usbd_device *, _Uint8t);
int   usbd_select_interface(struct usbd_device *, _Uint8t, _Uint8t);
int   usbd_reset_device(struct usbd_device *);

int usbd_open_pipe(struct usbd_device *, usbd_descriptors_t *,
                   struct usbd_pipe **);
int usbd_close_pipe(struct usbd_pipe *);
int usbd_abort_pipe(struct usbd_pipe *);
int usbd_reset_pipe(struct usbd_pipe *);

struct usbd_urb *usbd_alloc_urb(struct usbd_urb *);
struct usbd_urb *usbd_free_urb(struct usbd_urb *);
void            *usbd_alloc(size_t);
void             usbd_free(void *);
paddr_t          usbd_mphys(const void *);
int              usbd_setup_bulk(struct usbd_urb *, _Uint32t, void *, _Uint32t);
int usbd_setup_interrupt(struct usbd_urb *, _Uint32t, void *, _Uint32t);
int usbd_setup_vendor(struct usbd_urb *, _Uint32t, _Uint16t, _Uint16t, _Uint16t,
                      _Uint16t, void *, _Uint32t);
int usbd_io(struct usbd_urb *, struct usbd_pipe *,
            void (*)(struct usbd_urb *, struct usbd_pipe *, void *), void *,
            _Uint32t);
int usbd_urb_status(struct usbd_urb *, _Uint32t *, _Uint32t *);

__QNX_END_DECLS

#endif /* _SYS_USBDI_H_INCLUDED */
