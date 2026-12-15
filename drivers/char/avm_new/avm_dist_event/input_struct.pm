#! /usr/bin/perl -w
package input_struct;

use strict;
use warnings;

use Exporter ();
our ($VERSION, @ISA, @EXPORT, @EXPORT_OK, %EXPORT_TAGS);
$VERSION     = 1.00;

@ISA = qw(Exporter);
@EXPORT = qw(%struct &input_struct_init);
@EXPORT_OK = qw();

our %struct;
our %union;


$struct{avm_dist_event_push_button} = {
    "priority" => 10000,
    "name" => "avm_dist_event_push_button",
	"struct" => [
        { "type" => "enum avm_dist_event_push_button_key", "name" => "key" },
        { "type" => "uint32_t", "name" => "pressed" },
    ]
};

$struct{avm_dist_event_powermanagment_remote_ressourceinfo} = {
    "priority" => 10000,
    "name" => "avm_dist_event_powermanagment_remote_ressourceinfo",
	"struct" => [
        { "type" => "enum _powermanagment_device", "name" => "device" },
        { "type" => "unsigned int",  "name" => "power_rate" },
    ]
};

$struct{avm_dist_event_powermanagment_remote} = {
    "priority" => 10000,
    "name" => "avm_dist_event_powermanagment_remote",
	"struct" => [
        { "type" => "enum avm_dist_event_powermanagment_remote_action", "name" => "remote_action", "selectkey" => "set" },
        { "type" => "union avm_dist_event_powermanagment_remote_union", "name" => "param", "selectkey" => "use" },
    ]
};

$struct{avm_dist_cpmac_port} = {
    "priority" => 10000,
	"name" => "avm_dist_cpmac_port",
	"struct" => [
		{ "type" => "uint8_t", "name" => "cable" },
        { "type" => "uint8_t", "name" => "link" },
        { "type" => "uint8_t", "name" => "speed100" },
        { "type" => "uint8_t", "name" => "fullduplex" },
        { "type" => "enum avm_dist_event_ethernet_speed", "name" => "speed" },
        { "type" => "enum avm_dist_event_ethernet_speed", "name" => "maxspeed" },
	]
};

$struct{avm_dist_event_wlan} = {
    "priority" => 10000,
	"name" => "avm_dist_event_wlan",
	"struct" => [
		{ "type" => "unsigned int", "name" => "u1" },
		{ "type" => "enum wlan_event", "name" => "event" },
		{ "type" => "enum wlan_info", "name" => "info" },
		{ "type" => "unsigned int", "name" => "status" },
		{ "type" => "unsigned int", "name" => "u2" },
		{ "type" => "char", "anzahl" => "IFNAMSIZ", "name" => "if_name" },
		{ "type" => "unsigned int", "name" => "ev_initiator" },
		{ "type" => "unsigned int", "name" => "ev_reason" },
    ]
};


$struct{avm_dist_event_cpmac} = {
    "priority" => 10000,
    "name" => "avm_dist_event_cpmac",
    "struct" => [
        { "type" => "unsigned int", "name" => "ports" },
        { "type" => "struct avm_dist_cpmac_port", "name" => "port", "anzahl" => "AVM_EVENT_ETH_MAXPORTS" },
    ]
};

$struct{avm_dist_event_led_status} = {
    "priority" => 10000,
    "name" => "avm_dist_event_led_status",
    "struct" => [
        { "type" => "enum avm_dist_event_led_id", "name" => "id" },
        { "type" => "unsigned int", "name" => "state" },
        { "type" => "unsigned int", "name" => "param_len" },
        { "type" => "unsigned char", "name" => "params", "anzahl" => "AVM_LED_STATUS_MAX_PARAMLEN" },
    ]
};

$struct{avm_dist_event_led_info} = {
    "priority" => 10000,
    "name" => "avm_dist_event_led_info",
    "struct" => [
        { "type" => "unsigned int", "name" => "mode"  },
        { "type" => "unsigned int", "name" => "param1" },
        { "type" => "unsigned int", "name" => "param2" },
        { "type" => "unsigned int", "name" => "gpio_driver_type" },
        { "type" => "unsigned int", "name" => "gpio" },
        { "type" => "unsigned int", "name" => "pos"},
        { "type" => "char", "name" => "name", "anzahl" => "MAX_EVENT_SOURCE_NAME_LEN" },
    ]
};

$struct{avm_dist_event_telefonprofile} = {
    "priority" => 10000,
    "name" => "avm_dist_event_telefonprofile",
    "struct" => [
        { "type" => "unsigned int", "name" => "on" },
    ]
};

$struct{avm_dist_event_temperature} = {
    "priority" => 10000,
    "name" => "avm_dist_event_temperature",
    "struct" => [
        { "type" => "int", "name" => "temperature" },
    ]
};

$struct{avm_dist_event_powermanagment_status} = {
    "priority" => 10000,
    "name" => "avm_dist_event_powermanagment_status",
    "struct" => [
        { "type" => "enum _powermanagment_status_type", "name" => "type", "selectkey" => "set" },
        { "type" => "union __powermanagment_status_union", "name" => "param", "selectkey" => "use" },
    ]
};

$struct{avm_dist_event_cpu_idle} = {
    "priority" => 10000,
    "name" => "avm_dist_event_cpu_idle",
    "struct" => [
        { "type" => "unsigned char", "name" => "cpu_idle" },
        { "type" => "unsigned char", "name" => "dsl_dsp_idle" },
        { "type" => "unsigned char", "name" => "voice_dsp_idle" },
        { "type" => "unsigned char", "name" => "mem_strictlyused" },
        { "type" => "unsigned char", "name" => "mem_cacheused" },
        { "type" => "unsigned char", "name" => "mem_physfree" },
    ]
};

$struct{avm_dist_event_pm_info_stat} = {
    "priority" => 10000,
    "name" => "avm_dist_event_pm_info_stat",
    "struct" => [
        { "type" => "unsigned char", "name" => "reserved1" },
        { "type" => "unsigned char", "name" => "rate_sumact" },
        { "type" => "unsigned char", "name" => "rate_sumcum" },
        { "type" => "unsigned char", "name" => "rate_systemact" },
        { "type" => "unsigned char", "name" => "rate_systemcum" },
        { "type" => "unsigned char", "name" => "system_status" },
        { "type" => "unsigned char", "name" => "rate_dspact" },
        { "type" => "unsigned char", "name" => "rate_dspcum" },
        { "type" => "unsigned char", "name" => "rate_wlanact" },
        { "type" => "unsigned char", "name" => "rate_wlancum" },
        { "type" => "unsigned char", "name" => "wlan_devices" },
        { "type" => "unsigned char", "name" => "wlan_status" },
        { "type" => "unsigned char", "name" => "rate_ethact" },
        { "type" => "unsigned char", "name" => "rate_ethcum" },
        { "type" => "unsigned short", "name" => "eth_status" },
        { "type" => "unsigned char", "name" => "rate_abact" },
        { "type" => "unsigned char", "name" => "rate_abcum" },
        { "type" => "unsigned short", "name" => "isdn_status" },
        { "type" => "unsigned char", "name" => "rate_dectact" },
        { "type" => "unsigned char", "name" => "rate_dectcum" },
        { "type" => "unsigned char", "name" => "rate_battchargeact" },
        { "type" => "unsigned char", "name" => "rate_battchargecum" },
        { "type" => "unsigned char", "name" => "dect_status" },
        { "type" => "unsigned char", "name" => "rate_usbhostact" },
        { "type" => "unsigned char", "name" => "rate_usbhostcum" },
        { "type" => "unsigned char", "name" => "usb_status" },
        { "type" => "signed char", "name" => "act_temperature" },
        { "type" => "signed char", "name" => "min_temperature" },
        { "type" => "signed char", "name" => "max_temperature" },
        { "type" => "signed char", "name" => "avg_temperature" },
        { "type" => "unsigned char", "name" => "rate_lteact" },
        { "type" => "unsigned char", "name" => "rate_ltecum" },
    ]
};

$struct{avm_dist_event_unserialised} = {
    "priority" => 10000,
    "name" => "avm_dist_event_unserialised",
    "struct" => [
        { "type" => "uint64_t", "name" => "evnt_id" },
        { "type" => "uint32_t", "name" => "data_len" },
        { "type" => "unsigned char", "name" => "data" },
    ]
};

$struct{avm_dist_event_data} = {
    "priority" => 10000,
    "name" => "avm_dist_event_data",
    "struct" => [
        { "type" => "enum avm_dist_event_data_type", "name" => "type", "selectkey" => "set" },
        { "type" => "union avm_dist_event_data_union", "name" => "data", "selectkey" => "use" },
    ]
};

$struct{avm_dist_event_source_register} = {
    "priority" => 10000,
    "name" => "avm_dist_event_source_register",
    "struct" => [
        { "type" => "uint64_t", "name" => "id_mask" },
        { "type" => "char", "name" => "name", "anzahl" => "MAX_EVENT_SOURCE_NAME_LEN" },
    ]
};

$struct{avm_dist_event_source_unregister} = {
    "priority" => 10000,
    "name" => "avm_dist_event_source_unregister",
    "struct" => [
        { "type" => "uint64_t", "name" => "id_mask" },
        { "type" => "char", "name" => "name", "anzahl" => "MAX_EVENT_SOURCE_NAME_LEN" },
    ]
};

$struct{avm_dist_event_source_trigger} = {
    "priority" => 10000,
    "name" => "avm_dist_event_source_trigger",
    "struct" => [
        { "type" => "enum avm_dist_event_id", "name" => "id" },
    ]
};

$struct{avm_dist_event_sink_register} = {
    "priority" => 10000,
    "name" => "avm_dist_event_sink_register",
    "struct" => [
        { "type" => "uint64_t", "name" => "id_mask" },
    ]
};
$struct{avm_dist_event_sink_unregister} = {
    "priority" => 10000,
    "name" => "avm_dist_event_sink_unregister",
    "struct" => [
        { "type" => "uint64_t", "name" => "id_mask" },
    ]
};

$struct{avm_dist_event_sink_trigger} = {
    "priority" => 10000,
    "name" => "avm_dist_event_sink_trigger",
    "struct" => [
        { "type" => "enum avm_dist_event_id", "name" => "id" },
        { "type" => "struct avm_dist_event_data", "name" => "data" },
    ]
};

$struct{avm_dist_event_ping} = {
    "priority" => 10000,
    "name" => "avm_dist_event_ping",
    "struct" => [
        { "type" => "uint32_t", "name" => "seq" },
    ]
};

$struct{avm_dist_event_message} = {
    "priority" => 10000,
    "name" => "avm_dist_event_message",
    "struct" => [
        { "type" => "uint32_t", "name" => "magic" },
        { "type" => "uint32_t", "name" => "nonce" },
        { "type" => "uint32_t", "name" => "flags" },
        { "type" => "int32_t", "name" => "result" },
        { "type" => "enum avm_dist_event_msg_type", "name" => "type", "selectkey" => "set" },
        { "type" => "union avm_dist_event_message_union", "name" => "message", "selectkey" => "use" },
    ]
};

##########################################################################################
##########################################################################################
sub input_struct_init {
    my $count = 0; 
    foreach my $i ( keys %struct ) {
        $count++;
    }
    print STDERR "[avm_dist_event_input_struct_init] " . $count . " structs defined\n";
}

1;
