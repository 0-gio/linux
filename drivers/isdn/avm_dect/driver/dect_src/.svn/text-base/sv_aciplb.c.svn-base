#include "driver/os_src/kernel.h"
#include <linux/string.h>
#include <linux/slab.h>

#if defined (PROTOCOL_SWISSVOICE_COMPATIBLE)

#include "driver/dect_src/sv_acip_types.h"
#include "driver/dect_src/sv_aciplb.h"
#include "driver/dect_src/api_fp.h"
#include "driver/os_src/dect_debug.h"

/*============================================================================
Local Variable Definitions
============================================================================*/

static u8 get_feature_action_escape (acip_fa_p_t * fa_escape_p)
{
  u8 lv_delta_offset = 0;

  while (**fa_escape_p == ACIP_ESCAPE_FA)
  {
    (*fa_escape_p)++;
    lv_delta_offset++;
  }

  return (lv_delta_offset);
}

unsigned char get_sizeof_acip_ie (acip_ie_p_t acip_ie_p)
{
  u8                 lv_delta_offset;
  acip_fa_escape_p_t lv_fa_escape_p;

  if ((acip_ie_p->acip_feature_action & ACIP_FIXED_LENGTH_BIT_IN_FA_MSK) ==
       ACIP_FIXED_LENGTH_BIT_IS_SET)
  {
    /* fixed length bit in feature action is set */
    if (acip_ie_p->acip_feature_action == ACIP_ESCAPE_FA)
    {
      /* feature action is acip_escape_fa */
      lv_fa_escape_p  = (acip_fa_escape_p_t)&acip_ie_p->acip_feature_action;
      lv_delta_offset =
             get_feature_action_escape ((acip_fa_p_t *)(void *)&lv_fa_escape_p);

      if ((lv_fa_escape_p->acip_feature_action &
           ACIP_FIXED_LENGTH_BIT_IN_FA_MSK) == ACIP_FIXED_LENGTH_BIT_IS_SET)
      {
        /* fixed length bit in feature action is set */
        return (ACIP_IE_HEADER_LENGTH + lv_delta_offset + ONE_OCTET_LENGTH);
      }
      else
      {
        /* variable length */
        return (ACIP_IE_HEADER_LENGTH + LENGTH_OF_LENGTH + lv_delta_offset +
                lv_fa_escape_p->length);
      }
    }
    else
    {
      /* fixed length bit in feature action is set */
      return (ACIP_IE_HEADER_LENGTH + ONE_OCTET_LENGTH);
    }
  }
  else
  {
    /* variable length */
    return (ACIP_IE_HEADER_LENGTH + LENGTH_OF_LENGTH +
            acip_ie_p->acip_info.variable_length_data.length);
  }
}

unsigned int extract_emc(acip_buffer_t *acip_buffer)
{
  if (((esc_ie_p_t)(void *)acip_buffer)->identifier == MSG_INFO_EL_ESCAPE_TO_PROP) {
    if (((esc_ie_p_t)(void *)acip_buffer)->discriminator_type != MSG_ESC_TO_PROP_DISCR_TYPE_EMC) {
      return (DECT_EMC_UNKNOWN);
    }
    return ((((esc_ie_p_t)(void *)acip_buffer)->emc[0]) << 8) |
      ((esc_ie_p_t)(void *)acip_buffer)->emc[1];
  } else if (((iwu_p_t)(void *)acip_buffer)->name == MSG_INFO_EL_IWU_TO_IWU) {
    if ((((iwu_p_t)(void *)acip_buffer)->prot_discr & 0xBf) != MSG_IWU_PD_USER_SPECIFIC)
    {
      return (DECT_EMC_UNKNOWN);
    }
    if (((iwu_p_t)(void *)acip_buffer)->discr_type != MSG_IWU_DISCR_TYPE_EMC)
    {
      return (DECT_EMC_UNKNOWN);
    }
    return ((((iwu_p_t)(void *)acip_buffer)->emc[0]) << 8) |
      ((iwu_p_t)(void *)acip_buffer)->emc[1];
  } else {
    return (DECT_EMC_UNKNOWN);
  }
}

static u8 test_ie_if_fixed_length (acip_ie_p_t acip_ie_p, u8 length)
{
  u8                 lv_delta_offset;
  acip_fa_escape_p_t lv_fa_escape_p;

  if ((acip_ie_p->acip_feature_action & ACIP_FIXED_LENGTH_BIT_IN_FA_MSK) ==
       ACIP_FIXED_LENGTH_BIT_IS_SET)
  {
    /* fixed length bit in feature action is set */
    if (acip_ie_p->acip_feature_action == ACIP_ESCAPE_FA)
    {
      /* feature action is acip_escape_fa */
      lv_fa_escape_p  = (acip_fa_escape_p_t)&acip_ie_p->acip_feature_action;
      lv_delta_offset =
             get_feature_action_escape ((acip_fa_p_t *)(void *)&lv_fa_escape_p);

      if ((lv_fa_escape_p->acip_feature_action &
           ACIP_FIXED_LENGTH_BIT_IN_FA_MSK) == ACIP_FIXED_LENGTH_BIT_IS_SET)
      {
        /* fixed length bit in feature action is set */
        return (FIXED_LENGTH);
      }
      else
      {
        /* variable length */
        if (length > MAX_ACIP_INFO_LENGTH - lv_fa_escape_p->length -
                     lv_delta_offset)
        {
          return (ACIP_OUT_OF_SPACE);
        }
        return (VARIABLE_LENGTH);
      }
    }
    else
    {
      /* fixed length bit in feature action is set */
      return (FIXED_LENGTH);
    }
  }
  else
  {
    /* variable length */
    if (length > MAX_ACIP_INFO_LENGTH -
                 acip_ie_p->acip_info.variable_length_data.length)
    {
      return (ACIP_OUT_OF_SPACE);
    }
    return (VARIABLE_LENGTH);
  }
}

acip_ie_p_t acip_fetch_acip_ie_buffer(acip_ft_t feature_type,
  acip_fe_t feature_element, acip_fa_t feature_action, unsigned int   escape)
{
  acip_fa_escape_p_t lv_fa_escape_p;
  acip_ie_p_t        lv_acip_ie_p;

  lv_acip_ie_p = (acip_ie_p_t)Alloc (sizeof (acip_ie_t)); /* Fetch Memory by SEOS */

  if(lv_acip_ie_p == NULL)
  {
      DEB_ERR("No memory for acip\n");
      return NULL;
  }

  lv_acip_ie_p->acip_feature_type    = feature_type;
  lv_acip_ie_p->acip_feature_element = feature_element;

  /* Copy a feature action escape in the acip ie if escape = true */
  if (escape == TRUE)
  {
    lv_acip_ie_p->acip_feature_action = ACIP_ESCAPE_FA;
  }
  else
  {
    lv_acip_ie_p->acip_feature_action = feature_action;
  }

  if ((lv_acip_ie_p->acip_feature_action & ACIP_FIXED_LENGTH_BIT_IN_FA_MSK) ==
       ACIP_FIXED_LENGTH_BIT_IS_SET)
  {
    /* fixed length bit in feature action is set */
    if (lv_acip_ie_p->acip_feature_action == ACIP_ESCAPE_FA)
    {
      /* feature action is acip_escape_fa */
      lv_fa_escape_p  = (acip_fa_escape_p_t)&lv_acip_ie_p->acip_feature_action;
      (void) get_feature_action_escape ((acip_fa_p_t *)(void *)&lv_fa_escape_p);

      lv_fa_escape_p->acip_feature_action = feature_action;

      if ((lv_fa_escape_p->acip_feature_action &
           ACIP_FIXED_LENGTH_BIT_IN_FA_MSK) == ACIP_FIXED_LENGTH_BIT_IS_SET)
      {
        ;
      }
      else
      {
        lv_fa_escape_p->length = ZERO_LENGTH;                          /* Set variable length to 0 */
      }
    }
  }
  else
  {
    lv_acip_ie_p->acip_info.variable_length_data.length = ZERO_LENGTH; /* Set variable length to 0 */
  }
  return(lv_acip_ie_p);
}

static u8 check_acip_write (acip_ie_p_t             acip_ie_p,
                           u8*                     length,
                           acip_fa_escape_p_t * fa_escape_p,
                           u8                      sizeof_value)
{
  u8 lv_delta_offset;

  if ((acip_ie_p->acip_feature_action & ACIP_FIXED_LENGTH_BIT_IN_FA_MSK) ==
       ACIP_FIXED_LENGTH_BIT_IS_SET)
  {
    /* fixed length bit in feature action is set */
    if (acip_ie_p->acip_feature_action == ACIP_ESCAPE_FA)
    {
      /* feature action is acip_escape_fa */
      *fa_escape_p  = (acip_fa_escape_p_t)&acip_ie_p->acip_feature_action;
      lv_delta_offset =
             get_feature_action_escape ((acip_fa_p_t *)(void *)fa_escape_p);

      if (((*fa_escape_p)->acip_feature_action &
           ACIP_FIXED_LENGTH_BIT_IN_FA_MSK) == ACIP_FIXED_LENGTH_BIT_IS_SET)
      {
        /* fixed length bit in feature action is set */
        if (lv_delta_offset > MAX_ACIP_INFO_LENGTH)
        {
          return (ACIP_OUT_OF_SPACE);
        }
        return(FA_FIXED_LENGTH);
      }
      else
      {
        /* variable length */
        if (lv_delta_offset >= MAX_ACIP_INFO_LENGTH)
        {
          return (ACIP_OUT_OF_SPACE);
        }

        *length = (*fa_escape_p)->length;                       /* store acip ie length in lv_length */

        if (*length <= (MAX_ACIP_INFO_LENGTH - sizeof_value
                       - lv_delta_offset))
        {
          return(FA_VARIABLE_LENGTH);
        }
        else
        {
          return(ACIP_OUT_OF_SPACE);
        }
      }
    }
    else
    {
      /* normal fixed length */
      return(FIXED_LENGTH);
    }
  }
  else
  {
    /* variable length */
    *length = acip_ie_p->acip_info.variable_length_data.length; /* store acip ie length in lv_length */

    if (*length <= (MAX_ACIP_INFO_LENGTH - sizeof_value))
    {
      return(VARIABLE_LENGTH);
    }
    else
    {
      return(ACIP_OUT_OF_SPACE);
    }
  }
}

acip_error_t acip_write_u8(acip_ie_p_t acip_ie_p,
  u8 value)
{
  u8                 lv_length;
  u8                 lv_error;
  acip_fa_escape_p_t lv_fa_escape_p;

  lv_error = check_acip_write (acip_ie_p,
                               &lv_length,
                               &lv_fa_escape_p,
                               sizeof (value));

  switch (lv_error)
  {
    /* write the value in the acip ie and adjust the acip ie length */
    case FIXED_LENGTH:
      acip_ie_p->acip_info.fixed_length_data = value;
    break;

    case FA_FIXED_LENGTH:
      lv_fa_escape_p->length = value;
    break;

    case VARIABLE_LENGTH:
      acip_ie_p->acip_info.variable_length_data.variable_info[lv_length] = value;
      (acip_ie_p->acip_info.variable_length_data.length)++;
    break;

    case FA_VARIABLE_LENGTH:
      lv_fa_escape_p->variable_info[lv_length] = value;
      (lv_fa_escape_p->length)++;
    break;

    default:
      return (ACIP_NOT_SUCCESS);
  }

  return (ACIP_SUCCESS);
}

acip_error_t acip_write_phone_number(acip_ie_p_t acip_ie_p,
  const_phone_number_p_t  number_p)
{
  u8                 lv_phone_number_length;
  u8                 lv_error;
  u8                 lv_counter;


  lv_phone_number_length = number_p->length;

  /* test if fixed length bit is set and if phone number have enougth space in acip_ie_p */
  lv_error = test_ie_if_fixed_length (acip_ie_p, lv_phone_number_length);

  if (lv_error == FIXED_LENGTH)
  {
    return (ACIP_ASSERTED);
  }

  if (lv_error != VARIABLE_LENGTH)
  {
    return (lv_error);
  }

  lv_error = acip_write_u8 (acip_ie_p, *(u8 *)number_p); /* copy phone number length to acip_ie_p */

  /* copy phone number with id_and_type to acip_ie_p */
  for (lv_counter  = 1;
       lv_counter <= lv_phone_number_length &&
       lv_error   == ACIP_SUCCESS;
       lv_counter++)
  {
    number_p = (phone_number_p_t)((u8 *)number_p + 1);
    lv_error = acip_write_u8 (acip_ie_p, *(u8 *)number_p);
  }

  return (lv_error);
}

acip_error_t acip_append_infoel_ll(acip_buffer_p_t buffer_p,
                                          acip_ie_p_t     acip_ie_p)
{
  u8                 lv_buffer_length;
  u8                 lv_acip_ie_length;

  if (!buffer_p || !acip_ie_p)
  {
    return(ACIP_ASSERTED);
  }

  lv_acip_ie_length = get_sizeof_acip_ie (acip_ie_p);

  lv_buffer_length  = ((iwu_ie_p_t)buffer_p)->length;

  if (lv_acip_ie_length + lv_buffer_length + LENGTH_OF_DECT_IE_AND_LENGTH
      <= MAX_DECT_IE_LENGTH)
  {
    memcpy((buffer_p + LENGTH_OF_DECT_IE_AND_LENGTH + lv_buffer_length),
            acip_ie_p, lv_acip_ie_length);

    ((iwu_ie_p_t)buffer_p)->length = lv_buffer_length + lv_acip_ie_length;

    return(ACIP_SUCCESS);
  }
  else
  {
    return(ACIP_OUT_OF_SPACE);
  }
}

void acip_init_acip_buffer(acip_buffer_p_t acip_buffer_p,
                                  acip_ft_t feature_type)
{
  if (feature_type == ACIP_CALL_ORIENTED_FT)
  {
    /* Fill in the ESCAPE TO PROP header */
    ((acip_esc_buffer_p_t)(void *)acip_buffer_p)->esc_header.identifier
      = MSG_INFO_EL_ESCAPE_TO_PROP;

    ((acip_esc_buffer_p_t)(void *)acip_buffer_p)->esc_header.length = 4;

    ((acip_esc_buffer_p_t)(void *)acip_buffer_p)->
                 esc_header.discriminator_type = MSG_ESC_TO_PROP_DISCR_TYPE_EMC;

    ((acip_esc_buffer_p_t)(void *)acip_buffer_p)->esc_header.emc[0]
      = (u8)((ACIP_PROTOCOL_VERSION &
              ACIP_PROTOCOL_VERSION_MSK_0) >> SHIFT_ONE_BYTE);                   /*lint !e778 !e572 That is not a excessive shift */

    ((acip_esc_buffer_p_t)(void *)acip_buffer_p)->esc_header.emc[1]
      = (u8)(ACIP_PROTOCOL_VERSION & ACIP_PROTOCOL_VERSION_MSK_1);

    ((acip_esc_buffer_p_t)(void *)acip_buffer_p)->acip_protocol_revision
      = ACIP_PROTOCOL_REVISION;
  }
  else
  {
    /* Fill in the IWU TO IWU header */
    ((acip_iwu_buffer_p_t)(void *)acip_buffer_p)->iwu_header.identifier
      = MSG_INFO_EL_IWU_TO_IWU;

    ((acip_iwu_buffer_p_t)(void *)acip_buffer_p)->iwu_header.length = 5;

    ((acip_iwu_buffer_p_t)(void *)acip_buffer_p)->
                   iwu_header.protocol_discriminator = MSG_IWU_PD_USER_SPECIFIC;

    ((acip_iwu_buffer_p_t)(void *)acip_buffer_p)->
                         iwu_header.discriminator_type = MSG_IWU_DISCR_TYPE_EMC;

    ((acip_iwu_buffer_p_t)(void *)acip_buffer_p)->iwu_header.emc[0]
      = (u8)((ACIP_PROTOCOL_VERSION &
              ACIP_PROTOCOL_VERSION_MSK_0) >> SHIFT_ONE_BYTE);                   /*lint !e778 !e572 That is not a excessive shift */

    ((acip_iwu_buffer_p_t)(void *)acip_buffer_p)->iwu_header.emc[1]
      = (u8)(ACIP_PROTOCOL_VERSION & ACIP_PROTOCOL_VERSION_MSK_1);

    ((acip_iwu_buffer_p_t)(void *)acip_buffer_p)->acip_protocol_revision
      = ACIP_PROTOCOL_REVISION;
  }
}

acip_buffer_p_t acip_fetch_acip_buffer(acip_ft_t feature_type)
{
  acip_buffer_p_t lv_acip_buffer_p;

  lv_acip_buffer_p = (acip_buffer_p_t)Alloc(sizeof (acip_buffer_t)); /* Fetch Memory by SEOS */
  if(lv_acip_buffer_p == NULL)
  {
      DEB_ERR("No memory for acip fetch\n");
      return NULL;
  }
  acip_init_acip_buffer(lv_acip_buffer_p, feature_type);
  return((acip_buffer_p_t)lv_acip_buffer_p);
}

#endif
