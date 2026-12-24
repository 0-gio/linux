#ifndef __dectsync_h__
#define __dectsync_h__

void dectsync_init(unsigned int dmadescriptor_cnt);
int dectsync_checksyncmode(struct _pcmlink_dsp_mips *pmemshared, short *p);
int dectsync_preparesyncmode(void *p, unsigned int timeslots);
char *dectsync_status(char *buf, int size);

extern volatile unsigned int dectslotsync;
static inline unsigned int dectsync_synced(void) {
    return dectslotsync;
}
#define CTRL_SLOT               5
#endif/*--- #ifndef __dectsync_h__ ---*/
