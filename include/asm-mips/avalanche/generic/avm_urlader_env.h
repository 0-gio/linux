/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifndef _avm_urlader_env_h_
#define _avm_urlader_env_h_

/*------------------------------------------------------------------------------------------*\
 * ACHTUNG: Werte muessen mit denen des Urlader uerbereinstimmen !!!!!!
\*------------------------------------------------------------------------------------------*/
#define FLASH_ENV_ENTRY_SIZE	        128 
#define MAX_ENV_ENTRY	                80  


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern char *avm_urlader_env_get_variable(int);
extern char *avm_urlader_env_get_value_by_id(unsigned int);
extern char *avm_urlader_env_get_value(char *);
extern int avm_urlader_env_set_variable(char *, char *);
extern int avm_urlader_env_unset_variable(char *);
extern int avm_urlader_env_defrag(void);


#endif /*--- #ifndef _avm_urlader_env_h_ ---*/
