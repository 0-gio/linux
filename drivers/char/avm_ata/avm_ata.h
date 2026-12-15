/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifndef _AVM_ATA_H_
#define _AVM_ATA_H_

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
union __avm_ata_status_command {
    struct ___avm_ata_status { 
        unsigned short AMNF : 1;
        unsigned short TKONF : 1;
        unsigned short ABRT : 1;
        unsigned short MCR : 1;
        unsigned short IDNF : 1;
        unsigned short MC : 1;
        unsigned short UNC : 1;
        unsigned short BBK : 1;
        unsigned short reserved : 8;
    } status_Bits;
    struct ___avm_ata_command { 
        unsigned short : 1;
        unsigned short : 1;
        unsigned short : 1;
        unsigned short : 1;
        unsigned short : 1;
        unsigned short : 1;
        unsigned short : 1;
        unsigned short : 1;
        unsigned short reserved : 8;
    } command_Bits;
    volatile const unsigned char status_Register;
    volatile unsigned char command_Register;
};


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
union __avm_ata_error_feature {
    struct ___avm_ata_error { 
        unsigned short AMNF : 1;
        unsigned short TKONF : 1;
        unsigned short ABRT : 1;
        unsigned short MCR : 1;
        unsigned short IDNF : 1;
        unsigned short MC : 1;
        unsigned short UNC : 1;
        unsigned short BBK : 1;
        unsigned short reserved : 8;
    } error_Bits;
    struct ___avm_ata_ { 
        unsigned short : 1;
        unsigned short : 1;
        unsigned short : 1;
        unsigned short : 1;
        unsigned short : 1;
        unsigned short : 1;
        unsigned short : 1;
        unsigned short : 1;
        unsigned short reserved : 8;
    } feature_Bits;
    volatile unsigned char error_Register;
    volatile unsigned char feature_Register;
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct ___avm_ata_register { 
    unsigned char Register;
    unsigned char reserved;
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct _avm_ata_cs0 {
    /*--- offset  0 shorts ---*/ unsigned short data;
    /*--- offset  1 shorts ---*/ union __avm_ata_error_feature error_feature;
    /*--- offset  2 shorts ---*/ struct ___avm_ata_register sector_count;
    /*--- offset  3 shorts ---*/ struct ___avm_ata_register sector_number; /*--- used for LBA_0_7; ---*/
    /*--- offset  4 shorts ---*/ struct ___avm_ata_register cylinders_low; /*--- used for LBA_8_15; ---*/
    /*--- offset  5 shorts ---*/ struct ___avm_ata_register cylinders_high; /*--- used for LBA_16_23; ---*/
    /*--- offset  6 shorts ---*/ struct ___avm_ata_register drive_head; /*--- used for LBA_24_27; ---*/
    /*--- offset  7 shorts ---*/ union __avm_ata_status_command status_command;
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct _avm_ata_cs1 {
    unsigned short reserved[6];
    /*--- offset  6 shorts ---*/ union __avm_ata_status_command altenative_status;
    /*--- offset  7 shorts ---*/ struct ___avm_ata_register deivce_addr; /*--- used for LBA_24_27; ---*/
};
    
    
    
    
    
    
    
    

      






#endif /*--- #ifndef _AVM_ATA_H_ ---*/
