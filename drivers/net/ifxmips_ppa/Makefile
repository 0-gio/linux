obj-$(CONFIG_IFX_PPA)		+= platform/ ppa_api/

extra-y			+= ifx_ppa.sh init_a5.script ppacmd

$(src)/ifx_ppa.sh: FORCE
	rm -f $(src)/ifx_ppa.sh
	echo '#! /bin/sh' >>$(src)/ifx_ppa.sh
	echo 'start_ppa() {' >>$(src)/ifx_ppa.sh
	echo 'temp=`grep ifx_ppa /proc/devices`' >>$(src)/ifx_ppa.sh
	echo 'b_major=$${temp%%ifx_ppa}' >>$(src)/ifx_ppa.sh
	echo 'mknod /dev/ifx_ppa c $$b_major 0' >>$(src)/ifx_ppa.sh
	echo '}' >>$(src)/ifx_ppa.sh
	echo 'start_ppa & ' >>$(src)/ifx_ppa.sh
	if [ ! -d $(INSTALL_MOD_PATH)/etc/init.d ]; then \
		echo "  MKDIR $(INSTALL_MOD_PATH)/etc/init.d" ; \
		mkdir -p "$(INSTALL_MOD_PATH)/etc/init.d" ; \
	fi
	cp $(src)/ifx_ppa.sh $(INSTALL_MOD_PATH)/etc/init.d/ifx_ppa.sh

$(src)/init_a5.script: FORCE
	rm -f $(src)/init_a5.script
	echo '# WAN Configuration' >> $(src)/init_a5.script
	echo 'section wan' >> $(src)/init_a5.script
	echo 'ip-header-check enable' >> $(src)/init_a5.script
	echo 'tcp-udp-header-check enable' >> $(src)/init_a5.script
	echo 'drop-on-error disable' >> $(src)/init_a5.script
	echo 'unicast-drop-on-miss disable' >> $(src)/init_a5.script
	echo 'multicast-drop-on-miss disable' >> $(src)/init_a5.script
	echo 'max-unicast-sessions 160' >> $(src)/init_a5.script
	echo 'interface eth1' >> $(src)/init_a5.script
	echo 'end' >> $(src)/init_a5.script
	echo '' >> $(src)/init_a5.script
	echo '# LAN Configuration' >> $(src)/init_a5.script
	echo 'section lan' >> $(src)/init_a5.script
	echo 'ip-header-check enable' >> $(src)/init_a5.script
	echo 'tcp-udp-header-check enable' >> $(src)/init_a5.script
	echo 'drop-on-error disable' >> $(src)/init_a5.script
	echo 'unicast-drop-on-miss disable' >> $(src)/init_a5.script
	echo 'multicast-drop-on-miss disable' >> $(src)/init_a5.script
	echo 'max-unicast-sessions 160' >> $(src)/init_a5.script
	echo 'interface eth0' >> $(src)/init_a5.script
	echo '#interface eth1' >> $(src)/init_a5.script
	echo '#interface br0' >> $(src)/init_a5.script
	echo 'end' >> $(src)/init_a5.script
	echo '' >> $(src)/init_a5.script
	echo 'max-multicast-sessions 64' >> $(src)/init_a5.script
	echo 'tcp-threshold 2' >> $(src)/init_a5.script
	echo 'udp-threshold 1' >> $(src)/init_a5.script
	echo '' >> $(src)/init_a5.script
	if [ ! -d $(INSTALL_MOD_PATH)/etc ]; then \
		echo "  MKDIR $(INSTALL_MOD_PATH)/etc" ; \
		mkdir -p "$(INSTALL_MOD_PATH)/etc" ; \
	fi
	cp $(src)/init_a5.script $(INSTALL_MOD_PATH)/etc/init_a5.script

$(src)/ppacmd: FORCE
	$(CROSS_COMPILE)gcc $(CFLAGS) -O2 -I$(src)/../../../include -o $(src)/ppacmd $(src)/ppacmd.c
	cp $(src)/ppacmd $(INSTALL_MOD_PATH)/sbin/ppacmd

