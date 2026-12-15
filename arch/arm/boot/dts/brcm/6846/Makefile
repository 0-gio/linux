dtb-y    := $(patsubst $(src)/%.dts,%.dtb, $(wildcard $(src)/*.dts))

always	:=  $(dtb-y)

.PHONY:dtsb_clean
dtbs_clean:
	rm -vf *.dtb .*.tmp .*.cmd
