#
# Makefile for the Linux PPP network device drivers.
#

# AVM/TKL: MERGE fixed relative include paths
LINUXINCLUDE +=  -Ifusiv_src/ikanos/fusiv_include/ap_code/inc \
                -Ifusiv_src/ikanos/fusiv_include/drivers/inc \
                -Ifusiv_src/ikanos/fusiv_drivers/ap_code 

obj-$(CONFIG_PPP) += ppp_generic.o
obj-$(CONFIG_PPP_ASYNC) += ppp_async.o
obj-$(CONFIG_PPP_BSDCOMP) += bsd_comp.o
obj-$(CONFIG_PPP_DEFLATE) += ppp_deflate.o
obj-$(CONFIG_PPP_MPPE) += ppp_mppe.o
obj-$(CONFIG_PPP_SYNC_TTY) += ppp_synctty.o
obj-$(CONFIG_PPPOE) += pppox.o pppoe.o
obj-$(CONFIG_PPPOL2TP) += pppox.o
obj-$(CONFIG_PPTP) += pppox.o pptp.o
