obj-y += testcases.dtb.o

# enable creation of __symbols__ node
DTC_FLAGS_overlay += -@
DTC_FLAGS_overlay_bad_phandle += -@
DTC_FLAGS_overlay_bad_symbol += -@
DTC_FLAGS_overlay_base += -@
DTC_FLAGS_testcases += -@

# suppress warnings about intentional errors
DTC_FLAGS_testcases += -Wno-interrupts_property

.PRECIOUS: \
	$(obj)/%.dtb.S \
	$(obj)/%.dtb

targets += testcases.dtb testcases.dtb.S
