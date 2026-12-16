em28xx_2ts-objs     := em28xx-video.o em28xx-i2c.o em28xx-cards.o em28xx-core.o 
em28xx-2ts-dvb-objs := em28xx-dvb.o

obj-$(CONFIG_VIDEO_EM28XX_2TS) += em28xx_2ts.o
obj-$(CONFIG_VIDEO_EM28XX_2TS_DVB) += em28xx-2ts-dvb.o

EXTRA_CFLAGS += -Idrivers/media/dvb/dvb-core
EXTRA_CFLAGS += -Idrivers/media/dvb/frontends
