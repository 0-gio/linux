#!/usr/bin/perl -w
##########################################################################################
# vim: fileencoding=utf8:encoding=utf8
##########################################################################################

#### FIXME Only for test FIXME ####
#  export FRITZ_BOX_BUILD_DIR=/home/blabitzke/fbox/GU_RELEASE
#  export KERNEL_LAYOUT=iks
#### FIXME Only for test FIXME ####
use utf8;
use strict;
use diagnostics;    # For verbose warning messages
use Carp qw(cluck); # For debugging purposes
use POSIX qw(:termios_h);
use Term::ANSIColor qw(:constants);
$Term::ANSIColor::AUTORESET = 1;
use sigtrap qw(die normal-signals);

my $KERNEL_CLASS = $ARGV[0];
my $DRIVER_NAME = $ARGV[1];

#print "KERNEL_CLASS = '$KERNEL_CLASS'\n"; # FIXME
#print "DRIVER_NAME  = '$DRIVER_NAME'\n";  # FIXME

if($KERNEL_CLASS eq "") {
    $KERNEL_CLASS = 26;
}

unless(-e "./Makefile.$KERNEL_CLASS") {
    exit 0; # No architecture specific Makefile available
}
unlink("./Makefile");
system("ln -sf ./Makefile.$KERNEL_CLASS ./Makefile");
system("chmod +x prepare_config.pl");
system("ln -fs `pwd`/linux_avm_cpmac.h ../../../include/linux/avm_cpmac.h");
system("ln -fs `pwd`/linux_adm_reg.h ../../../include/linux/adm_reg.h");
system("ln -fs `pwd`/linux_ar_reg.h ../../../include/linux/ar_reg.h");

