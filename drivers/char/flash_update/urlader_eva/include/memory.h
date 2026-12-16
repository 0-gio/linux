/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/

#ifndef _MEMORY_H_
#define _MEMORY_H_

void *memset(void *dest, int value, size_t count); 
void *memcpy(void *Dest, const void *Source, size_t Count); 
int memcmp(char *ptr1, char *ptr2, int len); 

#endif
