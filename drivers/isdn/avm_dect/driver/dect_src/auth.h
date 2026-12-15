#ifndef __AUTH_H
#define __AUTH_H


/********** Auth structures **********/

// Do not change the order of the states
typedef enum
{
  auth_state_IDLE=0,
  auth_state_A11_F_6_11,
  auth_state_A11_F_9_15,
  auth_state_A11_F_12_19,
  auth_state_A11_F_15_23,
  auth_state_A12_F_6_11,
  auth_state_A12_F_9_15,
  auth_state_A12_F_12_19,
  auth_state_A12_F_15_23,
  auth_state_A21_F_6_11,
  auth_state_A21_F_9_15,
  auth_state_A21_F_12_19,
  auth_state_A21_F_15_23,
  auth_state_A22_F_6_11,
  auth_state_A22_F_9_15,
  auth_state_A22_F_12_19,
  auth_state_A22_F_15_23
} AuthStateType;

#endif
