/* SPDX-License-Identifier: 0BSD */
/* 72 bytes */
struct stat {
	ino_t     st_ino;
	unsigned  st_ino_hi;
	off_t     st_size;
	long      st_size_hi;
	dev_t     st_dev;
	dev_t     st_rdev;
	uid_t     st_uid;
	gid_t     st_gid;
	time_t    st_mtime;
	time_t    st_atime;
	time_t    st_ctime;
	mode_t    st_mode;
	nlink_t   st_nlink;
	blksize_t st_blocksize;
	int       st_nblocks;
	blksize_t st_blksize;
	blkcnt_t  st_blocks;
	unsigned  st_blocks_hi;
};
