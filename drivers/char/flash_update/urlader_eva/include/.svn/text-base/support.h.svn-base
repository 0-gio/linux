/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/

#include "_stdio.h"
                     
#ifndef	___SUPPORT_H___
#define	___SUPPORT_H___
       
void SkipSpaces(char **ptr);
char *strcat(char *s1, const char *s2); 
char *strcpy(char *s1, const char *s2); 
char *strncpy(char *s1, const char *s2, int len);
/*--- int strncmp(const char * cs,const char * ct,size_t count); ---*/ 
unsigned int strlen(const char *str); 
int strcmp(const char *s1,const char *s2);

int islower(char c);
int isupper(char c); 
int isalpha(char c); 
int isdigit(char c);
int isalnum(char c);
int ischar(char c);
int isxdigit(char c);

unsigned int myatox(char *str,unsigned int *num); 
unsigned int atox(char *str, unsigned int *num, int base);
int atoibase (const char *nptr, unsigned int base);

int toupper(char c); 

char *strtok(char *s, int c); 

int convert_IP(char *str, unsigned int *IP_Address);

#endif

