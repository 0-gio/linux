unsigned char get_sizeof_acip_ie (acip_ie_p_t acip_ie_p);
unsigned int extract_emc(acip_buffer_t *acip_buffer);
void acip_init_acip_buffer(acip_buffer_p_t acip_buffer_p,
                                  acip_ft_t feature_type);
acip_error_t acip_append_infoel_ll(acip_buffer_p_t buffer_p,
  acip_ie_p_t     acip_ie_p);
acip_error_t acip_write_phone_number(acip_ie_p_t acip_ie_p,
  const_phone_number_p_t  number_p);
acip_error_t acip_write_u8(acip_ie_p_t acip_ie_p,
  u8 value);
acip_ie_p_t acip_fetch_acip_ie_buffer(acip_ft_t feature_type,
  acip_fe_t feature_element, acip_fa_t feature_action, unsigned int escape);
