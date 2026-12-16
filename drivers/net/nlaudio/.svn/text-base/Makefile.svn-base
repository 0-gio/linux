#
# Makefile for the Linux "Tulip" family network device drivers.
#

EXTRA_CFLAGS := -Wno-unused-parameter

obj-$(CONFIG_AVM_NET_LINK_AUDIO) += ulpcmlink.o nlaudio.o

# Declare multi-part drivers.

ulpcmlink-objs := datastruct.o listqueue.o parser.o acsrpc.o kernsock.o main.o

nlaudio-objs := old_drain.o old_idrain.o old_input.o old_l2.o old_l3.o old_l4.o old_l7.o old_main.o old_output.o old_params.o old_queue.o old_session.o old_tools.o old_kmemory.o
