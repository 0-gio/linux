#! /usr/bin/perl -w
package input_params;

use strict;
use warnings;

use Exporter ();
our ($VERSION, @ISA, @EXPORT, @EXPORT_OK, %EXPORT_TAGS);
$VERSION     = 1.00;

@ISA = qw(Exporter);
@EXPORT = qw( %types %defines @defs @includes @static_defs $version $prefix &input_params_init);
@EXPORT_OK = qw();

our %types;
our %defines;
our @defs;
our @includes;
our @static_defs;


##########################################################################################
# Prefix
##########################################################################################
our $prefix = "avm_dist_event_";

##########################################################################################
# Protokoll Version 2.0
##########################################################################################
our $version = 0x00010000;

##########################################################################################
# includes
##########################################################################################
@includes = (
#        { "file" => "endian.h", "local" => "no" },
#        { "file" => "stdint.h", "local" => "no" },
#        { "file" => "sys/time.h", "local" => "no" },
        { "file" => "linux/if.h", "local" => "no" },
        { "file" => "linux/avm_event.h", "local" => "no" },
        { "file" => "linux/avm_power.h", "local" => "no" }
);


##########################################################################################
# defines
##########################################################################################
@defs = ( 
    { "name" => "__unused__", "value" => "__attribute__ ((unused))" },
    { "name" => "MAX_EVENT_CLIENT_NAME_LEN", "value" => "32" },
    { "name" => "MAX_EVENT_SOURCE_NAME_LEN", "value" => "32" },
    { "name" => "MAX_EVENT_NODE_NAME_LEN", "value" => "32" },
    { "name" => "MAX_AVM_EVENT_SOURCES", "value" => "32" },
    { "name" => "MAX_AVM_EVENT_NODES", "value" => "32" },
    { "name" => "AVM_LED_STATUS_MAX_PARAMLEN", "value" => "245" },
    { "name" => "AVM_DIST_EVENT_VERSION", "value" => sprintf("0x%x", $version) },
    { "name" => "AVM_DIST_EVENT_VERSION__GET_MAJOR(v)", "value" => "((v >> 16) & 0xffff)" },
    { "name" => "AVM_DIST_EVENT_VERSION__GET_MINOR(v)", "value" => "(v & 0xffff)" },
    { "name" => "IFNAMSIZ", "value" => 16 }

);

##########################################################################################
# static defs
##########################################################################################
@static_defs = ( 
);


##########################################################################################
# Basis typen
##########################################################################################
$types{"void"} = {
    "name" => "void",
    "type" => "native",
    "size" => undef,
    "ref"  => undef
};

$types{"unsigned char"} = {
    "name" => "unsigned char",
    "type" => "native",
    "size" => "sizeof(unsigned char)",
    "ref"  => undef
};

$types{"uint8_t"} = {
    "name" => "uint8_t",
    "type" => "native",
    "size" => "sizeof(uint8_t)",
    "ref"  => undef
};

$types{"signed char"} = {
    "name" => "signed char",
    "type" => "native",
    "size" => "sizeof(signed char)",
    "ref"  => undef
};

$types{"char"} = {
    "name" => "char",
    "type" => "native",
    "size" => "sizeof(char)",
    "ref"  => undef
};

$types{"unsigned short"} = {
    "name" => "unsigned short",
    "type" => "native",
    "size" => "sizeof(unsigned short)",
    "ref"  => undef
};

$types{"short"} = {
    "name" => "short",
    "type" => "native",
    "size" => "sizeof(short)",
    "ref"  => undef
};

$types{"unsigned int"} = {
    "name" => "unsigned int",
    "type" => "native",
    "size" => "sizeof(unsigned int)",
    "ref"  => undef
};

$types{"uint32_t"} = {
    "name" => "uint32_t",
    "type" => "native",
    "size" => "sizeof(uint32_t)",
    "ref"  => undef
};

$types{"int"} = {
    "name" => "int",
    "type" => "native",
    "size" => "sizeof(int)",
    "ref"  => undef
};

$types{"int32_t"} = {
    "name" => "int32_t",
    "type" => "native",
    "size" => "sizeof(int32_t)",
    "ref"  => undef
};

$types{"unsigned long"} = {
    "name" => "unsigned long",
    "type" => "native",
    "size" => "sizeof(unsigned long)",
    "ref"  => undef
};

$types{"signed long"} = {
    "name" => "signed long",
    "type" => "native",
    "size" => "sizeof(signed long)",
    "ref"  => undef
};

$types{"long"} = {
    "name" => "long",
    "type" => "native",
    "size" => "sizeof(long)",
    "ref"  => undef
};

$types{"double"} = {
    "name" => "double",
    "type" => "native",
    "size" => "sizeof(double)",
    "ref"  => undef
};

$types{"uint64_t"} = {
    "name" => "uint64_t",
    "type" => "native",
    "size" => "sizeof(uint64_t)",
    "ref"  => undef
};

$types{"unsigned long long"} = {
    "name" => "unsigned long long",
    "type" => "native",
    "size" => "sizeof(unsigned long long)",
    "ref"  => undef
};

$types{"long long"} = {
    "name" => "long long",
    "type" => "native",
    "size" => "sizeof(long long)",
    "ref"  => undef
};

##########################################################################################
##########################################################################################
sub input_params_init {
    my $count = 0; 
    foreach my $i ( keys %types) {
        $count++;
    }
    print STDERR "[avm_dist_event_input_params_init] " . $count . " basic types defined\n";
    print STDERR "[avm_dist_event_input_params_init] " . ( $#defs + 1) . " defined defined\n";
    print STDERR "[avm_dist_event_input_params_init] " . ( $#includes + 1) . " includes defined\n";
}



1;
