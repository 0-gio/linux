/*--------------------------------------------------------------------------------*\
 * Audio/SPI Interface fuer WLAN-Repeater
\*--------------------------------------------------------------------------------*/
#ifndef __linux_pcmlink_audio_h__
#define __linux_pcmlink_audio_h__

#define SPI_FM_CS               0
#define SPI_DAC_CS              1

#define SPI_FM_READ_BUFFER_LEN 16
#define SPI_FM_WRITE_BUFFER_LEN 7      /*--- das ctrl-Byte + Cmd werden zusammengefasst und extra ---*/

#define SPI_DAC_READ_BUFFER_LEN     1
#define SPI_DAC_WRITE_BUFFER_LEN    1

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _pcmlink_audio {
    /*--------------------------------------------------------------------------------*\
     * *smp_buf: Zieladresse setzen: NULL keine Daten zur Schnittstelle
     * smp_buf muss mit (channels * smp_fifo_count * sizeof(short)) gefuellt sein
     * channels: z.Z. 2 (Stereo l/r interleaved) 
    \*--------------------------------------------------------------------------------*/
    void (*pcmlink_audio_get)(short **smp_buf);
    /*--------------------------------------------------------------------------------*\
     * Buffer darf vom Aufrufer wieder verwendet werden
    \*--------------------------------------------------------------------------------*/
    void (*pcmlink_audio_free)(short *smp_buf);
    /*--------------------------------------------------------------------------------*\
     * Signalisierung Fernbedienungscodes
    \*--------------------------------------------------------------------------------*/
    void (*pcmlink_audio_remotecontrol)(unsigned int addrcmd);
};
/*--------------------------------------------------------------------------------*\
 * Audio anmelden am pcmlink-Treiber
 * pcmlink_audio:  Callbacks
 * smp_fifo_count: liefert die Anzahl der Samples pro Aufruf (pro Channel) zurueck
 * ret: 0 ok
\*--------------------------------------------------------------------------------*/
int pcmlink_audio_register(struct _pcmlink_audio *pcmlink_audio, int *smp_fifo_count, int *channel);

/*--------------------------------------------------------------------------------*\
 * Audio abmelden am pcmlink-Treiber
\*--------------------------------------------------------------------------------*/
void pcmlink_audio_unregister(void);

/*--------------------------------------------------------------------------------*\
 * SPI read
 * CS: Chipselect: 0 FM-Transmitter - (bufferlen = 16) 
 *                 1 DAC            - (bufferlen = 1)
 * ret: 0 im CS-0-Fall
 *      Ergebnis im CS-1-Fall
\*--------------------------------------------------------------------------------*/
unsigned int pcmlink_audio_spiread(unsigned int cs, unsigned int addr, unsigned char *spi_data, int bufferlen);
/*--------------------------------------------------------------------------------*\
 * SPI write
 * CS: Chipselect: 0 FM-Transmitter - (bufferlen = 7)
 *                 1 DAC            - (bufferlen = 1)
\*--------------------------------------------------------------------------------*/
void pcmlink_audio_spiwrite(unsigned int cs, unsigned int addr, unsigned char *spi_data, int bufferlen);
/*--------------------------------------------------------------------------------*\
 * SPI Status
 * CS: Chipselect: 0 FM-Transmitter
 *                 1 Register-Übersicht
\*--------------------------------------------------------------------------------*/
unsigned int pcmlink_audio_spistatus(unsigned int cs);

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int pcmlink_audio_readconfig(unsigned int addr);

/*--------------------------------------------------------------------------------*\
 * Achtung! Asynchron - ein nachfolgendes (sofortiges) Lesen ergibt nicht diesen Wert
\*--------------------------------------------------------------------------------*/
void pcmlink_audio_writeconfig(unsigned int addr, unsigned int val);
#endif/*--- #ifndef __linux_pcmlink_audio_h__ ---*/
