#ifndef _AP2AP_APSTATISTICS_H_
#define _AP2AP_APSTATISTICS_H_

#if CONFIG_FUSIV_KERNEL_APSTATISTICS_PER_INTERFACE
struct ap2ap_fastpath_apStatistics_s
{
        unsigned long   rxPkt;
        unsigned long long  rxByte;
        unsigned long   txPkt;
        unsigned long long  txByte;
};


struct ap2ap_fastpath_apStatistics_ct
{
        unsigned long   rxPkt;
        unsigned long  rxByte;
        unsigned long   txPkt;
        unsigned long  txByte;
};
#endif // CONFIG_FUSIV_KERNEL_APSTATISTICS_PER_INTERFACE
#endif //_AP2AP_APSTATISTICS_H_
