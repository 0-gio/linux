obj-$(CONFIG_IFX_PPA)		+= platform/ ppa_api/

# extra-y			+= ppacmd


$(src)/ppacmd: FORCE
	$(CROSS_COMPILE)gcc $(CFLAGS) -O2 -I$(src)/../../../include -o $(src)/ppacmd $(src)/ppacmd.c
	cp $(src)/ppacmd $(INSTALL_MOD_PATH)/sbin/ppacmd
	$(CROSS_COMPILE)strip -s $(INSTALL_MOD_PATH)/sbin/ppacmd
	cp $(src)/ppa_ata_mode.sh $(INSTALL_MOD_PATH)/etc/init.d/ppa_ata_mode.sh
	#cp $(src)/debug_ppa_init.sh $(INSTALL_MOD_PATH)/etc/init.d/debug_ppa_init.sh
	#cp $(src)/setup_ppa_debug.sh $(INSTALL_MOD_PATH)/etc/init.d/setup_ppa_debug.sh
	#cp $(src)/traceit.sh $(INSTALL_MOD_PATH)/etc/init.d/traceit.sh
