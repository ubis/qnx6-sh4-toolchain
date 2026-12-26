/* SPDX-License-Identifier: 0BSD */
#ifndef _SYS_CPT_H_INCLUDED
#define _SYS_CPT_H_INCLUDED

#include <sys/types.h>

/* cam_flags */
#define CAM_DIS_AUTOSENSE 0x00000020
#define CAM_DIR_IN        0x00000040
#define CAM_DIR_OUT       0x00000080
#define CAM_DIR_NONE      0x000000c0

/* cam_status: a code under CAM_STATUS_MASK and two flags */
#define CAM_REQ_INPROG     0x00
#define CAM_REQ_CMP        0x01
#define CAM_REQ_ABORTED    0x02
#define CAM_REQ_CMP_ERR    0x04
#define CAM_BUSY           0x05
#define CAM_REQ_INVALID    0x06
#define CAM_PATH_INVALID   0x07
#define CAM_DEV_NOT_THERE  0x08
#define CAM_SEL_TIMEOUT    0x0a
#define CAM_CMD_TIMEOUT    0x0b
#define CAM_SCSI_BUS_RESET 0x0e
#define CAM_AUTOSENSE_FAIL 0x10
#define CAM_NO_HBA         0x11
#define CAM_DATA_RUN_ERR   0x12
#define CAM_STATUS_MASK    0x3f
#define CAM_SIM_QFRZN      0x40
#define CAM_AUTOSNS_VALID  0x80

/* cam_sense_ptr and cam_data_ptr are offsets from the start of the struct */
typedef struct cam_pass_thru {
	unsigned long cam_flags;
	_Uint8t       cam_path_id;
	_Uint8t       cam_target_id;
	_Uint8t       cam_target_lun;
	_Uint8t       cam_status;
	_Uint8t       cam_scsi_status;
	_Uint8t       __rsvd[2];
	_Uint8t       cam_sense_resid;
	unsigned long cam_resid;
	unsigned long cam_timeout;
	_Uint8t       cam_sense_len;
	_Uint8t       cam_cdb_len;
	_Uint16t      cam_sglist_cnt;
	unsigned long cam_sense_ptr;
	unsigned long cam_data_ptr;
	unsigned long cam_dxfer_len;
	_Uint8t       cam_cdb[16];
} CAM_PASS_THRU;

#endif /* _SYS_CPT_H_INCLUDED */
