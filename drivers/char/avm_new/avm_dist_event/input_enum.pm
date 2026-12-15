#! /usr/bin/perl -w
package input_enum;

use strict;
use warnings;

use Exporter ();
our ($VERSION, @ISA, @EXPORT, @EXPORT_OK, %EXPORT_TAGS);
$VERSION     = 1.00;

@ISA = qw(Exporter);
@EXPORT = qw(%enum &input_enum_init);
@EXPORT_OK = qw();

our %enum;

$enum{avm_dist_event_id} = {
    "name" => "avm_dist_event_id",
    "enum" => [
        { "name" => "avm_dist_event_id_wlan_client_status", "value" => "0" },
        { "name" => "avm_dist_event_id_autoprov", "value" => "7" },  
        { "name" => "avm_dist_event_id_usb_status", "value" => "8" },
        { "name" => "avm_dist_event_id_dsl_get_arch_kernel", "value" => "11" }, 
        { "name" => "avm_dist_event_id_dsl_set_arch", "value" => "12" }, 
        { "name" => "avm_dist_event_id_dsl_get_arch", "value" => "13" }, 
        { "name" => "avm_dist_event_id_dsl_set", "value" => "14" }, 
        { "name" => "avm_dist_event_id_dsl_get", "value" => "15" }, 
        { "name" => "avm_dist_event_id_dsl_status", "value" => "16" }, 
        { "name" => "avm_dist_event_id_dsl_connect_status", "value" => "17" }, 
        { "name" => "avm_dist_event_id_push_button", "value" => "19" },
        { "name" => "avm_dist_event_id_telefon_wlan_command", "value" => "20" },
        { "name" => "avm_dist_event_id_capiotcp_startstop", "value" => "21" },
        { "name" => "avm_dist_event_id_telefon_up", "value" => "22" },
        { "name" => "avm_dist_event_id_reboot_req", "value" => "23" },
        { "name" => "avm_dist_event_id_appl_status", "value" => "24" },
        { "name" => "avm_dist_event_id_led_status", "value" => "25" },
        { "name" => "avm_dist_event_id_led_info", "value" => "26" },
        { "name" => "avm_dist_event_id_telefonprofile", "value" => "27" },
        { "name" => "avm_dist_event_id_temperature", "value" => "28" },
        { "name" => "avm_dist_event_id_cpu_idle", "value" => "29" },
        { "name" => "avm_dist_event_id_powermanagment_status", "value" => "30" },
        { "name" => "avm_dist_event_id_ethernet_connect_status", "value" => "33" },
        { "name" => "avm_dist_event_id_powermanagment_remote", "value" => "34" },
        { "name" => "avm_dist_event_id_pm_ressourceinfo_status", "value" => "40" },
        { "name" => "avm_dist_event_id_user_source_notify", "value" => "63" },
    ]
};

$enum{_avm_dist_event_cmd} = {
    "name" => "_avm_dist_event_cmd",
    "enum" => [
        { "name" => "avm_dist_event_cmd_register", "value" => "0" },
        { "name" => "avm_dist_event_cmd_release", "value" => "1" },
        { "name" => "avm_dist_event_cmd_source_register", "value" => "2" },
        { "name" => "avm_dist_event_cmd_source_release", "value" => "3" },
        { "name" => "avm_dist_event_cmd_source_trigger", "value" => "4" },
        { "name" => "avm_dist_event_cmd_trigger", "value" => "5" },
        { "name" => "avm_dist_event_cmd_undef", "value" => "6" },
    ]
};

$enum{avm_dist_event_push_button_key} = {
    "name" => "avm_dist_event_push_button_key",
    "enum" => [
        { "name" => "avm_dist_event_push_button_wlan_on_off", "value" => "2" },
        { "name" => "avm_dist_event_push_button_wlan_wps", "value" => "4" },
        { "name" => "avm_dist_event_push_button_wlan_standby", "value" => "32" },
        { "name" => "avm_dist_event_push_button_dect_paging", "value" => "11" },
        { "name" => "avm_dist_event_push_button_dect_pairing", "value" => "13" },
        { "name" => "avm_dist_event_push_button_dect_on_off", "value" => "42" },
        { "name" => "avm_dist_event_push_button_dect_standby", "value" => "43" },
        { "name" => "avm_dist_event_push_button_power_set_factory", "value" => "7" },
        { "name" => "avm_dist_event_push_button_power_on_off", "value" => "51" },
        { "name" => "avm_dist_event_push_button_power_standby", "value" => "52" },
        { "name" => "avm_dist_event_push_button_power_socket_on_off", "value" => "53" },
        { "name" => "avm_dist_event_push_button_tools_profiling", "value" => "61" },
        { "name" => "avm_dist_event_push_button_plc_on_off", "value" => "71" },
        { "name" => "avm_dist_event_push_button_plc_pairing", "value" => "72" },
        { "name" => "avm_dist_event_push_button_led_standby", "value" => "81" },
    ],
};

$enum{avm_dist_event_ethernet_speed} = {
    "name" => "avm_dist_event_ethernet_speed",
    "enum" => [
        { "name" => "avm_dist_event_ethernet_speed_no_link", "value" => "0" },
        { "name" => "avm_dist_event_ethernet_speed_10M", "value" => "1" },
        { "name" => "avm_dist_event_ethernet_speed_100M", "value" => "2" },
        { "name" => "avm_dist_event_ethernet_speed_1G", "value" => "3" },
        { "name" => "avm_dist_event_ethernet_speed_error", "value" => "4" },
        { "name" => "avm_dist_event_ethernet_speed_items", "value" => "5" },
     ],
};

$enum{avm_dist_event_led_id} = {
    "name" => "avm_dist_event_led_id",
    "enum" => [
        { "name" => "avm_dist_logical_led_inval", "value" => "0" },
        { "name" => "avm_dist_logical_led_ppp", "value" => "2" },
        { "name" => "avm_dist_logical_led_error", "value" => "17" },
        { "name" => "avm_dist_logical_led_pots", "value" => "13" },
        { "name" => "avm_dist_logical_led_info", "value" => "7" },
        { "name" => "avm_dist_logical_led_traffic", "value" => "18" },
        { "name" => "avm_dist_logical_led_freecall", "value" => "16" },
        { "name" => "avm_dist_logical_led_avmusbwlan", "value" => "19" },
        { "name" => "avm_dist_logical_led_sip", "value" => "14" },
        { "name" => "avm_dist_logical_led_mwi", "value" => "20" },
        { "name" => "avm_dist_logical_led_fest_mwi", "value" => "21" },
        { "name" => "avm_dist_logical_led_isdn_d", "value" => "12" },
        { "name" => "avm_dist_logical_led_isdn_b1", "value" => "10" },
        { "name" => "avm_dist_logical_led_isdn_b2", "value" => "11" },
        { "name" => "avm_dist_logical_led_lan", "value" => "3" },
        { "name" => "avm_dist_logical_led_lan1", "value" => "15" },
        { "name" => "avm_dist_logical_led_adsl", "value" => "1" },
        { "name" => "avm_dist_logical_led_power", "value" => "8" },
        { "name" => "avm_dist_logical_led_usb", "value" => "5" },
        { "name" => "avm_dist_logical_led_wifi", "value" => "4" },
        { "name" => "avm_dist_logical_led_last", "value" => "99" },
    ]
};

$enum{_powermanagment_status_type} = {
    "name" => "_powermanagment_status_type",
    "enum" => [
        { "name" => "_powermanagment_status_type_dsl", "value" => "0" },
    ]
};

$enum{avm_dist_event_powermanagment_remote_action} = {
    "name" => "avm_dist_event_powermanagment_remote_action",
    "enum" => [
        { "name" => "avm_dist_event_powermanagment_ressourceinfo",     "value" => "0" },
        { "name" => "avm_dist_event_powermanagment_activatepowermode", "value" => "1" },
    ]
};

$enum{avm_dist_event_data_type} = {
    "name" => "avm_dist_event_data_type",
    "enum" => [
        { "name" => "avm_dist_event_push_button_type", "value" => "0" },
        { "name" => "avm_dist_event_cpmac_type", "value" => "1" },
        { "name" => "avm_dist_event_led_status_type", "value" => "2" },
        { "name" => "avm_dist_event_led_info_type", "value" => "3" },
        { "name" => "avm_dist_event_telefonprofile_type", "value" => "4" },
        { "name" => "avm_dist_event_temperature_type", "value" => "5" },
        { "name" => "avm_dist_event_powermanagment_status_type", "value" => "6" },
        { "name" => "avm_dist_event_cpu_idle_type", "value" => "7" },
        { "name" => "avm_dist_event_pm_info_stat_type", "value" => "8" },
        { "name" => "avm_dist_event_powermanagment_remote_type", "value" => "9" },
        { "name" => "avm_dist_event_wlan_type", "value" => "10" },
        { "name" => "avm_dist_event_unserialised_type", "value" => "255" },
    ]
};

$enum{avm_dist_event_msg_type} = {
    "name" => "avm_dist_event_msg_type",
    "enum" => [
        { "name" => "avm_dist_event_source_register_type", "value" => "0" },
        { "name" => "avm_dist_event_source_unregister_type", "value" => "1" },
        { "name" => "avm_dist_event_source_trigger_type", "value" => "2" },
        { "name" => "avm_dist_event_sink_register_type", "value" => "3" },
        { "name" => "avm_dist_event_sink_unregister_type", "value" => "4" },
        { "name" => "avm_dist_event_sink_trigger_type", "value" => "5" },
        { "name" => "avm_dist_event_ping_type", "value" => "6" },
    ]
};

$enum{wlan_event} = {
    "name" => "wlan_event",
    "enum" => [
		{ "name" => "INPUT_AUTH_1_OS_A", "value" => "0" },
		{ "name" => "INPUT_AUTH_1_SK_A", "value" => "1" },
		{ "name" => "INPUT_AUTH_1_D", "value" => "2" },
		{ "name" => "INPUT_AUTH_3_A", "value" => "3" },
		{ "name" => "INPUT_AUTH_3_D", "value" => "4" },
		{ "name" => "INPUT_DE_AUTH_STATION", "value" => "5", "comment" => " A station sent DeAuthentication message " },
		{ "name" => "INPUT_ASSOC_REQ_CHECK", "value" => "6" },
		{ "name" => "INPUT_ASSOC_REQ_A", "value" => "7" },
		{ "name" => "INPUT_ASSOC_REQ_D", "value" => "8" },
		{ "name" => "INPUT_ASSOC_REQ_SEC_D", "value" => "9" },
		{ "name" => "INPUT_RE_ASSOC_REQ_CHECK", "value" => "10" },
		{ "name" => "INPUT_RE_ASSOC_REQ_A", "value" => "11" },
		{ "name" => "INPUT_RE_ASSOC_REQ_D", "value" => "12" },
		{ "name" => "INPUT_RE_ASSOC_REQ_SEC_D", "value" => "13" },
		{ "name" => "INPUT_DIS_ASSOC_STATION", "value" => "14", "comment" => " A station sent Disassociation message " },
		{ "name" => "INPUT_CLASS_3", "value" => "15" },
		{ "name" => "INPUT_AUTH_TIMEOUT", "value" => "16" },
		{ "name" => "INPUT_DE_AUTH_MNG_UNICAST", "value" => "17", "comment" => " Management unicast DeAuthentication  - by console command " },
		{ "name" => "INPUT_DE_AUTH_MNG_BROADCAST", "value" => "18", "comment" => " Management broadcast DeAuthentication  - by console command " },
		{ "name" => "INPUT_DIS_ASSOC_MNG_UNICAST", "value" => "19", "comment" => " Management unicast Disassociation  - by console command " },
		{ "name" => "INPUT_DIS_ASSOC_MNG_BROADCAST", "value" => "20", "comment" => " Management broadcast Disassociation  - by console command " },
		{ "name" => "INPUT_MAC_AUTHORIZE", "value" => "21", "comment" => " Management broadcast Disassociation  - by console command " },
		{ "name" => "INPUT_MAC_DE_AUTHORIZE", "value" => "22", "comment" => " Management broadcast Disassociation  - by console command " },
		{ "name" => "INPUT_WDS_LINK_UP", "value" => "23", "comment" => " WDS link establihed " },
		{ "name" => "INPUT_WDS_LINK_DOWN", "value" => "24", "comment" => " WDS link lost " },
		{ "name" => "INPUT_FRAME_TX_COMPLETE", "value" => "25", "comment" => " Frame TX complete " },
		{ "name" => "INPUT_MADWIFI_WRONG_PSK", "value" => "26", "comment" => " Atheros (7270) registration error due wrong WPA key " },
		{ "name" => "INPUT_WPS", "value" => "27" },
		{ "name" => "INPUT_MINI", "value" => "28" },
		{ "name" => "INPUT_RADAR", "value" => "29" },
		{ "name" => "INPUT_WPS_ENROLLEE", "value" => "30" },
		{ "name" => "INPUT_STA", "value" => "31" },
		{ "name" => "INPUT_GREENAP_PS", "value" => "32" },
		{ "name" => "INPUT_EAP_AUTHORIZED", "value" => "33", "comment" => " EAP has authorized client " },
		{ "name" => "INPUT_MWO_INTERFERENCE", "value" => "34", "comment" => " Detect microwave and switch to HT20 " },
		{ "name" => "INPUT_AUTH_EXPIRED", "value" => "35", "comment" => " Authentication expired, deauthenticate station " },
		{ "name" => "INPUT_COEXIST_SWITCH", "value" => "36", "comment" => " Switch channel width due to 802.11 Coexistence feature " },
		{ "name" => "INPUT_STA_ASSOC", "value" => "37", "comment" => " Station uplink association events " },
		{ "name" => "INPUT_STA_AUTH", "value" => "38", "comment" => " Station uplink authentication events " },
		{ "name" => "INPUT_STA_AUTHORIZATION", "value" => "39", "comment" => " Station uplink authorization events " },
		{ "name" => "INPUT_WDS_NO_TIAGGR", "value" => "40", "comment" => " Warning, no TI G++ aggregation support " },
		{ "name" => "INPUT_MAX_NODE_REACHED", "value" => "41", "comment" => " Max. number of connected stations reached " },
		{ "name" => "INPUT_RADAR_DFS_WAIT", "value" => "42", "comment" => " Start/stop of DFS wait period " },
        ]
};

$enum{wlan_info} = {
    "name" => "wlan_info",
    "enum" => [
		{ "name" => "STATUS_SUCCESSFUL", "value" => "0" },
		{ "name" => "STATUS_UNSPECIFIED", "value" => "1" },
		{ "name" => "STATUS_AUTH_NO_LONGER_VALID", "value" => "2" },
		{ "name" => "STATUS_DE_AUTH_STATION_IS_LEAVING", "value" => "3" },
		{ "name" => "STATUS_DIS_ASSOC_INACTIVITY", "value" => "4" },
		{ "name" => "STATUS_DIS_ASSOC_UNABLE_TO_HANDLE_ALL_CURRENTLY_ASSOC_STATIONS", "value" => "5" },
		{ "name" => "STATUS_CLASS_2_FROM_NON_AUTH_STATION", "value" => "6" },
		{ "name" => "STATUS_CLASS_3_FROM_NON_ASSOC_STATION", "value" => "7" },
		{ "name" => "STATUS_DIS_ASSOC_STATION_IS_LEAVING", "value" => "8" },
		{ "name" => "STATUS_STATION_REQUESTING_ASSOC_IS_NOT_AUTH", "value" => "9" },
		{ "name" => "STATUS_CAPABILITIES_FAILURE", "value" => "10" },
		{ "name" => "STATUS_REASSOC_DENIED_UNABLE_TO_CONFIRM_ASSOC", "value" => "11" },
		{ "name" => "STATUS_ASSOC_DENIED_OUT_OF_SCOPE", "value" => "12" },
		{ "name" => "STATUS_ALGO_IS_NOT_SUPPORTTED", "value" => "13" },
		{ "name" => "STATUS_AUTH_TRANSC_NUMBER_OUT_OF_SEQUENCE", "value" => "14" },
		{ "name" => "STATUS_AUTH_REJ_CHALLENGE_FAILURE", "value" => "15" },
		{ "name" => "STATUS_AUTH_REJ_TIMEOUT", "value" => "16" },
		{ "name" => "STATUS_ASSOC_DENIED_UNABLE_TO_HANDLE_ADDITIONAL_ASSOC", "value" => "17" },
		{ "name" => "STATUS_ASSOC_DENIED_RATE_FAILURE", "value" => "18" },
		{ "name" => "STATUS_ASSOC_DENIED_PREAMBLE_FAILURE", "value" => "19" },
		{ "name" => "STATUS_ASSOC_DENIED_PBCC_FAILURE", "value" => "20" },
		{ "name" => "STATUS_ASSOC_DENIED_AGILITY_FAILURE", "value" => "21" },
		{ "name" => "STATUS_DEAUTH_TX_COMPLETE_TIMEOUT", "value" => "22" },
		{ "name" => "STATUS_DEAUTH_TX_COMPLETE_OK", "value" => "23" },
		{ "name" => "STATUS_MAX", "value" => "24" },
		{ "name" => "STATUS_INVALID", "value" => "65535" },
        ]
};

$enum{wlan_info_special} = {
    "name" => "wlan_info_special",
    "enum" => [
		{ "name" => "STATUS_SUCCESS", "value" => "1" },
		{ "name" => "STATUS_FAILURE", "value" => "2" },
		{ "name" => "STATUS_TIMEOUT", "value" => "3" },
		{ "name" => "STATUS_WPS_START", "value" => "4" },
        ]
};

##########################################################################################
# ENUMS RANGE erzeugen
##########################################################################################
sub enums_range_erzeugen {
    my ( $handle, $hfile ) = @_;
    print $hfile "#ifdef _avm_dist_event_gen_enum_range_h_\n";
    print $hfile "#define _avm_dist_event_gen_enum_range_h_\n\n";
    print $handle "#include \"avm_dist_event_gen_types.h\"\n";
    print $handle "#include \"avm_dist_event_gen_enum_range.h\"\n";
    foreach my $e ( sort keys %enum ) {
        my $E = $enum{$e};
        if(not defined($E->{name}) or (length($E->{name}) < 1)) {
            print "INTERNAL ERROR: enum with no name\n";
            next;
        }

        print $hfile "extern unsigned int avm_dist_event_check_enum_range_" . $E->{name} . "(enum " . $E->{name} . " E);\n";
#        print $hfile "extern unsigned int avm_dist_event_check_enum_range_" . $E->{name} . "(enum " . $E->{name} . " E) __attribute__ ((weak));\n";
        print $handle "\nunsigned int avm_dist_event_check_enum_range_" . $E->{name} . "(enum " . $E->{name} . " E) {\n";
        print $handle "\tswitch(E) {\n";
        foreach my $i ( @{$E->{enum}} ) {
            if(defined($i->{name})) {
                print $handle "\t\tcase " . $i->{name} . ":\n";
            }
        }
        print $handle "\t\t\treturn 0;\n";
        print $handle "\t\tdefault:\n";
        print $handle "\t\t\treturn 1;\n";
        print $handle "\t}\n";
        print $handle "}\n";
    }
    print $handle "#include \"avm_dist_event_gen_enum_range_check_init.c\"\n";
    print $hfile "\n#endif /*--- #ifdef _avm_dist_event_gen_enum_range_h_ ---*/\n";
}

##########################################################################################
##########################################################################################
sub input_enum_init {
    my $count = 0; 
    foreach my $i ( keys %enum ) {
        $count++;
    }
    print STDERR "[avm_dist_event_input_enum_init] " . $count . " structs defined\n";
}

1;
