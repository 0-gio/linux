#ifndef __basop_h__
#define __basop_h__

struct _base_table {
    __int16 (*abs_s)(__int16 var1);
    __int32 (*L_abs)(__int32 L_var1);
    __int16 (*add)(__int16 var1, __int16 var2);
    __int16 (*sub)(__int16 var1, __int16 var2);
    __int32 (*L_add)(__int32 L_var1, __int32 L_var2);
    __int32 (*L_sub)(__int32 L_var1, __int32 L_var2);
    __int16 (*shl)(__int16 var1,int var2);
    __int16 (*shr)(__int16 var1,int var2);
    __int32 (*L_shl)(__int32 L_var1, int var2);
    __int32 (*L_shr)(__int32 L_var1, int var2);
    __int32 (*L_msu)(__int32 L_var3, __int16 var1, __int16 var2);
    __int32 (*L_mac)(__int32 L_var3, __int16 var1, __int16 var2);
    __int32 (*L_mult)(__int16 var1,__int16 var2);
    __int16 (*mult)(__int16 var1, __int16 var2);
    __int16 (*mac)(__int16 var3, __int16 var1, __int16 var2);
    __int16 (*sature)(__int32 L_var1);

    Word16  (*g722_filtez)(Word16 dlt[], Word16 bl[]);
    void (*g722_upzero)(Word16 dlt [], Word16 bl []);
    Word16 (*g722_filtep)(Word16 rlt[], Word16 al[]);
    void (*g722_uppol1)(Word16 al[], Word16 plt[]);
    void (*g722_uppol2)(Word16 al[], Word16 plt[]);

    Word16 (*g722_quantl)(Word16 el, Word16 detl);
    void (*g722_qmf_filter)(Word32 *paccuma, Word32 *paccumb, Word16 delayx[]);

    /*--- Funktionen zum Speed ausmetern: ---*/
    __int16 (*addspeed)(__int16 var1, __int16 var2);
    __int32 (*L_addspeed)(__int32 L_var1, __int32 L_var2);
    __int16 (*shlspeed)(__int16 var1,int var2);
    __int32 (*L_shlspeed)(__int32 L_var1, int var2);
    __int32 (*L_macspeed)(__int32 L_var3, __int16 var1, __int16 var2);
    __int32 (*L_multspeed)(__int16 var1,__int16 var2);
    __int16 (*multspeed)(__int16 var1, __int16 var2);
    __int16 (*macspeed)(__int16 var3, __int16 var1, __int16 var2);
};

struct _base_table ACTUAL __attribute__ ((aligned (32))) = {
    add:    addfunc,
    sub:    subfunc,
    abs_s:  abs_sfunc,
    L_add:  L_addfunc,
    L_sub:  L_subfunc,
    L_abs:  L_absfunc,
    shl:    shlfunc,
    shr:    shrfunc, 
    L_shl:  L_shlfunc,
    L_shr:  L_shrfunc,
    L_msu:  L_msufunc,
    L_mac:  L_macfunc,
    L_mult: L_multfunc,
    mult:   multfunc,
    mac:    macfunc,
    sature: saturefunc,
    g722_filtez: g722_filtezfunc,
    g722_upzero: g722_upzerofunc,
    g722_filtep: g722_filtepfunc,
    g722_uppol1: g722_uppol1func,
    g722_uppol2: g722_uppol2func,
    g722_quantl: g722_quantlfunc,
    g722_qmf_filter: g722_qmf_filterfunc,

    /*--- Funktionen zum Speed ausmetern: ---*/
    L_addspeed: L_addspeedfunc,
    addspeed:    addspeedfunc,
    shlspeed:    shlspeedfunc,
    L_shlspeed:  L_shlspeedfunc,
    L_macspeed:  L_macspeedfunc,
    L_multspeed: L_multspeedfunc,
    multspeed:   multspeedfunc,
    macspeed:    macspeedfunc,
} ;
#endif/*--- #ifndef __basop_h__ ---*/
