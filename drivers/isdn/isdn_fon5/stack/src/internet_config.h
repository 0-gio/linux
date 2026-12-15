/*-------------------------------------------------------------------------------------*\

    $Id: internet_config.h 1.2 2003/07/08 10:11:33Z NPansch Exp $

    $Log: internet_config.h $
    Revision 1.2  2003/07/08 10:11:33Z  NPansch
    - NP: Parameter korrigiert
    Revision 1.1  2003/07/01 11:32:39Z  NPansch
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef _internet_config_h_
#define _internet_config_h_

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
typedef enum _internet_config_status {
    internet_config_success,                 /*--- aktion erfolgreich ---*/
    internet_config_success_more_data,       /*--- aktion erfolgreich, weitere Daten folgen ---*/
    internet_config_fail
} internet_config_status;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
struct _Internet_Journal {
    enum _Internet_Journal_Event {
        Internet_Journal_Event_Unspecified          = 0,
        Internet_Journal_Event_Info                 = 1,
        Internet_Journal_Event_Warning              = 2,
        Internet_Journal_Event_Error                = 3,
        Internet_Journal_Event_Alert                = 4,
        Internet_Journal_Event_InternetConnected    = 5,
        Internet_Journal_Event_InternetDisconnected = 6,
    } Internet_Journal_Event;
    unsigned int Time;   /*--- in Sekunden seit dem 01.01.2000 0:00 ---*/
    unsigned int EventId;
    unsigned char EventText[1 /* ggf mehr */];  /*--- Event Text in cstruct ---*/
};

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
struct _InternetDSL_Statistic {
    enum _InternetDSL_Statistic_Id {
        InternetDSL_Statistic_Today          = 0,
        InternetDSL_Statistic_Yesterday      = 1,
        InternetDSL_Statistic_Current_Week   = 2,
        InternetDSL_Statistic_Last_Week      = 3,
        InternetDSL_Statistic_Current_Month  = 4,
        InternetDSL_Statistic_Last_Month     = 5,
        InternetDSL_Statistic_Total_Summ     = 6
    } StatisticId;

    /* time stamp */
    unsigned int Time;   /*--- in Sekunden seit dem 01.01.2000 0:00 ---*/

    /* Verbindungszeit */
    unsigned int ConnectionTime;  /*--- in Sekuden ---*/

    /* Transfervolumen */
    unsigned int GByteSent;
    unsigned int ByteSent;
    unsigned int GByteReceived;
    unsigned int ByteReceived;
};

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
enum _Internet_Config_More {
    Internet_Config_More_Middle                 = 0,
    Internet_Config_More_First_And_More_To_Come = 1,
    Internet_Config_More_Last                   = 2,
    Internet_Config_More_First_And_Last         = 3
};

/*-------------------------------------------------------------------------------------*\
    Wird beim Register aufgerufen, liefert die Version für die Config Software
\*-------------------------------------------------------------------------------------*/
internet_config_status InternetConfig_Read_Version(unsigned int *Version);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
internet_config_status InternetConfig_Read_Config(enum _Internet_Config_More More, void *Config, unsigned int *Length, unsigned int MaxLength);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
internet_config_status InternetConfig_Write_Config(enum _Internet_Config_More More, void *Config, unsigned int Length);

/*-------------------------------------------------------------------------------------*\
    Es werden alle verfügbaren Journal Sätze geliefert
\*-------------------------------------------------------------------------------------*/
internet_config_status InternetConfig_Read_Journal(enum _Internet_Config_More More, void *Journal, unsigned int *Length, unsigned int MaxLength);

/*-------------------------------------------------------------------------------------*\
    Es werden alle verfügbaren Statistic Sätze geliefert.
\*-------------------------------------------------------------------------------------*/
internet_config_status InternetConfig_Read_Statistic(enum _Internet_Config_More More, void *Statistic, unsigned int *Length, unsigned int MaxLength);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
internet_config_status InternetConfig_Clear_Statistic(void);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
internet_config_status InternetConfig_Clear_Journal(void);





#endif /*--- #ifndef _internet_config_h_ ---*/
