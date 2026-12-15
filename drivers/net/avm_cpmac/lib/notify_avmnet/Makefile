
extra-y			+= notify_avmnet

clean-files		+= libtest libnotify_avmnet.so.0.1 libnotify_avmnet.so.0 libnotify_avmnet.so notify_avmnet.o

ifeq ($(CONFIG_AR9),y)
PROCESSOR = CONFIG_AR9
endif 
ifeq ($(CONFIG_AR10),y)
PROCESSOR = CONFIG_AR10
endif 
ifeq ($(CONFIG_VR9),y)
PROCESSOR = CONFIG_VR9
endif 

$(src)/notify_avmnet: $(src)/notify_avmnet_cmd.c $(src)/libnotify_avmnet.so FORCE
	$(CROSS_COMPILE)gcc $(CFLAGS) -I$(src)/../../../../include -L$(src) -o $(src)/notify_avmnet $(src)/notify_avmnet_cmd.c -lnotify_avmnet -ldl
	cp $(src)/notify_avmnet $(INSTALL_MOD_PATH)/sbin/notify_avmnet
	$(CROSS_COMPILE)strip -s $(INSTALL_MOD_PATH)/sbin/notify_avmnet

$(src)/notify_avmnet.o: $(src)/notify_avmnet.c
	$(CROSS_COMPILE)gcc $(CFLAGS) -I$(src)/../../../../include -fPIC -DPIC -D$(PROCESSOR) -c $(src)/notify_avmnet.c -o $(src)/notify_avmnet.o

$(src)/libnotify_avmnet.so.0.1: $(src)/notify_avmnet.o
	$(CROSS_COMPILE)gcc $(CFLAGS) -I$(src)/../../../../include -shared -o $(src)/libnotify_avmnet.so.0.1 -Wl,-soname,libnotify_avmnet.so.0.1 $(src)/notify_avmnet.o

$(src)/libnotify_avmnet.so: $(src)/libnotify_avmnet.so.0.1 FORCE
	ln -f -s libnotify_avmnet.so.0.1 $(src)/libnotify_avmnet.so
	ln -f -s libnotify_avmnet.so.0.1 $(src)/libnotify_avmnet.so.0
	cp $(src)/libnotify_avmnet.so* $(INSTALL_MOD_PATH)/lib/
	cp $(src)/libnotify_avmnet.so* $(INSTALL_MOD_PATH)/lib/
	cp $(src)/notify_avmnet.h $(INSTALL_MOD_PATH)/include/
	$(CROSS_COMPILE)strip -s $(INSTALL_MOD_PATH)/lib/libnotify_avmnet.so.0.1


