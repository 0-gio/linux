/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifndef _sangam_reset_h_
#define _sangam_reset_h_


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
enum _sangam_reset_cause {
    reset_cause_poweron    = 0,
    reset_cause_software_0 = 1,
    reset_cause_watchdog   = 2,
    reset_cause_software_1 = 3
};

enum _sangam_reset_cause sangam_reset_status(void);




#endif /*--- #ifndef _sangam_reset_h_ ---*/
