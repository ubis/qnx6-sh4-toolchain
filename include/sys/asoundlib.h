/* SPDX-License-Identifier: 0BSD */
#ifndef _SYS_ASOUNDLIB_H_INCLUDED
#define _SYS_ASOUNDLIB_H_INCLUDED

#include <stdint.h>
#include <sys/types.h>
#include <sys/time.h>
#include <_qnx.h>

#define SND_PCM_OPEN_PLAYBACK 0x0001
#define SND_PCM_OPEN_CAPTURE  0x0002
#define SND_PCM_OPEN_DUPLEX   0x0003
#define SND_PCM_OPEN_NONBLOCK 0x1000

#define SND_PCM_CHANNEL_PLAYBACK 0
#define SND_PCM_CHANNEL_CAPTURE  1

#define SND_PCM_MODE_UNKNOWN 0
#define SND_PCM_MODE_BLOCK   1
#define SND_PCM_MODE_STREAM  2

#define SND_PCM_SFMT_U8       0
#define SND_PCM_SFMT_S8       1
#define SND_PCM_SFMT_U16_LE   2
#define SND_PCM_SFMT_U16_BE   3
#define SND_PCM_SFMT_S16_LE   4
#define SND_PCM_SFMT_S16_BE   5
#define SND_PCM_SFMT_U24_LE   6
#define SND_PCM_SFMT_U24_BE   7
#define SND_PCM_SFMT_S24_LE   8
#define SND_PCM_SFMT_S24_BE   9
#define SND_PCM_SFMT_U32_LE   10
#define SND_PCM_SFMT_U32_BE   11
#define SND_PCM_SFMT_S32_LE   12
#define SND_PCM_SFMT_S32_BE   13
#define SND_PCM_SFMT_A_LAW    14
#define SND_PCM_SFMT_MU_LAW   15
#define SND_PCM_SFMT_FLOAT_LE 19
#define SND_PCM_SFMT_FLOAT_BE 20
#define SND_PCM_SFMT_S16      SND_PCM_SFMT_S16_LE

#define SND_PCM_START_DATA 1
#define SND_PCM_START_FULL 2
#define SND_PCM_START_GO   3

#define SND_PCM_STOP_STOP     1
#define SND_PCM_STOP_ROLLOVER 2

#define SND_PCM_STATUS_NOTREADY 0
#define SND_PCM_STATUS_READY    1
#define SND_PCM_STATUS_PREPARED 2
#define SND_PCM_STATUS_RUNNING  3
#define SND_PCM_STATUS_UNDERRUN 4
#define SND_PCM_STATUS_OVERRUN  5
#define SND_PCM_STATUS_UNSECURE 6
#define SND_PCM_STATUS_PAUSED   10
#define SND_PCM_STATUS_ERROR    10000

#define SND_PCM_PARAMS_BAD_MODE   1
#define SND_PCM_PARAMS_BAD_START  2
#define SND_PCM_PARAMS_BAD_STOP   3
#define SND_PCM_PARAMS_BAD_FORMAT 4
#define SND_PCM_PARAMS_BAD_RATE   5
#define SND_PCM_PARAMS_BAD_VOICES 6
#define SND_PCM_PARAMS_NO_CHANNEL 10

typedef struct snd_pcm snd_pcm_t;

typedef union snd_pcm_sync {
	uint8_t  id[16];
	uint16_t id16[8];
	uint32_t id32[4];
	uint64_t id64[2];
} snd_pcm_sync_t;

typedef struct snd_pcm_digital {
	uint8_t dig_status[24];
	uint8_t dig_subcode[147];
	uint8_t dig_valid        : 1;
	uint8_t dig_subcode_valid: 1;
	uint8_t dig_pad          : 6;
	uint8_t dig_subframe[4];
	uint8_t dig_reserved[128];
} snd_pcm_digital_t;

typedef struct snd_pcm_format {
	uint32_t interleave: 1;
	int32_t format;
	int32_t rate;
	int32_t voices;
	int32_t special;
	uint8_t reserved[124];
} snd_pcm_format_t;

typedef struct snd_pcm_voice_conversion {
	uint32_t app_voices;
	uint32_t hw_voices;
	uint32_t matrix[32];
} snd_pcm_voice_conversion_t;

typedef struct snd_mixer_eid {
	int32_t type;
	char    name[36];
	int32_t index;
	uint8_t reserved[120];
	int32_t weight;
} snd_mixer_eid_t;

typedef struct snd_mixer_gid {
	int32_t type;
	char    name[32];
	int32_t index;
	uint8_t reserved[124];
	int32_t weight;
} snd_mixer_gid_t;

typedef struct snd_pcm_info {
	uint32_t type;
	uint32_t flags;
	uint8_t  id[64];
	char     name[80];
	int32_t  playback;
	int32_t  capture;
	int32_t  card;
	int32_t  device;
	int32_t  shared_card;
	int32_t  shared_device;
	uint8_t  reserved[128];
} snd_pcm_info_t;

typedef struct snd_pcm_channel_info {
	int32_t           subdevice;
	char              subname[36];
	int32_t           channel;
	int32_t           zero1;
	int32_t           zero2[4];
	uint32_t          flags;
	uint32_t          formats;
	uint32_t          rates;
	int32_t           min_rate;
	int32_t           max_rate;
	int32_t           min_voices;
	int32_t           max_voices;
	int32_t           max_buffer_size;
	int32_t           min_fragment_size;
	int32_t           max_fragment_size;
	int32_t           fragment_align;
	int32_t           fifo_size;
	int32_t           transfer_block_size;
	uint8_t           zero3[4];
	snd_pcm_digital_t dig_mask;
	uint32_t          zero4;
	int32_t           mixer_device;
	snd_mixer_eid_t   mixer_eid;
	snd_mixer_gid_t   mixer_gid;
	uint8_t           reserved[128];
} snd_pcm_channel_info_t;

typedef struct snd_pcm_channel_params {
	int32_t           channel;
	int32_t           mode;
	snd_pcm_sync_t    sync;
	snd_pcm_format_t  format;
	snd_pcm_digital_t digital;
	int32_t           start_mode;
	int32_t           stop_mode;
	int32_t           time: 1, ust_time: 1;
	uint32_t          why_failed;
	union {
		struct {
			int32_t queue_size;
			int32_t fill;
			int32_t max_fill;
			uint8_t reserved[124];
		} stream;
		struct {
			int32_t frag_size;
			int32_t frags_min;
			int32_t frags_max;
			uint8_t reserved[124];
		} block;
		uint8_t reserved[128];
	} buf;
	uint8_t reserved[128];
} snd_pcm_channel_params_t;

typedef struct snd_pcm_channel_setup {
	int32_t           channel;
	int32_t           mode;
	snd_pcm_format_t  format;
	snd_pcm_digital_t digital;
	union {
		struct {
			int32_t queue_size;
			uint8_t reserved[124];
		} stream;
		struct {
			int32_t frag_size;
			int32_t frags;
			int32_t frags_min;
			int32_t frags_max;
			uint8_t reserved[128];
		} block;
		uint8_t reserved[128];
	} buf;
	int16_t          msbits_per_sample;
	int16_t          pad1;
	int32_t          mixer_device;
	snd_mixer_eid_t *mixer_eid;
	snd_mixer_gid_t *mixer_gid;
	uint8_t          mmap_valid : 1;
	uint8_t          mmap_active: 1;
	uint8_t          mmap_pad   : 6;
	uint8_t          reserved[108];
} snd_pcm_channel_setup_t;

typedef struct snd_pcm_channel_status {
	int32_t        channel;
	int32_t        mode;
	int32_t        status;
	uint32_t       scount;
	struct timeval stime;
	uint64_t       ust_stime;
	int32_t        frag;
	int32_t        count;
	int32_t        free;
	int32_t        underrun;
	int32_t        overrun;
	int32_t        overrange;
	uint32_t       subbuffered;
	uint8_t        reserved[124];
} snd_pcm_channel_status_t;

__QNX_BEGIN_DECLS

int     snd_pcm_open(snd_pcm_t **, int, int, int);
int     snd_pcm_open_preferred(snd_pcm_t **, int *, int *, int);
int     snd_pcm_open_name(snd_pcm_t **, const char *, int);
int     snd_pcm_close(snd_pcm_t *);
int     snd_pcm_file_descriptor(snd_pcm_t *, int);
int     snd_pcm_nonblock_mode(snd_pcm_t *, int);
int     snd_pcm_info(snd_pcm_t *, snd_pcm_info_t *);
int     snd_pcm_channel_info(snd_pcm_t *, snd_pcm_channel_info_t *);
int     snd_pcm_channel_params(snd_pcm_t *, snd_pcm_channel_params_t *);
int     snd_pcm_channel_setup(snd_pcm_t *, snd_pcm_channel_setup_t *);
int     snd_pcm_channel_status(snd_pcm_t *, snd_pcm_channel_status_t *);
int     snd_pcm_channel_prepare(snd_pcm_t *, int);
int     snd_pcm_channel_flush(snd_pcm_t *, int);
int     snd_pcm_playback_drain(snd_pcm_t *);
ssize_t snd_pcm_write(snd_pcm_t *, const void *, size_t);
ssize_t snd_pcm_read(snd_pcm_t *, void *, size_t);

int      snd_pcm_plugin_info(snd_pcm_t *, snd_pcm_channel_info_t *);
int      snd_pcm_plugin_params(snd_pcm_t *, snd_pcm_channel_params_t *);
int      snd_pcm_plugin_setup(snd_pcm_t *, snd_pcm_channel_setup_t *);
int      snd_pcm_plugin_status(snd_pcm_t *, snd_pcm_channel_status_t *);
int      snd_pcm_plugin_prepare(snd_pcm_t *, int);
int      snd_pcm_plugin_flush(snd_pcm_t *, int);
int      snd_pcm_plugin_playback_drain(snd_pcm_t *);
unsigned snd_pcm_plugin_set_disable(snd_pcm_t *, unsigned);
ssize_t  snd_pcm_plugin_write(snd_pcm_t *, const void *, size_t);
ssize_t  snd_pcm_plugin_read(snd_pcm_t *, void *, size_t);

#define PLUGIN_DISABLE_BUFFER_PARTIAL_BLOCKS 0x0001
#define PLUGIN_DISABLE_MMAP                  0x0002

__QNX_END_DECLS

#endif /* _SYS_ASOUNDLIB_H_INCLUDED */
