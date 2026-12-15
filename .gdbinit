####################################################################################
#
####################################################################################
#
target remote 172.16.199.202:2001
#
monitor reset halt
shell sleep 1
#     DSP Memory
mem 0xA1000000 0xA1018000 rw 32 nocache
#     2 MByte Flash
mem 0x90000000 0x90200000 ro 16 nocache
#     4 KByte internal RAM
mem 0xA0000000 0xA0001000 rw 32 nocache
#     64 KByte internal ROM
mem 0xBFC00000 0xBFC10000 ro 32 nocache
set endian little
break *0xbfc00200
####################################################################################
define kernel
    monitor reset run
    delete breakpoints
    symbol-file vmlinux.debug
#    source source-dirs
    break *0xbfc00200
    echo ENTER: break slab.c:497\n
    echo ENTER: condition <slab-breakpoint> (cachep->gfporder > 3)\n
    echo ENTER: break page_alloc.c:453\n
    echo ENTER: condition <page_alloc-breakpoint> (order > 3)\n
    echo ENTER: display current->comm\n
    echo ENTER: display cachep->gfporder\n
    echo ENTER: dir <dirs>\n
    continue
end
####################################################################################
define tiatm-1
    shell /home/mipsel/compiler/bin/mipsel-glibc-linux-objdump --section-headers drivers/atm/tiatm.o 
    display/x *module_list
    display/x (unsigned int)module_list + sizeof(*module_list)
end
####################################################################################
define cause
    if $sr & 0x2
        echo exception cause is (dec): 
        p ( $cause >> 2 ) & ((1 << 5) - 1)
        if $cause & (1 << 31) 
            echo in delay slot\n
        end 
        if $cause & (1 << 9) 
            echo software interrupt 1\n
        end 
        if $cause & (1 << 8) 
            echo software interrupt 0\n
        end 
    else
        echo no exception\n
    end
end
####################################################################################
# SDRAM aktivieren
# echo Activate SDRAM\n
# unreset
# set *0xA8611600 = 0x403C5
# system cloc
# set *0xA8610A20 = 0
# set *0xA8610A30 = 0x000027FF
# MIPS clock
# set *0xA8610A40 = 0
# set *0xA8610A50 = 0x000027FF
# EMIF
# set *0xA8610810 = 0x00200101
# set *0xA8610804 = 0x40000080      
# set *0xA8610808 = 0x000020a0      
# set *0xA861080C = 0x00000190
####################################################################################
echo possible macros are: writer, urlader, firmware, elfloader, run_firmware\n\n
