/*---------------------------------------------------------------------------*\
    Modul : v42macro.h	created at  Wed 24-Jul-1996 15:33:44 by GS
\*---------------------------------------------------------------------------*/
#ifndef V42MACRO_H_INCLUDED
#define V42MACRO_H_INCLUDED

/*---------------------------------------------------------------------------*\
    fuer 11 bit max. Codesize
\*---------------------------------------------------------------------------*/
#define HT_CODES	2048	/* 11bits */
#define HT_MAX_CODE	(HT_CODES-1)
/*----- #define HT_SLOTS	257 -----*/
#define HT_SLOTS	761
/*----- #define HT_SLOTS_OFFSET 0 -----*/
#define HT_SLOTS_OFFSET HT_CODES
#define KEY(a,b)	(unsigned long)a + ((unsigned long)b<<8);
#define HASH(k) ((unsigned int)(( ((k) % HT_SLOTS)+HT_SLOTS_OFFSET )))

/*---------------------------------------------------------------------------*\
    MACROS (for Dictionary)

    Entry: struct {
		unsigned long key;	  // HTable
		unsigned int  childcount; // HChildCount
		unsigned int  prev;	  // HPrev
		unsigned int  next;	  // HNext
	   };
\*---------------------------------------------------------------------------*/
#define NODEPARENT(x)	 ((HTable[x]>>8)&0x7ff)
#define PARENT(k)	 (((k)>>8)&0x7ff)
#define NODECHARACTER(x) (HTable[x]&0x0ff)
#define CHARACTER(k)	 ((k)&0x0ff)
#define ISPARENTNODE(x)  (HChildCount[x])

/*---------------------------------------------------------------------------*\
    uses
    unsigned int entry;

\*---------------------------------------------------------------------------*/
#ifdef DEBUG_LOW
#define SEARCHNODE(slot,key) {	 \
int check=0;\
debug_S("slot");		    \
debug_I(slot-HT_SLOTS_OFFSET,10);		   \
    entry = HNext[slot];	 \
    for( check=0 ; check<HT_CODES ; check++ ) { 	     \
debug_S(".");			 \
debug_I(entry>=HT_CODES ? entry-HT_SLOTS_OFFSET : entry,10);		      \
	if( entry==slot )	 \
	    goto new_code;	 \
	if( key==HTable[entry] ) \
	    goto old_code;	 \
	entry = HNext[entry];	 \
	rehashes++;		 \
    }				 \
    return -1;\
}
#else
#define SEARCHNODE(slot,key) {	 \
    entry = HNext[slot];	 \
    for(  ;  ;	) {		 \
	if( entry==slot )	 \
	    goto new_code;	 \
	if( HTable[entry]==key ) \
	    goto old_code;	 \
	entry = HNext[entry];	 \
	rehashes++;		 \
    }				 \
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef DEBUG_LOW
/*----- tail -----*/
#define INSERTNODE(slot,x,parent,key) {  \
debug_S("Ins"); 		     \
debug_I(x,10);			     \
debug_S("->");			     \
debug_I(slot-HT_SLOTS_OFFSET,10);    \
    HTable[x] = key;		     \
    HChildCount[parent]++;	     \
    HChildCount[x]=0;		     \
				     \
    HPrev[x] = HPrev[slot];	     \
    HNext[ HPrev[slot] ] = x;	     \
    HPrev[slot] = x;		     \
    HNext[x] = slot;		     \
}
#else
#if 0
/*----- head -----*/
#define INSERTNODE(slot,x,parent,key) {  \
    HTable[x] = key;		     \
    HChildCount[parent]++;	     \
    HChildCount[x]=0;		     \
				     \
    HNext[x] = HNext[slot];	     \
    HPrev[ HNext[slot] ] = x;	     \
    HNext[slot] = x;		     \
    HPrev[x] = slot;		     \
}
#else
/*----- tail -----*/
#define INSERTNODE(slot,x,parent,key) {  \
    HTable[x] = key;		     \
    HChildCount[parent]++;	     \
    HChildCount[x]=0;		     \
				     \
    HPrev[x] = HPrev[slot];	     \
    HNext[ HPrev[slot] ] = x;	     \
    HPrev[slot] = x;		     \
    HNext[x] = slot;		     \
}
#endif
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef DEBUG_LOW
#define DELETENODE(x) { 	  \
debug_S("Del"); 		  \
debug_I(x,10);			  \
    HChildCount[NODEPARENT(x)]--; \
				  \
    HNext[ HPrev[x] ] = HNext[x]; \
    HPrev[ HNext[x] ] = HPrev[x]; \
    HNext[x] = 0;		  \
    HPrev[x] = 0;		  \
}
#else
#define DELETENODE(x) { 	  \
    HChildCount[NODEPARENT(x)]--; \
    HNext[ HPrev[x] ] = HNext[x]; \
    HPrev[ HNext[x] ] = HPrev[x]; \
}
#endif

/*---------------------------------------------------------------------------*\
    uses wrap defined in V42Enc und V42Dec
\*---------------------------------------------------------------------------*/
#ifdef DEBUG_LOW

#define RECOVERNODE {				   \
int check=c1;					   \
    c1++;					   \
    /*----- wrapping codenumbers ? -----*/	   \
    if( c1>=n2 ) {				   \
	c1=FIRST_FREE;				   \
	wrap = 1;				   \
    }						   \
    if( wrap ) {				   \
	for(  ;  ;  ) { 			   \
if( check==c1 ) { debug_S( "no leaf found" ); return -44; }\
	    /*----- is leafnode ? -----*/	   \
	    if( !ISPARENTNODE(c1) ) {		   \
debug_S("recover:"); debug_I(c1,10);			  \
		DELETENODE(c1); 		   \
		break;				   \
	    }					   \
	    c1++;				   \
	    /*----- wrapping codenumbers ? -----*/ \
	    if( c1>=n2 ) {			   \
		c1=FIRST_FREE;			   \
	    }					   \
	}					   \
    }						   \
}

#else

#define RECOVERNODE {				   \
    c1++;					   \
    /*----- wrapping codenumbers ? -----*/	   \
    if( c1>=n2 ) {				   \
	c1=FIRST_FREE;				   \
	wrap = 1;				   \
    }						   \
    if( wrap ) {				   \
	for(  ;  ;  ) { 			   \
	    /*----- is leafnode ? -----*/	   \
	    if( !ISPARENTNODE(c1) ) {		   \
		DELETENODE(c1); 		   \
		break;				   \
	    }					   \
	    c1++;				   \
	    /*----- wrapping codenumbers ? -----*/ \
	    if( c1>=n2 ) {			   \
		c1=FIRST_FREE;			   \
	    }					   \
	}					   \
    }						   \
}

#endif

/*---------------------------------------------------------------------------*\
    MACROS (for escape cycle)
\*---------------------------------------------------------------------------*/
#ifdef DEBUG_LOW
#define CYCLEESC {	 \
    escape+=V42_ESCCYCLE;\
    escape&=0x0ff;	 \
debug_S("\n[esc="); debug_I(escape,10); debug_S("]");\
}
#else
#define CYCLEESC {	 \
    escape+=V42_ESCCYCLE;\
    escape&=0x0ff;	 \
}
#endif

#define CHECKESC(c) { \
    if( (c)==escape ) \
	CYCLEESC;     \
}

#define CHECKESCT(c) {	     \
    if( (c)==escape ) {      \
	*Out=V42_EID; Out++; \
	CYCLEESC;	     \
    }			     \
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#endif
