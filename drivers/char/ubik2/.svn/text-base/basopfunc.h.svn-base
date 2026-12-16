/*--------------------------------------------------------------------------------*\
 * Funktionen fuer ref und opt
\*--------------------------------------------------------------------------------*/
static __int16 abs_sfunc(__int16 var1)                               { return abs_s(var1); }
static __int32 L_absfunc(__int32 L_var1)                             { return L_abs(L_var1); }
static __int16 addfunc(__int16 var1, __int16 var2)                   { return add(var1, var2); } 
static __int16 subfunc(__int16 var1, __int16 var2)                   { return sub(var1, var2); }
static __int32 L_addfunc(__int32 L_var1, __int32 L_var2)             { return L_add(L_var1, L_var2); }
static __int32 L_subfunc(__int32 L_var1, __int32 L_var2)             { return L_sub(L_var1, L_var2);};
static __int16 shlfunc(__int16 var1,int var2)                        { return shl(var1, var2); }
static __int16 shrfunc(__int16 var1,int var2)                        { return shr(var1, var2); }
static __int32 L_shlfunc(__int32 L_var1, int var2)                   { return L_shl(L_var1, var2); }
static __int32 L_shrfunc(__int32 L_var1, int var2)                   { return L_shr(L_var1, var2); }
static __int32 L_msufunc(__int32 L_var3, __int16 var1, __int16 var2) { return L_msu(L_var3, var1, var2); }
static __int32 L_macfunc(__int32 L_var3, __int16 var1, __int16 var2) { return L_mac(L_var3, var1, var2); }
static __int32 L_multfunc(__int16 var1,__int16 var2)                 { return L_mult(var1, var2); }
static __int16 multfunc(__int16 var1, __int16 var2)                  { return mult(var1, var2); }
static __int16 macfunc(__int16 var3, __int16 var1, __int16 var2)     { return mac(var3, var1, var2); }
static __int16 saturefunc(__int32 L_var1)                            { return sature(L_var1);}   

static Word16 g722_filtezfunc(Word16 dlt[], Word16 bl[]) { return g722_filtez(dlt, bl);}
static void g722_upzerofunc (Word16 dlt [], Word16 bl []) { g722_upzero(dlt, bl);}
static Word16 g722_filtepfunc (Word16 rlt[], Word16 al[]) { return g722_filtep(rlt, al);}
static void g722_uppol1func(Word16 al[], Word16 plt[]) { g722_uppol1(al, plt); }
static void g722_uppol2func(Word16 al[], Word16 plt[]) { g722_uppol2(al, plt); }
static Word16 g722_quantlfunc (Word16 el, Word16 detl) { return g722_quantl(el, detl);}
static void g722_qmf_filterfunc(Word32 *paccuma, Word32 *paccumb, Word16 delayx[]) { g722_qmf_filter(paccuma, paccumb, delayx); }

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static __int16 shlspeedfunc(__int16 var1,int var2) {
    var1 = shl(var1, var2);
    var1 = shl(var1, var2);
    var1 = shl(var1, var2);
    var1 = shl(var1, var2);
    var1 = shl(var1, var2);
    return var1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static __int32 L_shlspeedfunc(__int32 L_var1, int var2) { 
    L_var1 = L_shl(L_var1, var2);
    L_var1 = L_shl(L_var1, var2);
    L_var1 = L_shl(L_var1, var2);
    L_var1 = L_shl(L_var1, var2);
    L_var1 = L_shl(L_var1, var2);
    return L_var1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static __int32 L_macspeedfunc(__int32 L_var3, __int16 var1, __int16 var2) { 
    L_var3 = L_mac(L_var3, var1, var2);
    L_var3 = L_mac(L_var3, var1, var2);
    L_var3 = L_mac(L_var3, var1, var2);
    L_var3 = L_mac(L_var3, var1, var2);
    L_var3 = L_mac(L_var3, var1, var2);
    return L_var3;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static __int16 macspeedfunc(__int16 var3, __int16 var1, __int16 var2) {
    var3 = mac(var3, var1, var2);
    var3 = mac(var3, var1, var2);
    var3 = mac(var3, var1, var2);
    var3 = mac(var3, var1, var2);
    var3 = mac(var3, var1, var2);
    return var3;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static __int32 L_multspeedfunc(__int16 var1,__int16 var2) { 
    register __int32 out;
    out = L_mult(var1, var2); 
    out = L_mult((__int16)out, var2); 
    out = L_mult((__int16)out, var2); 
    out = L_mult((__int16)out, var2); 
    out = L_mult((__int16)out, var2); 
    return out;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static __int16 multspeedfunc(__int16 var1, __int16 var2) { 
    var1 = mult(var1, var2);
    var1 = mult(var1, var2);
    var1 = mult(var1, var2);
    var1 = mult(var1, var2);
    var1 = mult(var1, var2);
    return var1;
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static __int16 addspeedfunc(__int16 var1, __int16 var2)  {
    var1 = add(var1, var2);
    var1 = add(var1, var2);
    var1 = add(var1, var2);
    var1 = add(var1, var2);
    var1 = add(var1, var2); 
    return var1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static __int32 L_addspeedfunc(__int32 L_var1, __int32 L_var2) { 
    L_var1 = L_add(L_var1, L_var2);
    L_var1 = L_add(L_var1, L_var2);
    L_var1 = L_add(L_var1, L_var2);
    L_var1 = L_add(L_var1, L_var2);
    L_var1 = L_add(L_var1, L_var2);
    return L_var1;
}
