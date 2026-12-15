em28xx-2ts-y += em28xx-video.o em28xx-i2c.o em28xx-cards.o em28xx-core.o 

em28xx-2ts-dvb-objs := em28xx-dvb.o

obj-$(CONFIG_VIDEO_EM28XX_2TS) += em28xx-2ts.o
obj-$(CONFIG_VIDEO_EM28XX_2TS_DVB) += em28xx-2ts-dvb.o

ccflags-y += -Idrivers/media/i2c
ccflags-y += -Idrivers/media/dvb-core
ccflags-y += -Idrivers/media/dvb-frontends
