
extra-y			+= libtest

clean-files		+= libtest libnotify_avmnet.so.0.1 libnotify_avmnet.so.0 libnotify_avmnet.so notify_avmnet.o

$(src)/libtest: $(src)/test.c $(src)/libnotify_avmnet.so FORCE
	$(CROSS_COMPILE)gcc $(CFLAGS) -I$(src)/../../../../include -L$(src) -o $(src)/libtest $(src)/test.c -lnotify_avmnet -ldl
	cp $(src)/libtest $(INSTALL_MOD_PATH)/sbin/libtest

$(src)/notify_avmnet.o: $(src)/notify_avmnet.c
	$(CROSS_COMPILE)gcc $(CFLAGS) -I$(src)/../../../../include -fPIC -DPIC -c $(src)/notify_avmnet.c -o $(src)/notify_avmnet.o

$(src)/libnotify_avmnet.so.0.1: $(src)/notify_avmnet.o
	$(CROSS_COMPILE)gcc $(CFLAGS) -I$(src)/../../../../include -shared -o $(src)/libnotify_avmnet.so.0.1 -Wl,-soname,libnotify_avmnet.so.0.1 $(src)/notify_avmnet.o

$(src)/libnotify_avmnet.so: $(src)/libnotify_avmnet.so.0.1 
	ln -f -s libnotify_avmnet.so.0.1 $(src)/libnotify_avmnet.so
	ln -f -s libnotify_avmnet.so.0.1 $(src)/libnotify_avmnet.so.0
	cp $(src)/libnotify_avmnet.so* $(INSTALL_MOD_PATH)/lib/
	cp $(src)/libnotify_avmnet.so* $(INSTALL_MOD_PATH)/lib/
	cp $(src)/notify_avmnet.h $(INSTALL_MOD_PATH)/include/

