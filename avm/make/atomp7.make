.lha.options: $(MAKEFILES)
	@echo "  GEN     $@"
	rm -f $@
	echo "-l 0x40b20000 -e 0x40b20000 -LE" >> $@

# vim: set ft=make noexpandtab ts=8:
