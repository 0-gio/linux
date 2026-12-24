#! /usr/bin/perl -w

use strict;
use warnings;

use lib "..";
use lib "../Generate/shell";
use Generate::shell::read_config;

my %produkte;
my @produkt_names;
my %select;

$select{produkt} = "";
$select{name} = "";

foreach my $argv (@ARGV) {
    if($argv =~ /PRODUKTE=.*/) {
        $argv =~ s/PRODUKTE=(.*)/$1/;
        $select{produkt} = $argv;
    }
    if($argv =~ /GENERIC_NAME=.*/) {
        $argv =~ s/GENERIC_NAME=(.*)/$1/;
        $select{name} = $argv;
    }
}

my %emif_config;


            
            
            
            
$emif_config{mipsel}{default_8mb} = {
	"CONFIG_EMIF_ASYNC_CONFIG" => "0x40000080",
	"CONFIG_EMIF_SDRAM_BANK" => "0x00006020",
	"CONFIG_EMIF_SDRAM_REFRESH" => "0x000007ab",
	"CONFIG_EMIF_ASYNC_BANK1" => "0xB00581",
	"CONFIG_EMIF_ASYNC_BANK2" => "0x10908700",
	"CONFIG_EMIF_ASYNC_BANK3" => "0x05a62d34",
	"CONFIG_EMIF_ASYNC_BANK4" => "0x05a62d36",
	"CONFIG_EMIF_SDRAM_TIMING" => "0x02215818"
};
$emif_config{mipsel}{default_16mb} = {
	"CONFIG_EMIF_ASYNC_CONFIG" => "0x40000080",
	"CONFIG_EMIF_SDRAM_BANK" => "0x00006021",
	"CONFIG_EMIF_SDRAM_REFRESH" => "0x000007ab",
	"CONFIG_EMIF_ASYNC_BANK1" => "0xB00581",
	"CONFIG_EMIF_ASYNC_BANK2" => "0x10908700",
	"CONFIG_EMIF_ASYNC_BANK3" => "0x05a62d34",
	"CONFIG_EMIF_ASYNC_BANK4" => "0x05a62d36",
	"CONFIG_EMIF_SDRAM_TIMING" => "0x02215818"
};

##########################################################################################
# 32MB SDRAM-SIZE
# Timing ASYNC_BANK1 - Flash 125MHz Takt
# w_setup 8ns, w_strobe 96ns, w_hold 8ns; r_setup 8ns, r_strobe 96ns, r_hold 8ns 
##########################################################################################
$emif_config{mipsel}{default_32mb} = {
	"CONFIG_EMIF_ASYNC_CONFIG" => "0x40000080",
	"CONFIG_EMIF_SDRAM_BANK" => "0x00006021",
	"CONFIG_EMIF_SDRAM_REFRESH" => "0x000003D5",
	"CONFIG_EMIF_ASYNC_BANK1" => "0xB00581",
	"CONFIG_EMIF_ASYNC_BANK2" => "0x10908700",
	"CONFIG_EMIF_ASYNC_BANK3" => "0x05a62d34",
	"CONFIG_EMIF_ASYNC_BANK4" => "0x05a62d36",
	"CONFIG_EMIF_SDRAM_TIMING" => "0x02215818"
};

##########################################################################################
# 64MB SDRAM-SIZE
# Timing ASYNC_BANK1 - Flash 125MHz Takt
# w_setup 8ns, w_strobe 96ns, w_hold 8ns; r_setup 8ns, r_strobe 96ns, r_hold 8ns 
##########################################################################################
$emif_config{mipsel}{default_64mb} = {
	"CONFIG_EMIF_ASYNC_CONFIG" => "0x40000080",
	"CONFIG_EMIF_SDRAM_BANK" => "0x00006022",
	"CONFIG_EMIF_SDRAM_REFRESH" => "0x000003D5",
	"CONFIG_EMIF_ASYNC_BANK1" => "0xB00581",
	"CONFIG_EMIF_ASYNC_BANK2" => "0x10908700",
	"CONFIG_EMIF_ASYNC_BANK3" => "0x05a62d34",
	"CONFIG_EMIF_ASYNC_BANK4" => "0x05a62d36",
	"CONFIG_EMIF_SDRAM_TIMING" => "0x02215818"
};

##########################################################################################
# 128MB SDRAM-SIZE
# Timing ASYNC_BANK1 - Flash 99MHz Takt
# w_setup 10ns, w_strobe 110ns, w_hold 10ns; r_setup 10ns, r_strobe 120ns, r_hold 10ns 
# sdram_bank 4-Baenke
##########################################################################################
$emif_config{arm926}{default_128mb_arm} = {
	"CONFIG_EMIF_ASYNC_CONFIG" => "0x40000080",
	"CONFIG_EMIF_SDRAM_BANK" => "0x00008822",
	"CONFIG_EMIF_SDRAM_REFRESH" => "0x000004F0",
	"CONFIG_EMIF_ASYNC_BANK1" => "0xB00601",
	"CONFIG_EMIF_ASYNC_BANK2" => "0x3FFFFFFD",
	"CONFIG_EMIF_ASYNC_BANK3" => "0x3FFFFFFD",
	"CONFIG_EMIF_ASYNC_BANK4" => "0x3FFFFFFD",
	"CONFIG_EMIF_SDRAM_TIMING" => "0x28923211"
};
            
##########################################################################################
# 256MB SDRAM-SIZE
# Timing ASYNC_BANK1 - Flash 99MHz Takt
# w_setup 10ns, w_strobe 110ns, w_hold 10ns; r_setup 10ns, r_strobe 120ns, r_hold 10ns 
# sdram_bank 8-Baenke
##########################################################################################
$emif_config{arm926}{default_256mb_arm} = {
	"CONFIG_EMIF_ASYNC_CONFIG" => "0x40000080",
	"CONFIG_EMIF_SDRAM_BANK" => "0x00008832",
	"CONFIG_EMIF_SDRAM_REFRESH" => "0x000004F0",
	"CONFIG_EMIF_ASYNC_BANK1" => "0xB00601",
	"CONFIG_EMIF_ASYNC_BANK2" => "0x3FFFFFFD",
	"CONFIG_EMIF_ASYNC_BANK3" => "0x3FFFFFFD",
	"CONFIG_EMIF_ASYNC_BANK4" => "0x3FFFFFFD",
	"CONFIG_EMIF_SDRAM_TIMING" => "0x28923211"
};

##########################################################################################
# 256MB SDRAM-SIZE
# Timing ASYNC_BANK1 - Flash 99MHz Takt
# w_setup 10ns, w_strobe 110ns, w_hold 10ns; r_setup 10ns, r_strobe 120ns, r_hold 10ns 
# sdram_bank 8-Baenke
##########################################################################################
$emif_config{arm1176}{default_256mb_arm} = {
	"CONFIG_EMIF_ASYNC_CONFIG" => "0x40000080",
	"CONFIG_EMIF_SDRAM_BANK" => "0x00008832",
	"CONFIG_EMIF_SDRAM_REFRESH" => "0x000004F0",
	"CONFIG_EMIF_ASYNC_BANK1" => "0xB00601",
	"CONFIG_EMIF_ASYNC_BANK2" => "0x3FFFFFFD",
	"CONFIG_EMIF_ASYNC_BANK3" => "0x3FFFFFFD",
	"CONFIG_EMIF_ASYNC_BANK4" => "0x3FFFFFFD",
	"CONFIG_EMIF_SDRAM_TIMING" => "0x28923211"
};

##########################################################################################
# 256MB SDRAM-SIZE
##########################################################################################
$emif_config{ar9}{default_256mb_mips34} = {
	"CONFIG_EMIF_ASYNC_CONFIG" => "0x40000080",
	"CONFIG_EMIF_SDRAM_BANK" => "0x00008832",
	"CONFIG_EMIF_SDRAM_REFRESH" => "0x000004F0",
	"CONFIG_EMIF_ASYNC_BANK1" => "0xB00601",
	"CONFIG_EMIF_ASYNC_BANK2" => "0x3FFFFFFD",
	"CONFIG_EMIF_ASYNC_BANK3" => "0x3FFFFFFD",
	"CONFIG_EMIF_ASYNC_BANK4" => "0x3FFFFFFD",
	"CONFIG_EMIF_SDRAM_TIMING" => "0x28923211"
};

##########################################################################################
# 64MB SDRAM-SIZE
##########################################################################################
$emif_config{ar9}{default_64mb_mips34} = {
	"CONFIG_EMIF_ASYNC_CONFIG" => "0x40000080",
	"CONFIG_EMIF_SDRAM_BANK" => "0x00008832",
	"CONFIG_EMIF_SDRAM_REFRESH" => "0x000004F0",
	"CONFIG_EMIF_ASYNC_BANK1" => "0xB00601",
	"CONFIG_EMIF_ASYNC_BANK2" => "0x3FFFFFFD",
	"CONFIG_EMIF_ASYNC_BANK3" => "0x3FFFFFFD",
	"CONFIG_EMIF_ASYNC_BANK4" => "0x3FFFFFFD",
	"CONFIG_EMIF_SDRAM_TIMING" => "0x28923211"
};

##########################################################################################
# 32MB SDRAM-SIZE
##########################################################################################
$emif_config{ar9}{default_32mb_mips34} = {
	"CONFIG_EMIF_ASYNC_CONFIG" => "0x40000080",
	"CONFIG_EMIF_SDRAM_BANK" => "0x00008832",
	"CONFIG_EMIF_SDRAM_REFRESH" => "0x000004F0",
	"CONFIG_EMIF_ASYNC_BANK1" => "0xB00601",
	"CONFIG_EMIF_ASYNC_BANK2" => "0x3FFFFFFD",
	"CONFIG_EMIF_ASYNC_BANK3" => "0x3FFFFFFD",
	"CONFIG_EMIF_ASYNC_BANK4" => "0x3FFFFFFD",
	"CONFIG_EMIF_SDRAM_TIMING" => "0x28923211"
};

##########################################################################################
# 256MB SDRAM-SIZE
##########################################################################################
$emif_config{vr9}{default_256mb_mips34} = {
	"CONFIG_EMIF_ASYNC_CONFIG" => "0x40000080",
	"CONFIG_EMIF_SDRAM_BANK" => "0x00008832",
	"CONFIG_EMIF_SDRAM_REFRESH" => "0x000004F0",
	"CONFIG_EMIF_ASYNC_BANK1" => "0xB00601",
	"CONFIG_EMIF_ASYNC_BANK2" => "0x3FFFFFFD",
	"CONFIG_EMIF_ASYNC_BANK3" => "0x3FFFFFFD",
	"CONFIG_EMIF_ASYNC_BANK4" => "0x3FFFFFFD",
	"CONFIG_EMIF_SDRAM_TIMING" => "0x28923211"
};

##########################################################################################
# 64MB DDR-DRAM-SIZE Ikanos 166Mhz System Takt
# Timing ASYNC_BANK1 - Flash 120MHz Takt
# die Zuordnung der Namen stimmt hier nicht mehr!!!
# CONFIG_EMIF_ASYNC_CONFIG = MEMORY_CTRL_REG0
# CONFIG_EMIF_SDRAM_BANK = MEMORY_CTRL_REG1
# CONFIG_EMIF_SDRAM_REFRESH = MEMORY_CTRL_REG2
# CONFIG_EMIF_SDRAM_TIMING = MEMORY_CTRL_REG3
##########################################################################################
$emif_config{ikanos}{iks_64mb} = {
	"CONFIG_EMIF_ASYNC_CONFIG" => "0xA3998511",
	"CONFIG_EMIF_SDRAM_BANK" => "0x2012332",
	"CONFIG_EMIF_SDRAM_REFRESH" => "0x00000062",
	"CONFIG_EMIF_ASYNC_BANK1" => "0xffC2ffC2",
	"CONFIG_EMIF_ASYNC_BANK2" => "0xffC2ffC2",
	"CONFIG_EMIF_ASYNC_BANK3" => "0xffffffff",
	"CONFIG_EMIF_ASYNC_BANK4" => "0xffffffff",
	"CONFIG_EMIF_SDRAM_TIMING" => "0x00000000"
};

##########################################################################################
# 32MB DDR-DRAM-SIZE Ikanos 166Mhz System Takt
# die Zuordnung der Namen stimmt hier nicht mehr!!!
# CONFIG_EMIF_ASYNC_CONFIG = MEMORY_CTRL_REG0
# CONFIG_EMIF_SDRAM_BANK = MEMORY_CTRL_REG1
# CONFIG_EMIF_SDRAM_REFRESH = MEMORY_CTRL_REG2
# CONFIG_EMIF_SDRAM_TIMING = MEMORY_CTRL_REG3
##########################################################################################
$emif_config{ikanos}{iks_32mb} = {
	"CONFIG_EMIF_ASYNC_CONFIG" => "0xA3998511",
	"CONFIG_EMIF_SDRAM_BANK" => "0x20123323",
	"CONFIG_EMIF_SDRAM_REFRESH" => "0x00000062",
	"CONFIG_EMIF_ASYNC_BANK1" => "0xffC2ffC2",
	"CONFIG_EMIF_ASYNC_BANK2" => "0xffC2ffC2",
	"CONFIG_EMIF_ASYNC_BANK3" => "0xffffffff",
	"CONFIG_EMIF_ASYNC_BANK4" => "0xffffffff",
	"CONFIG_EMIF_SDRAM_TIMING" => "0x00000000"
};

##########################################################################################
# 128MB DDR-DRAM-SIZE Ikanos 166Mhz System Takt
# die Zuordnung der Namen stimmt hier nicht mehr!!!
# CONFIG_EMIF_ASYNC_CONFIG = MEMORY_CTRL_REG0
# CONFIG_EMIF_SDRAM_BANK = MEMORY_CTRL_REG1
# CONFIG_EMIF_SDRAM_REFRESH = MEMORY_CTRL_REG2
# CONFIG_EMIF_SDRAM_TIMING = MEMORY_CTRL_REG3
##########################################################################################
$emif_config{ikanos}{iks_128mb} = {
	"CONFIG_EMIF_ASYNC_CONFIG" => "0xA3998511",
	"CONFIG_EMIF_SDRAM_BANK" => "0x20123323",
	"CONFIG_EMIF_SDRAM_REFRESH" => "0x00000062",
#	"CONFIG_EMIF_ASYNC_BANK1" => "0x4566ffC2",
#	"CONFIG_EMIF_ASYNC_BANK2" => "0x45664566",
	"CONFIG_EMIF_ASYNC_BANK1" => "0x55C2ffC2",
    "CONFIG_EMIF_ASYNC_BANK2" => "0x55C2ffC2",
	"CONFIG_EMIF_ASYNC_BANK3" => "0xffffffff",
	"CONFIG_EMIF_ASYNC_BANK4" => "0xffffffff",
	"CONFIG_EMIF_SDRAM_TIMING" => "0x00000000"
};

##########################################################################################
# 32MB SDRAM-SIZE UR8
# 32 bit Zugriff SDRAM, cl3, 4 Banks, 512 Worte Pagesize
# Timing ASYNC_BANK1 - Flash 120MHz Takt
# w_setup 8ns, w_strobe 96ns, w_hold 8ns; r_setup 8ns, r_strobe 96ns, r_hold 8ns 
##########################################################################################
$emif_config{ur8}{ur8_32mb} = {
       "CONFIG_EMIF_ASYNC_CONFIG" => "0x40000080",
       "CONFIG_EMIF_SDRAM_BANK" => "0x00002021",
       "CONFIG_EMIF_SDRAM_REFRESH" => "0x000003a8",
       "CONFIG_EMIF_ASYNC_BANK1" => "0xB00581",
       "CONFIG_EMIF_ASYNC_BANK2" => "0x10908700",
       "CONFIG_EMIF_ASYNC_BANK3" => "0x05a62d34",
       "CONFIG_EMIF_ASYNC_BANK4" => "0x05a62d36",
       "CONFIG_EMIF_SDRAM_TIMING" => "0x02227a29"
};

##########################################################################################
# 32MB SDRAM-SIZE UR8
# 32 bit Zugriff SDRAM, cl3, 4 Banks, 512 Worte Pagesize
# Timing ASYNC_BANK1 - Flash 120MHz Takt
# w_setup 8ns, w_strobe 96ns, w_hold 8ns; r_setup 8ns, r_strobe 96ns, r_hold 8ns 
##########################################################################################
$emif_config{ur8}{ur8_32mb_fast} = {
       "CONFIG_EMIF_ASYNC_CONFIG" => "0x40000080",
       "CONFIG_EMIF_SDRAM_BANK" => "0x00000021",
       "CONFIG_EMIF_SDRAM_REFRESH" => "0x000003a8",
       "CONFIG_EMIF_ASYNC_BANK1" => "0xB00581",
       "CONFIG_EMIF_ASYNC_BANK2" => "0x10908700",
       "CONFIG_EMIF_ASYNC_BANK3" => "0x05a62d34",
       "CONFIG_EMIF_ASYNC_BANK4" => "0x05a62d36",
	   "CONFIG_EMIF_SDRAM_TIMING" => "0x02214717"
};

##########################################################################################
# 32MB SDRAM-SIZE UR8
# 16 bit Zugriff SDRAM, cl3, 4 Banks, 512 Worte Pagesize
# Timing ASYNC_BANK1 - Flash 120MHz Takt
# w_setup 8ns, w_strobe 96ns, w_hold 8ns; r_setup 8ns, r_strobe 96ns, r_hold 8ns 
##########################################################################################
$emif_config{ur8}{ur8_32mb_fast16} = {
       "CONFIG_EMIF_ASYNC_CONFIG" => "0x40000080",
       "CONFIG_EMIF_SDRAM_BANK" => "0x00004021",
       "CONFIG_EMIF_SDRAM_REFRESH" => "0x000003a8",
       "CONFIG_EMIF_ASYNC_BANK1" => "0xB00581",
       "CONFIG_EMIF_ASYNC_BANK2" => "0x10908700",
       "CONFIG_EMIF_ASYNC_BANK3" => "0x05a62d34",
       "CONFIG_EMIF_ASYNC_BANK4" => "0x05a62d36",
	   "CONFIG_EMIF_SDRAM_TIMING" => "0x02214717"
};

##########################################################################################
# 64MB SDRAM-SIZE UR8
# 32 bit Zugriff SDRAM, cl3, 4 Banks, 512 Worte Pagesize
# Timing ASYNC_BANK1 - Flash 120MHz Takt
# w_setup 8ns, w_strobe 96ns, w_hold 8ns; r_setup 8ns, r_strobe 96ns, r_hold 8ns 
##########################################################################################
$emif_config{ur8}{ur8_64mb} = {
	"CONFIG_EMIF_ASYNC_CONFIG" => "0x40000080",
	"CONFIG_EMIF_SDRAM_BANK" => "0x00002021",
	"CONFIG_EMIF_SDRAM_REFRESH" => "0x000003a8",
	"CONFIG_EMIF_ASYNC_BANK1" => "0xB00581",
	"CONFIG_EMIF_ASYNC_BANK2" => "0x10908700",
	"CONFIG_EMIF_ASYNC_BANK3" => "0x05a62d34",
	"CONFIG_EMIF_ASYNC_BANK4" => "0x05a62d36",
	"CONFIG_EMIF_SDRAM_TIMING" => "0x02227a29"
};

##########################################################################################
# 64MB SDRAM-SIZE UR8 - 120MHz Systemtakt - hier ist ein -6 -er SDRAM notwendig
# 32 bit Zugriff SDRAM, cl2, 4 Banks, 512 Worte Pagesize
# Timing ASYNC_BANK1 - Flash 120MHz Takt
##########################################################################################
$emif_config{ur8}{ur8_64mb_fast} = {
	"CONFIG_EMIF_ASYNC_CONFIG" => "0x40000080",
	"CONFIG_EMIF_SDRAM_BANK" => "0x00000021",
	"CONFIG_EMIF_SDRAM_REFRESH" => "0x000003a8",
	"CONFIG_EMIF_ASYNC_BANK1" => "0xB00581",
	"CONFIG_EMIF_ASYNC_BANK2" => "0x10908700",
	"CONFIG_EMIF_ASYNC_BANK3" => "0x05a62d34",
	"CONFIG_EMIF_ASYNC_BANK4" => "0x05a62d36",
	"CONFIG_EMIF_SDRAM_TIMING" => "0x02214717"
};

##########################################################################################
# 64MB SDRAM-SIZE UR8 - 168MHz Systemtakt - hier ist ein -6 -er SDRAM notwendig
# 32 bit Zugriff SDRAM, cl3, 4 Banks, 512 Worte Pagesize
# Timing ASYNC_BANK1 - Flash 168MHz Takt
##########################################################################################
$emif_config{ur8}{ur8_64mb_fast168} = {
	"CONFIG_EMIF_ASYNC_CONFIG" => "0x40000080",
	"CONFIG_EMIF_SDRAM_BANK" => "0x00002021",
	"CONFIG_EMIF_SDRAM_REFRESH" => "0x0000051e",
	"CONFIG_EMIF_ASYNC_BANK1" => "0x10530401",
	"CONFIG_EMIF_ASYNC_BANK2" => "0x10908700",
	"CONFIG_EMIF_ASYNC_BANK3" => "0x05a62d34",
	"CONFIG_EMIF_ASYNC_BANK4" => "0x05a62d36",
	"CONFIG_EMIF_SDRAM_TIMING" => "0x2225919"
};

##########################################################################################
# 128MB SDRAM-SIZE UR8
# Timing ASYNC_BANK1 - Flash 120MHz Takt
##########################################################################################
$emif_config{ur8}{ur8_128mb} = {
	"CONFIG_EMIF_ASYNC_CONFIG" => "0x40000080",
	"CONFIG_EMIF_SDRAM_BANK" => "0x00002022",
	"CONFIG_EMIF_SDRAM_REFRESH" => "0x000003a8",
	"CONFIG_EMIF_ASYNC_BANK1" => "0xB00581",
	"CONFIG_EMIF_ASYNC_BANK2" => "0x10908700",
	"CONFIG_EMIF_ASYNC_BANK3" => "0x05a62d34",
	"CONFIG_EMIF_ASYNC_BANK4" => "0x05a62d36",
	"CONFIG_EMIF_SDRAM_TIMING" => "0x02227a29"
};

##########################################################################################
# die Zuordnung der Namen stimmt hier nicht mehr!!!
##########################################################################################
$emif_config{virian}{default_64mb} = {
	"CONFIG_EMIF_ASYNC_CONFIG" => "0xA3998511",
	"CONFIG_EMIF_SDRAM_BANK" => "0x2012332",
	"CONFIG_EMIF_SDRAM_REFRESH" => "0x00000062",
	"CONFIG_EMIF_ASYNC_BANK1" => "0xffC2ffC2",
	"CONFIG_EMIF_ASYNC_BANK2" => "0xffC2ffC2",
	"CONFIG_EMIF_ASYNC_BANK3" => "0xffffffff",
	"CONFIG_EMIF_ASYNC_BANK4" => "0xffffffff",
	"CONFIG_EMIF_SDRAM_TIMING" => "0x00000000"
};

##########################################################################################
# die Zuordnung der Namen stimmt hier nicht mehr!!!
##########################################################################################
$emif_config{wasp}{default_64mb} = {
	"CONFIG_EMIF_ASYNC_CONFIG" => "0xA3998511",
	"CONFIG_EMIF_SDRAM_BANK" => "0x2012332",
	"CONFIG_EMIF_SDRAM_REFRESH" => "0x00000062",
	"CONFIG_EMIF_ASYNC_BANK1" => "0xffC2ffC2",
	"CONFIG_EMIF_ASYNC_BANK2" => "0xffC2ffC2",
	"CONFIG_EMIF_ASYNC_BANK3" => "0xffffffff",
	"CONFIG_EMIF_ASYNC_BANK4" => "0xffffffff",
	"CONFIG_EMIF_SDRAM_TIMING" => "0x00000000"
};

$emif_config{all}{eth0} = {
	"CONFIG_URLADER_BOOT_PORT" => "eth0"
};
$emif_config{all}{eth1} = {
	"CONFIG_URLADER_BOOT_PORT" => "eth1"
};
$emif_config{all}{usb} = {
	"CONFIG_URLADER_BOOT_PORT" => "usb"
};
$emif_config{all}{empty_config} = {
	"CONFIG_URLADER_EMPTY_CONFIG" => "1"
};
$emif_config{all}{ip_tcom} = {
	"CONFIG_URLADER_IP_ADDR" => "192.168.2.1"
};
$emif_config{all}{change_hwr} = {
	"CONFIG_URLADER_CHANGE_HWR" => "1"
};
$emif_config{all}{cpu_quarz25} = {
	"CONFIG_CPU_QUARZ_25" => "1"
};
$emif_config{all}{xilinx_reset} = {
	"CONFIG_XILINX_RESET" => "1"
};
$emif_config{all}{double_fw} = {
	"CONFIG_DOUBLE_FW" => "1"
};
$emif_config{all}{cbc} = {
	"CONFIG_CRYPT_CBC" => "1"
};
$emif_config{all}{aes} = {
	"CONFIG_CRYPT_AES" => "1"
};
$emif_config{all}{size128} = {
	"CONFIG_URLADER_SIZE" => "128"
};
$emif_config{all}{size256} = {
	"CONFIG_URLADER_SIZE" => "256"
};
$emif_config{all}{double_wlan_config} = {
	"CONFIG_DOUBLE_WLAN_CONFIG" => "1"
};
$emif_config{all}{switch_8030} = {
	"CONFIG_SWITCH_8030" => "1"
};
$emif_config{all}{switch_8216} = {
	"CONFIG_SWITCH_8216" => "1"
};
$emif_config{all}{switch_8316} = {
	"CONFIG_SWITCH_8316" => "1"
};
$emif_config{all}{uart2} = {
	"CONFIG_UART2" => "1"
};
$emif_config{all}{pci66} = {
	"CONFIG_PCI66" => "1"
};
$emif_config{all}{wlan_config_8k} = {
	"CONFIG_8K_WLAN_CONFIG" => "1"
};
$emif_config{all}{wlan_config_56k} = {
	"CONFIG_56K_WLAN_CONFIG" => "1"
};
$emif_config{all}{nand_fs} = {
	"CONFIG_NAND_FS" => "1"
};

if(length($select{name}) == 0) {
    print "ERROR: es muss ein genrischer Name vorhanden sein !\n";
    exit -1;
}

my $build_dir = $ENV{$select{name} . "_BUILD"};

if(length($select{produkt}) == 0) {
    print "ERROR: es muss ein Produkt ueberben werden !\n";
    exit -1;
}
if(defined($build_dir) && (length($build_dir) == 0)) {
    print "ERROR: es muss ein Build-Verzeichnis gesetzt sein !\n";
    exit -1;
}

##########################################################################################
#
##########################################################################################
sub verbose {
    my ($section, $level, $text) = @_;
    if($level > 9) {
        print $text;
    }
}

##########################################################################################
#
##########################################################################################
sub local_read_memory_layout {
    my ($path, $memory_layout) = @_;
    my $handle;
    my @line;
    my $nr;
    my $start;
    my $end;
    my $mtd;
    my $size;

    open($handle, $path . "./Generate/shell/Produkt.memory_layout " . $memory_layout . " verbose" . " |") or die "ERROR: could not get memory layout data";
    while(<$handle>) {
        @line = (split(" ", $_));
        $nr = $line[0];
        $nr =~ s/\[([0-9]+)\]/$1/;

        $start = $line[1];
        $start =~ s/Start=(.*)/$1/;

        $end = $line[2];
        $end =~ s/End=(.*)/$1/;

        $mtd = $line[3];
        $mtd =~ s/MTDS=(.*)/$1/;

        $size = $line[4];
        $size =~ s/Size=(.*)/$1/;

        $produkte{config}{$memory_layout}{$nr} = {
            "start" => $start,
            "end" => $end,
            "size" => $size,
            "mtd" => $mtd
        };
    }
    $produkte{config}{$memory_layout}{mtd_count} = $nr + 1;
    close $handle;
}

print "read config value for " . $select{produkt} . " ...\n";
init_configs(\%select, \%produkte);
read_configs("./arch");
my $memory_layout = $produkte{produkte}{$select{produkt}}{params}{MEMORY_LAYOUT};
local_read_memory_layout("./", $memory_layout);

print "create " . $build_dir . "/Config.in for " . $select{produkt} . " ...\n";

print "flash_size " . $produkte{produkte}{$select{produkt}}{params}{FLASH_SIZE} . " ...\n";
my @Bereiche = split("-", $produkte{produkte}{$select{produkt}}{params}{FLASH_SIZE});
print "NOR Size = " . $Bereiche[0] . "\n";
if($#Bereiche > 0) {
    print "SFlash Size = " . $Bereiche[1] . "\n";
}
if($#Bereiche > 1) {
    print "NAND Size = " . $Bereiche[2] . "\n";
}

my $nor_flash_size = 0;
my $sflash_size = 0;
my $nand_size = 0;

my $i;
my $name;
for($i = 0 ; $i <= $#Bereiche ; $i++) {
     $name = "";
     if($Bereiche[$i] =~ /sflash_size=/) {
         $name = "SFLASH_";
         $Bereiche[$i] =~ s/sflash_size=(.*)/$1/;
     }
     if($Bereiche[$i] =~ /nand_size=/) {
         $name = "NANDFLASH_";
         $Bereiche[$i] =~ s/nand_size=(.*)/$1/;
     }
     if ($i > 0) {      # Extrabehandlung für FLASH_SIZE
         if($Bereiche[$i] =~ /KB/) {
            $Bereiche[$i] =~ s/(.*)KB/$1/;
            $Bereiche[$i] = $Bereiche[$i] * 1024;
         }
         if($Bereiche[$i] =~ /MB/) {
             $Bereiche[$i] =~ s/(.*)MB/$1/;
             $Bereiche[$i] = $Bereiche[$i] * 1024 * 1024;
         }
     }
     if($name =~ /SFLASH_/) {
        $sflash_size = $Bereiche[$i];
     }
     if($name =~ /NANDFLASH_/) {
        $nand_size = $Bereiche[$i];
     }
     print $name . "FLASH_SIZE " . $Bereiche[$i] . "\n";
}
$nor_flash_size = $Bereiche[0];

my $urlader_version;
my $version_handle;
open( $version_handle, "svnversion -c " . $build_dir . " |") or die "ERROR: unable to execute svnversion\n";
while(<$version_handle>) {
    $urlader_version = $_;
    $urlader_version =~ s/(.*)\n/$1/;
    $urlader_version =~ s/[0-9]*:([0-9]+)/$1/;
}
close $version_handle;

my $handle;
open( $handle, ">" . $build_dir . "/Config.in") or die "ERROR: unable to create Config.in\n";
print "create: " .$build_dir . "/Config.in\n";
print $handle "export BOARD_REF        := " . $select{produkt} . "\n";
close $handle;

open( $handle, ">" . $build_dir . "/configs/Config.$select{produkt}.in") or die "ERROR: unable to create Config.in\n";
print "create: " . $build_dir . "/configs/Config.$select{produkt}.in\n";

 print $handle "export ANNEX            := " . $produkte{produkte}{$select{produkt}}{params}{ANNEX} . "\n";
 print $handle "export USB_DEVICE_ID 	 := " . $produkte{produkte}{$select{produkt}}{params}{USB_DEVICE_ID} . "\n";
 print $handle "export USB_REVISION_ID  := " . $produkte{produkte}{$select{produkt}}{params}{USB_REVISION_ID} . "\n";
 $produkte{produkte}{$select{produkt}}{params}{HWREV} =~ s/([0-9]+)[a-z]*/$1/;
 print $handle "export HW_REVISION 	 := " . $produkte{produkte}{$select{produkt}}{params}{HWREV} . "\n";
 print $handle "export USB_DEVICE_NAME  := " . $produkte{produkte}{$select{produkt}}{params}{USB_DEVICE_NAME} . "\n";
# print $handle "export FLASH_SIZE  	 := " . $produkte{produkte}{$select{produkt}}{params}{FLASH_SIZE} . "\n";
 print $handle "export FLASH_SIZE       := " . $nor_flash_size . "\n";
 print $handle "export SFLASH_SIZE       := " . $sflash_size . "\n";
 print $handle "export NANDFLASH_SIZE    := " . $nand_size . "\n";
 my $ram_size = $produkte{produkte}{$select{produkt}}{params}{RAM_SIZE};
 print $handle "export SDRAM_SIZE  	 := " . $ram_size . "\n";
 my $target_cpu = $produkte{produkte}{$select{produkt}}{params}{TARGET_CPU};
 print $handle "export TARGET_CPU   	 := " . $target_cpu . "\n";
 print $handle "export MTD_COUNT    	 := " . $produkte{config}{$memory_layout}{mtd_count} . "\n";

 for(my $i = 0 ; $i < $produkte{config}{$memory_layout}{mtd_count} ; $i += 1) {
     print $handle "export MTD_START_" . $i . "      := " . $produkte{config}{$memory_layout}{$i}->{start} . "\n";
     print $handle "export MTD_END_" . $i . "        := " . $produkte{config}{$memory_layout}{$i}->{end} . "\n";
     print $handle "export MTD_SIZE_" . $i . "       := " . $produkte{config}{$memory_layout}{$i}->{size} . "\n";
 }

 print $handle "export MAX_URLADER_SIZE := " .  $produkte{config}{$memory_layout}{"2"}->{size} . "\n";

 for my $i (split("-", $produkte{produkte}{$select{produkt}}{params}{URLADER_INIT})) {
     print "id=" . $i . "\n";
     my $ref;
     if(defined($emif_config{$target_cpu}{$i})) {
        $ref = \%{$emif_config{$target_cpu}{$i}};
#        print "cpu spezifisch gefunden\n";
    } else {
        if(defined($emif_config{all}{$i})) {
#            print "allgemein gefunden\n";
            $ref = \%{$emif_config{all}{$i}};
        } else {
            print "ERROR: unbekannte URLADER_INIT tag \"" . $i . "\"\n";
            exit -1;
        }
    }
    foreach my $ii (keys %{$ref}) {
        print $handle "export " . $ii . "       := " . $ref->{$ii} . "\n";
        print "Add to Config: export " . $ii . "       := " . $ref->{$ii} . "\n";
    }
 }

 close $handle;

# Hier noch eine Datei mit der Urladerversion
 open( $handle, ">" . $build_dir . "/Urladerversion.in") or die "ERROR: unable to create Urladerversion.in\n";
     print $handle "export URLADER_VERSION  := " . $urlader_version . "\n";
 close $handle;

 exit 0;

