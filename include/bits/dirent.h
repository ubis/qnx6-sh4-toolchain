/* SPDX-License-Identifier: 0BSD */
/* each offset word followed by its high half, as readdir() returns them */
struct dirent {
	ino_t    d_ino;
	unsigned d_ino_hi;
	off_t    d_offset;
	long     d_offset_hi;
	short    d_reclen;
	short    d_namelen;
	char     d_name[1];
};
