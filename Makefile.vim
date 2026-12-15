
PHONY += genfirmware
genfirmware:
	( cd ../../.. && ./firmware kernel fwgen_build )
