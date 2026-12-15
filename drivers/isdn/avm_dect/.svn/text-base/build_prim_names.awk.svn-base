#! /usr/bin/awk -f

BEGIN {   
    FS = "[ ,=]+" ; 
    printf "/* list of primitive names for debug purposes only */ \n" ; 
    printf "#ifndef NDEBUG\n" ; 
    printf "#include \"driver/os_src/rtxdef.h\"\n"
    printf "#include \"driver/os_src/projcfg.h\"\n"
    printf "#include <primitiv.h>\n" ; 
    printf "#include \"driver/os_src/dect_debug.h\"\n\n" ; 
    printf "#undef PRIMITIV_H\n" ; 
    printf "#define DBG_PRIM_TABLE(a) { a, #a }\n\n" ; 
    printf "dbg_table_t g_primitive_names[] = {\n" 
} 
/^[ \t]+ [A-Z_]/ { printf "   DBG_PRIM_TABLE(%s),\n", $2 }
/^ *#/ { print $0 }

END {
    printf "};\n\n"
    printf "#endif\n"
}

