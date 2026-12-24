#include "avm_dist_event_gen_endian_external_defines.h"
#include "avm_dist_event_gen_enum_range.h"

void init_enum_check(void) {
	convert_message_struct_avm_dist_event_data[0].enum_check_function = (unsigned int (*)(unsigned int))avm_dist_event_check_enum_range_avm_dist_event_data_type;
	convert_message_struct_avm_dist_event_powermanagment_status[0].enum_check_function = (unsigned int (*)(unsigned int))avm_dist_event_check_enum_range__powermanagment_status_type;
	convert_message_struct_avm_dist_event_message[4].enum_check_function = (unsigned int (*)(unsigned int))avm_dist_event_check_enum_range_avm_dist_event_msg_type;
}
