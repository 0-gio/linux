#! /usr/bin/perl -w
package avm_dist_event_perl_convert;
use strict;
use warnings;
use Exporter ();

our ($VERSION, @ISA, @EXPORT, @EXPORT_OK, %EXPORT_TAGS);

$VERSION     = 1.00;
@ISA = qw(Exporter);
@EXPORT = qw(avm_dist_event_read_from_binary_struct_avm_dist_event_pm_info_stat
		&avm_dist_event_read_from_binary_struct_avm_dist_cpmac_port
		&avm_dist_event_read_from_binary_struct_avm_dist_event_source_unregister
		&avm_dist_event_read_from_binary_struct_avm_dist_event_data
		&avm_dist_event_read_from_binary_struct_avm_dist_event_powermanagment_status
		&avm_dist_event_read_from_binary_struct_avm_dist_event_sink_unregister
		&avm_dist_event_read_from_binary_struct_avm_dist_event_telefonprofile
		&avm_dist_event_read_from_binary_struct_avm_dist_event_message
		&avm_dist_event_read_from_binary_struct_avm_dist_event_ping
		&avm_dist_event_read_from_binary_struct_avm_dist_event_led_status
		&avm_dist_event_read_from_binary_struct_avm_dist_event_push_button
		&avm_dist_event_read_from_binary_struct_avm_dist_event_source_trigger
		&avm_dist_event_read_from_binary_struct_avm_dist_event_source_register
		&avm_dist_event_read_from_binary_struct_avm_dist_event_cpmac
		&avm_dist_event_read_from_binary_struct_avm_dist_event_sink_trigger
		&avm_dist_event_read_from_binary_struct_avm_dist_event_cpu_idle
		&avm_dist_event_read_from_binary_struct_avm_dist_event_unserialised
		&avm_dist_event_read_from_binary_struct_avm_dist_event_sink_register
		&avm_dist_event_read_from_binary_struct_avm_dist_event_wlan
		&avm_dist_event_read_from_binary_struct_avm_dist_event_temperature
		&avm_dist_event_read_from_binary_struct_avm_dist_event_led_info
	);

@EXPORT_OK = qw();


##########################################################################################
# convert function for 'struct avm_dist_event_pm_info_stat'
##########################################################################################
sub avm_dist_event_read_from_binary_struct_avm_dist_event_pm_info_stat {
	my ( $msg_length, $in_ref ) = $@;
	my $offset = 0;
	my $struct_offset;
	my $array_element_anzahl = 0;
	my $array_element_size = 1;

	####### liste of hash components #######
	my $reserved1;
	my $rate_sumact;
	my $rate_sumcum;
	my $rate_systemact;
	my $rate_systemcum;
	my $system_status;
	my $rate_dspact;
	my $rate_dspcum;
	my $rate_wlanact;
	my $rate_wlancum;
	my $wlan_devices;
	my $wlan_status;
	my $rate_ethact;
	my $rate_ethcum;
	my $eth_status;
	my $rate_abact;
	my $rate_abcum;
	my $isdn_status;
	my $rate_dectact;
	my $rate_dectcum;
	my $rate_battchargeact;
	my $rate_battchargecum;
	my $dect_status;
	my $rate_usbhostact;
	my $rate_usbhostcum;
	my $usb_status;
	my $act_temperature;
	my $min_temperature;
	my $max_temperature;
	my $avg_temperature;
	my $rate_lteact;
	my $rate_ltecum;

	####### convert binary message to hash components #######

	# c-struct component 'reserved1' at offset '0'
	$reserved1 = unpack("C", $in_ref);
	$offset += 1;

	# c-struct component 'rate_sumact' at offset '1'
	$rate_sumact = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'rate_sumcum' at offset '2'
	$rate_sumcum = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'rate_systemact' at offset '3'
	$rate_systemact = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'rate_systemcum' at offset '4'
	$rate_systemcum = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'system_status' at offset '5'
	$system_status = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'rate_dspact' at offset '6'
	$rate_dspact = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'rate_dspcum' at offset '7'
	$rate_dspcum = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'rate_wlanact' at offset '8'
	$rate_wlanact = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'rate_wlancum' at offset '9'
	$rate_wlancum = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'wlan_devices' at offset '10'
	$wlan_devices = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'wlan_status' at offset '11'
	$wlan_status = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'rate_ethact' at offset '12'
	$rate_ethact = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'rate_ethcum' at offset '13'
	$rate_ethcum = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'eth_status' at offset '14'
	$eth_status = unpack("a" . $offset . "/>S", $in_ref);
	$offset += 2;

	# c-struct component 'rate_abact' at offset '16'
	$rate_abact = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'rate_abcum' at offset '17'
	$rate_abcum = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'isdn_status' at offset '18'
	$isdn_status = unpack("a" . $offset . "/>S", $in_ref);
	$offset += 2;

	# c-struct component 'rate_dectact' at offset '20'
	$rate_dectact = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'rate_dectcum' at offset '21'
	$rate_dectcum = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'rate_battchargeact' at offset '22'
	$rate_battchargeact = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'rate_battchargecum' at offset '23'
	$rate_battchargecum = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'dect_status' at offset '24'
	$dect_status = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'rate_usbhostact' at offset '25'
	$rate_usbhostact = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'rate_usbhostcum' at offset '26'
	$rate_usbhostcum = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'usb_status' at offset '27'
	$usb_status = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'act_temperature' at offset '28'
	$act_temperature = unpack("a" . $offset . "/", $in_ref);
	$offset += 0;

	# c-struct component 'min_temperature' at offset '28'
	$min_temperature = unpack("a" . $offset . "/", $in_ref);
	$offset += 0;

	# c-struct component 'max_temperature' at offset '28'
	$max_temperature = unpack("a" . $offset . "/", $in_ref);
	$offset += 0;

	# c-struct component 'avg_temperature' at offset '28'
	$avg_temperature = unpack("a" . $offset . "/", $in_ref);
	$offset += 0;

	# c-struct component 'rate_lteact' at offset '28'
	$rate_lteact = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'rate_ltecum' at offset '29'
	$rate_ltecum = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;


	####### return hash and used length #######
	$return ( {
		"reserved1" => $reserved1,
		"rate_sumact" => $rate_sumact,
		"rate_sumcum" => $rate_sumcum,
		"rate_systemact" => $rate_systemact,
		"rate_systemcum" => $rate_systemcum,
		"system_status" => $system_status,
		"rate_dspact" => $rate_dspact,
		"rate_dspcum" => $rate_dspcum,
		"rate_wlanact" => $rate_wlanact,
		"rate_wlancum" => $rate_wlancum,
		"wlan_devices" => $wlan_devices,
		"wlan_status" => $wlan_status,
		"rate_ethact" => $rate_ethact,
		"rate_ethcum" => $rate_ethcum,
		"eth_status" => $eth_status,
		"rate_abact" => $rate_abact,
		"rate_abcum" => $rate_abcum,
		"isdn_status" => $isdn_status,
		"rate_dectact" => $rate_dectact,
		"rate_dectcum" => $rate_dectcum,
		"rate_battchargeact" => $rate_battchargeact,
		"rate_battchargecum" => $rate_battchargecum,
		"dect_status" => $dect_status,
		"rate_usbhostact" => $rate_usbhostact,
		"rate_usbhostcum" => $rate_usbhostcum,
		"usb_status" => $usb_status,
		"act_temperature" => $act_temperature,
		"min_temperature" => $min_temperature,
		"max_temperature" => $max_temperature,
		"avg_temperature" => $avg_temperature,
		"rate_lteact" => $rate_lteact,
		"rate_ltecum" => $rate_ltecum,
	}, $offset );
}


##########################################################################################
# convert function for 'struct avm_dist_cpmac_port'
##########################################################################################
sub avm_dist_event_read_from_binary_struct_avm_dist_cpmac_port {
	my ( $msg_length, $in_ref ) = $@;
	my $offset = 0;
	my $struct_offset;
	my $array_element_anzahl = 0;
	my $array_element_size = 1;

	####### liste of hash components #######
	my $cable;
	my $link;
	my $speed100;
	my $fullduplex;
	my $speed;
	my $maxspeed;

	####### convert binary message to hash components #######

	# c-struct component 'cable' at offset '0'
	$cable = unpack("", $in_ref);
	$offset += 0;

	# c-struct component 'link' at offset '0'
	$link = unpack("", $in_ref);
	$offset += 0;

	# c-struct component 'speed100' at offset '0'
	$speed100 = unpack("", $in_ref);
	$offset += 0;

	# c-struct component 'fullduplex' at offset '0'
	$fullduplex = unpack("", $in_ref);
	$offset += 0;

	# c-struct component 'speed' at offset '0'
	$speed = unpack(">I", $in_ref);
	$offset += 4;

	# c-struct component 'maxspeed' at offset '4'
	$maxspeed = unpack("a" . $offset . "/>I", $in_ref);
	$offset += 4;


	####### return hash and used length #######
	$return ( {
		"cable" => $cable,
		"link" => $link,
		"speed100" => $speed100,
		"fullduplex" => $fullduplex,
		"speed" => $speed,
		"maxspeed" => $maxspeed,
	}, $offset );
}


##########################################################################################
# convert function for 'struct avm_dist_event_source_unregister'
##########################################################################################
sub avm_dist_event_read_from_binary_struct_avm_dist_event_source_unregister {
	my ( $msg_length, $in_ref ) = $@;
	my $offset = 0;
	my $struct_offset;
	my $array_element_anzahl = 0;
	my $array_element_size = 1;

	####### liste of hash components #######
	my $id_mask;
	my $name;

	####### convert binary message to hash components #######

	# c-struct component 'id_mask' at offset '0'
	$id_mask = unpack("", $in_ref);
	$offset += 0;

	# c-struct component 'name' at offset '0'
	$name = unpack("C32", $in_ref);
	$offset += 32;


	####### return hash and used length #######
	$return ( {
		"id_mask" => $id_mask,
		"name" => $name,
	}, $offset );
}


##########################################################################################
# convert function for 'struct avm_dist_event_data'
##########################################################################################
sub avm_dist_event_read_from_binary_struct_avm_dist_event_data {
	my ( $msg_length, $in_ref ) = $@;
	my $offset = 0;
	my $struct_offset;
	my $array_element_anzahl = 0;
	my $array_element_size = 1;

	####### liste of hash components #######
	my $type;
	my $data;

	####### convert binary message to hash components #######

	# c-struct component 'type' at offset '0'
	$type = unpack(">I", $in_ref);
	$offset += 4;

	# c-struct component 'data' at offset '4'
	( $data, $struct_offset ) = avm_dist_event_read_from_binary_union_avm_dist_event_data_union(
				( $msg_length - $offset), unpack("a" . $offset . "/C" . ($msg_length - $offset), $in_ref));
	$offset += $struct_offset;


	####### return hash and used length #######
	$return ( {
		"type" => $type,
		"data" => $data,
	}, $offset );
}


##########################################################################################
# convert function for 'struct avm_dist_event_powermanagment_status'
##########################################################################################
sub avm_dist_event_read_from_binary_struct_avm_dist_event_powermanagment_status {
	my ( $msg_length, $in_ref ) = $@;
	my $offset = 0;
	my $struct_offset;
	my $array_element_anzahl = 0;
	my $array_element_size = 1;

	####### liste of hash components #######
	my $type;
	my $param;

	####### convert binary message to hash components #######

	# c-struct component 'type' at offset '0'
	$type = unpack(">I", $in_ref);
	$offset += 4;

	# c-struct component 'param' at offset '4'
	( $param, $struct_offset ) = avm_dist_event_read_from_binary_union___powermanagment_status_union(
				( $msg_length - $offset), unpack("a" . $offset . "/C" . ($msg_length - $offset), $in_ref));
	$offset += $struct_offset;


	####### return hash and used length #######
	$return ( {
		"type" => $type,
		"param" => $param,
	}, $offset );
}


##########################################################################################
# convert function for 'struct avm_dist_event_sink_unregister'
##########################################################################################
sub avm_dist_event_read_from_binary_struct_avm_dist_event_sink_unregister {
	my ( $msg_length, $in_ref ) = $@;
	my $offset = 0;
	my $struct_offset;
	my $array_element_anzahl = 0;
	my $array_element_size = 1;

	####### liste of hash components #######
	my $id_mask;

	####### convert binary message to hash components #######

	# c-struct component 'id_mask' at offset '0'
	$id_mask = unpack("", $in_ref);
	$offset += 0;


	####### return hash and used length #######
	$return ( {
		"id_mask" => $id_mask,
	}, $offset );
}


##########################################################################################
# convert function for 'struct avm_dist_event_telefonprofile'
##########################################################################################
sub avm_dist_event_read_from_binary_struct_avm_dist_event_telefonprofile {
	my ( $msg_length, $in_ref ) = $@;
	my $offset = 0;
	my $struct_offset;
	my $array_element_anzahl = 0;
	my $array_element_size = 1;

	####### liste of hash components #######
	my $on;

	####### convert binary message to hash components #######

	# c-struct component 'on' at offset '0'
	$on = unpack(">I", $in_ref);
	$offset += 4;


	####### return hash and used length #######
	$return ( {
		"on" => $on,
	}, $offset );
}


##########################################################################################
# convert function for 'struct avm_dist_event_message'
##########################################################################################
sub avm_dist_event_read_from_binary_struct_avm_dist_event_message {
	my ( $msg_length, $in_ref ) = $@;
	my $offset = 0;
	my $struct_offset;
	my $array_element_anzahl = 0;
	my $array_element_size = 1;

	####### liste of hash components #######
	my $magic;
	my $nonce;
	my $flags;
	my $result;
	my $type;
	my $message;

	####### convert binary message to hash components #######

	# c-struct component 'magic' at offset '0'
	$magic = unpack(">I", $in_ref);
	$offset += 4;

	# c-struct component 'nonce' at offset '4'
	$nonce = unpack("a" . $offset . "/>I", $in_ref);
	$offset += 4;

	# c-struct component 'flags' at offset '8'
	$flags = unpack("a" . $offset . "/>I", $in_ref);
	$offset += 4;

	# c-struct component 'result' at offset '12'
	$result = unpack("a" . $offset . "/", $in_ref);
	$offset += 0;

	# c-struct component 'type' at offset '12'
	$type = unpack("a" . $offset . "/>I", $in_ref);
	$offset += 4;

	# c-struct component 'message' at offset '16'
	( $message, $struct_offset ) = avm_dist_event_read_from_binary_union_avm_dist_event_message_union(
				( $msg_length - $offset), unpack("a" . $offset . "/C" . ($msg_length - $offset), $in_ref));
	$offset += $struct_offset;


	####### return hash and used length #######
	$return ( {
		"magic" => $magic,
		"nonce" => $nonce,
		"flags" => $flags,
		"result" => $result,
		"type" => $type,
		"message" => $message,
	}, $offset );
}


##########################################################################################
# convert function for 'struct avm_dist_event_ping'
##########################################################################################
sub avm_dist_event_read_from_binary_struct_avm_dist_event_ping {
	my ( $msg_length, $in_ref ) = $@;
	my $offset = 0;
	my $struct_offset;
	my $array_element_anzahl = 0;
	my $array_element_size = 1;

	####### liste of hash components #######
	my $seq;

	####### convert binary message to hash components #######

	# c-struct component 'seq' at offset '0'
	$seq = unpack(">I", $in_ref);
	$offset += 4;


	####### return hash and used length #######
	$return ( {
		"seq" => $seq,
	}, $offset );
}


##########################################################################################
# convert function for 'struct avm_dist_event_led_status'
##########################################################################################
sub avm_dist_event_read_from_binary_struct_avm_dist_event_led_status {
	my ( $msg_length, $in_ref ) = $@;
	my $offset = 0;
	my $struct_offset;
	my $array_element_anzahl = 0;
	my $array_element_size = 1;

	####### liste of hash components #######
	my $id;
	my $state;
	my $param_len;
	my $params;

	####### convert binary message to hash components #######

	# c-struct component 'id' at offset '0'
	$id = unpack(">I", $in_ref);
	$offset += 4;

	# c-struct component 'state' at offset '4'
	$state = unpack("a" . $offset . "/>I", $in_ref);
	$offset += 4;

	# c-struct component 'param_len' at offset '8'
	$param_len = unpack("a" . $offset . "/>I", $in_ref);
	$offset += 4;

	# c-struct component 'params' at offset '12'
	$params = unpack("a" . $offset . "/C245", $in_ref);
	$offset += 245;


	####### return hash and used length #######
	$return ( {
		"id" => $id,
		"state" => $state,
		"param_len" => $param_len,
		"params" => $params,
	}, $offset );
}


##########################################################################################
# convert function for 'struct avm_dist_event_push_button'
##########################################################################################
sub avm_dist_event_read_from_binary_struct_avm_dist_event_push_button {
	my ( $msg_length, $in_ref ) = $@;
	my $offset = 0;
	my $struct_offset;
	my $array_element_anzahl = 0;
	my $array_element_size = 1;

	####### liste of hash components #######
	my $key;
	my $pressed;

	####### convert binary message to hash components #######

	# c-struct component 'key' at offset '0'
	$key = unpack(">I", $in_ref);
	$offset += 4;

	# c-struct component 'pressed' at offset '4'
	$pressed = unpack("a" . $offset . "/>I", $in_ref);
	$offset += 4;


	####### return hash and used length #######
	$return ( {
		"key" => $key,
		"pressed" => $pressed,
	}, $offset );
}


##########################################################################################
# convert function for 'struct avm_dist_event_source_trigger'
##########################################################################################
sub avm_dist_event_read_from_binary_struct_avm_dist_event_source_trigger {
	my ( $msg_length, $in_ref ) = $@;
	my $offset = 0;
	my $struct_offset;
	my $array_element_anzahl = 0;
	my $array_element_size = 1;

	####### liste of hash components #######
	my $id;

	####### convert binary message to hash components #######

	# c-struct component 'id' at offset '0'
	$id = unpack(">I", $in_ref);
	$offset += 4;


	####### return hash and used length #######
	$return ( {
		"id" => $id,
	}, $offset );
}


##########################################################################################
# convert function for 'struct avm_dist_event_source_register'
##########################################################################################
sub avm_dist_event_read_from_binary_struct_avm_dist_event_source_register {
	my ( $msg_length, $in_ref ) = $@;
	my $offset = 0;
	my $struct_offset;
	my $array_element_anzahl = 0;
	my $array_element_size = 1;

	####### liste of hash components #######
	my $id_mask;
	my $name;

	####### convert binary message to hash components #######

	# c-struct component 'id_mask' at offset '0'
	$id_mask = unpack("", $in_ref);
	$offset += 0;

	# c-struct component 'name' at offset '0'
	$name = unpack("C32", $in_ref);
	$offset += 32;


	####### return hash and used length #######
	$return ( {
		"id_mask" => $id_mask,
		"name" => $name,
	}, $offset );
}


##########################################################################################
# convert function for 'struct avm_dist_event_cpmac'
##########################################################################################
sub avm_dist_event_read_from_binary_struct_avm_dist_event_cpmac {
	my ( $msg_length, $in_ref ) = $@;
	my $offset = 0;
	my $struct_offset;
	my $array_element_anzahl = 0;
	my $array_element_size = 1;

	####### liste of hash components #######
	my $ports;
	my $port;

	####### convert binary message to hash components #######

	# c-struct component 'ports' at offset '0'
	$ports = unpack(">I", $in_ref);
	$offset += 4;

	# c-struct component 'port' at offset '4'
	( $port, $struct_offset ) = avm_dist_event_read_from_binary_struct_avm_dist_cpmac_port(
				( $msg_length - $offset), unpack("a" . $offset . "/C" . ($msg_length - $offset), $in_ref));
	$offset += $struct_offset;


	####### return hash and used length #######
	$return ( {
		"ports" => $ports,
		"port" => $port,
	}, $offset );
}


##########################################################################################
# convert function for 'struct avm_dist_event_sink_trigger'
##########################################################################################
sub avm_dist_event_read_from_binary_struct_avm_dist_event_sink_trigger {
	my ( $msg_length, $in_ref ) = $@;
	my $offset = 0;
	my $struct_offset;
	my $array_element_anzahl = 0;
	my $array_element_size = 1;

	####### liste of hash components #######
	my $id;
	my $data;

	####### convert binary message to hash components #######

	# c-struct component 'id' at offset '0'
	$id = unpack(">I", $in_ref);
	$offset += 4;

	# c-struct component 'data' at offset '4'
	( $data, $struct_offset ) = avm_dist_event_read_from_binary_struct_avm_dist_event_data(
				( $msg_length - $offset), unpack("a" . $offset . "/C" . ($msg_length - $offset), $in_ref));
	$offset += $struct_offset;


	####### return hash and used length #######
	$return ( {
		"id" => $id,
		"data" => $data,
	}, $offset );
}


##########################################################################################
# convert function for 'struct avm_dist_event_cpu_idle'
##########################################################################################
sub avm_dist_event_read_from_binary_struct_avm_dist_event_cpu_idle {
	my ( $msg_length, $in_ref ) = $@;
	my $offset = 0;
	my $struct_offset;
	my $array_element_anzahl = 0;
	my $array_element_size = 1;

	####### liste of hash components #######
	my $cpu_idle;
	my $dsl_dsp_idle;
	my $voice_dsp_idle;
	my $mem_strictlyused;
	my $mem_cacheused;
	my $mem_physfree;

	####### convert binary message to hash components #######

	# c-struct component 'cpu_idle' at offset '0'
	$cpu_idle = unpack("C", $in_ref);
	$offset += 1;

	# c-struct component 'dsl_dsp_idle' at offset '1'
	$dsl_dsp_idle = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'voice_dsp_idle' at offset '2'
	$voice_dsp_idle = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'mem_strictlyused' at offset '3'
	$mem_strictlyused = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'mem_cacheused' at offset '4'
	$mem_cacheused = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;

	# c-struct component 'mem_physfree' at offset '5'
	$mem_physfree = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;


	####### return hash and used length #######
	$return ( {
		"cpu_idle" => $cpu_idle,
		"dsl_dsp_idle" => $dsl_dsp_idle,
		"voice_dsp_idle" => $voice_dsp_idle,
		"mem_strictlyused" => $mem_strictlyused,
		"mem_cacheused" => $mem_cacheused,
		"mem_physfree" => $mem_physfree,
	}, $offset );
}


##########################################################################################
# convert function for 'struct avm_dist_event_unserialised'
##########################################################################################
sub avm_dist_event_read_from_binary_struct_avm_dist_event_unserialised {
	my ( $msg_length, $in_ref ) = $@;
	my $offset = 0;
	my $struct_offset;
	my $array_element_anzahl = 0;
	my $array_element_size = 1;

	####### liste of hash components #######
	my $evnt_id;
	my $data_len;
	my $data;

	####### convert binary message to hash components #######

	# c-struct component 'evnt_id' at offset '0'
	$evnt_id = unpack("", $in_ref);
	$offset += 0;

	# c-struct component 'data_len' at offset '0'
	$data_len = unpack(">I", $in_ref);
	$offset += 4;

	# c-struct component 'data' at offset '4'
	$data = unpack("a" . $offset . "/C", $in_ref);
	$offset += 1;


	####### return hash and used length #######
	$return ( {
		"evnt_id" => $evnt_id,
		"data_len" => $data_len,
		"data" => $data,
	}, $offset );
}


##########################################################################################
# convert function for 'struct avm_dist_event_sink_register'
##########################################################################################
sub avm_dist_event_read_from_binary_struct_avm_dist_event_sink_register {
	my ( $msg_length, $in_ref ) = $@;
	my $offset = 0;
	my $struct_offset;
	my $array_element_anzahl = 0;
	my $array_element_size = 1;

	####### liste of hash components #######
	my $id_mask;

	####### convert binary message to hash components #######

	# c-struct component 'id_mask' at offset '0'
	$id_mask = unpack("", $in_ref);
	$offset += 0;


	####### return hash and used length #######
	$return ( {
		"id_mask" => $id_mask,
	}, $offset );
}


##########################################################################################
# convert function for 'struct avm_dist_event_wlan'
##########################################################################################
sub avm_dist_event_read_from_binary_struct_avm_dist_event_wlan {
	my ( $msg_length, $in_ref ) = $@;
	my $offset = 0;
	my $struct_offset;
	my $array_element_anzahl = 0;
	my $array_element_size = 1;

	####### liste of hash components #######
	my $u1;
	my $event;
	my $info;
	my $status;
	my $u2;
	my $if_name;
	my $ev_initiator;
	my $ev_reason;

	####### convert binary message to hash components #######

	# c-struct component 'u1' at offset '0'
	$u1 = unpack(">I", $in_ref);
	$offset += 4;

	# c-struct component 'event' at offset '4'
	$event = unpack("a" . $offset . "/>I", $in_ref);
	$offset += 4;

	# c-struct component 'info' at offset '8'
	$info = unpack("a" . $offset . "/>I", $in_ref);
	$offset += 4;

	# c-struct component 'status' at offset '12'
	$status = unpack("a" . $offset . "/>I", $in_ref);
	$offset += 4;

	# c-struct component 'u2' at offset '16'
	$u2 = unpack("a" . $offset . "/>I", $in_ref);
	$offset += 4;

	# c-struct component 'if_name' at offset '20'
	$if_name = unpack("a" . $offset . "/C16", $in_ref);
	$offset += 16;

	# c-struct component 'ev_initiator' at offset '36'
	$ev_initiator = unpack("a" . $offset . "/>I", $in_ref);
	$offset += 4;

	# c-struct component 'ev_reason' at offset '40'
	$ev_reason = unpack("a" . $offset . "/>I", $in_ref);
	$offset += 4;


	####### return hash and used length #######
	$return ( {
		"u1" => $u1,
		"event" => $event,
		"info" => $info,
		"status" => $status,
		"u2" => $u2,
		"if_name" => $if_name,
		"ev_initiator" => $ev_initiator,
		"ev_reason" => $ev_reason,
	}, $offset );
}


##########################################################################################
# convert function for 'struct avm_dist_event_temperature'
##########################################################################################
sub avm_dist_event_read_from_binary_struct_avm_dist_event_temperature {
	my ( $msg_length, $in_ref ) = $@;
	my $offset = 0;
	my $struct_offset;
	my $array_element_anzahl = 0;
	my $array_element_size = 1;

	####### liste of hash components #######
	my $temperature;

	####### convert binary message to hash components #######

	# c-struct component 'temperature' at offset '0'
	$temperature = unpack(">I", $in_ref);
	$offset += 4;


	####### return hash and used length #######
	$return ( {
		"temperature" => $temperature,
	}, $offset );
}


##########################################################################################
# convert function for 'struct avm_dist_event_led_info'
##########################################################################################
sub avm_dist_event_read_from_binary_struct_avm_dist_event_led_info {
	my ( $msg_length, $in_ref ) = $@;
	my $offset = 0;
	my $struct_offset;
	my $array_element_anzahl = 0;
	my $array_element_size = 1;

	####### liste of hash components #######
	my $mode;
	my $param1;
	my $param2;
	my $gpio_driver_type;
	my $gpio;
	my $pos;
	my $name;

	####### convert binary message to hash components #######

	# c-struct component 'mode' at offset '0'
	$mode = unpack(">I", $in_ref);
	$offset += 4;

	# c-struct component 'param1' at offset '4'
	$param1 = unpack("a" . $offset . "/>I", $in_ref);
	$offset += 4;

	# c-struct component 'param2' at offset '8'
	$param2 = unpack("a" . $offset . "/>I", $in_ref);
	$offset += 4;

	# c-struct component 'gpio_driver_type' at offset '12'
	$gpio_driver_type = unpack("a" . $offset . "/>I", $in_ref);
	$offset += 4;

	# c-struct component 'gpio' at offset '16'
	$gpio = unpack("a" . $offset . "/>I", $in_ref);
	$offset += 4;

	# c-struct component 'pos' at offset '20'
	$pos = unpack("a" . $offset . "/>I", $in_ref);
	$offset += 4;

	# c-struct component 'name' at offset '24'
	$name = unpack("a" . $offset . "/C32", $in_ref);
	$offset += 32;


	####### return hash and used length #######
	$return ( {
		"mode" => $mode,
		"param1" => $param1,
		"param2" => $param2,
		"gpio_driver_type" => $gpio_driver_type,
		"gpio" => $gpio,
		"pos" => $pos,
		"name" => $name,
	}, $offset );
}



1;
