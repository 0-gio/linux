#! /usr/bin/perl -w
package input_union;

use strict;
use warnings;

use Exporter ();
our ($VERSION, @ISA, @EXPORT, @EXPORT_OK, %EXPORT_TAGS);
$VERSION     = 1.00;

@ISA = qw(Exporter);
@EXPORT = qw(&input_union_init %union);
@EXPORT_OK = qw();

our %union;


$union{__powermanagment_status_union} = {
    "priority" => 10000,
	"name" => "__powermanagment_status_union",
	"selecttype" => "enum ",
	"union" => [
        { "type" => "unsigned int", "name" => "dsl_status", "select" => [ "_powermanagment_status_type_dsl" ]  },
    ]
};

$union{avm_dist_event_powermanagment_remote_union} = {
    "priority" => 10000,
	"name" => "avm_dist_event_powermanagment_remote_union",
	"selecttype" => "enum avm_dist_event_powermanagment_remote_action",
	"union" => [
        { "type" => "struct avm_dist_event_powermanagment_remote_ressourceinfo", "name" => "ressourceinfo", "select" => [ "avm_dist_event_powermanagment_ressourceinfo"]  },
        { "type" => "char", "name" => "powermode", "anzahl" => 32, "select" => [" avm_dist_event_powermanagment_activatepowermode" ]},
    ]
};

$union{avm_dist_event_data_union} = {
    "priority" => 10000,
	"name" => "avm_dist_event_data_union",
	"selecttype" => "enum avm_dist_event_data_type",
	"union" => [
        	{ "type" => "struct avm_dist_event_push_button", "name" => "push_button", "select" => [ "avm_dist_event_push_button_type"]  },
            { "type" => "struct avm_dist_event_cpmac", "name" => "cpmac", "select" => [ "avm_dist_event_cpmac_type"]  },
            { "type" => "struct avm_dist_event_led_status", "name" => "led_status", "select" => [ "avm_dist_event_led_status_type"]  },
            { "type" => "struct avm_dist_event_led_info", "name" => "led_info", "select" => [ "avm_dist_event_led_info_type"]  },
            { "type" => "struct avm_dist_event_telefonprofile", "name" => "telefonprofile", "select" => [ "avm_dist_event_telefonprofile_type"]  },
            { "type" => "struct avm_dist_event_temperature", "name" => "temperature", "select" => [ "avm_dist_event_temperature_type"]  },
            { "type" => "struct avm_dist_event_powermanagment_status", "name" => "powermanagment_status", "select" => [ "avm_dist_event_powermanagment_status_type"]  },
            { "type" => "struct avm_dist_event_cpu_idle", "name" => "cpu_idle", "select" => [ "avm_dist_event_cpu_idle_type"]  },
            { "type" => "struct avm_dist_event_pm_info_stat", "name" => "pm_info_stat", "select" => [ "avm_dist_event_pm_info_stat_type"]  },
            { "type" => "struct avm_dist_event_powermanagment_remote", "name" => "powermanagment_remote", "select" => [ "avm_dist_event_powermanagment_remote_type"]  },
            { "type" => "struct avm_dist_event_unserialised", "name" => "unserialised", "select" => [ "avm_dist_event_unserialised_type"]  },
            { "type" => "struct avm_dist_event_wlan", "name" => "wlan", "select" => [ "avm_dist_event_id_wlan_client_status"]  },
	]
};

$union{avm_dist_event_message_union} = {
    "priority" => 10000,
    "name" => "avm_dist_event_message_union",
    "selecttype" => "avm_dist_event_msg_type",
    "union" => [
            { "type" => "struct avm_dist_event_source_register", "name" => "source_register", "select" => [ "avm_dist_event_source_register_type"]  },
            { "type" => "struct avm_dist_event_source_unregister", "name" => "source_unregister", "select" => [ "avm_dist_event_source_unregister_type"]  },
            { "type" => "struct avm_dist_event_source_trigger", "name" => "source_trigger", "select" => [ "avm_dist_event_source_trigger_type"]  },
            { "type" => "struct avm_dist_event_sink_register", "name" => "sink_register", "select" => [ "avm_dist_event_sink_register_type"]  },
            { "type" => "struct avm_dist_event_sink_unregister", "name" => "sink_unregister", "select" => [ "avm_dist_event_sink_unregister_type"]  },
            { "type" => "struct avm_dist_event_sink_trigger", "name" => "sink_trigger", "select" => [ "avm_dist_event_sink_trigger_type"]  },
            { "type" => "struct avm_dist_event_ping", "name" => "ping", "select" => [ "avm_dist_event_ping_type"]  },
    ]
};

##########################################################################################
#
##########################################################################################
sub input_union_init {
    my $count = 0; 
    foreach my $i ( keys %union ) {
        $count++;
    }
    print STDERR "[avm_dist_event_input_union_init] " . $count . " unions defined\n";
}

1;
