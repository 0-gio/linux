
# echo "9" > /proc/sysrq-trigger
echo AVMDBG_EOF 0 >/dev/debug
cat /dev/debug &

#echo enable avm > /proc/ppa/api/dbg 
#echo enable uc > /proc/ppa/api/dbg 
#echo enable dbg > /proc/ppa/api/dbg 

echo pid eth0 > /proc/1/net/avm_pa/control
echo pid eth1 > /proc/1/net/avm_pa/control

if ! grep ata /proc/cmdline ; then 
    echo pid ptm_vr9 > /proc/1/net/avm_pa/control
fi

echo vpid dsl > /proc/1/net/avm_pa/control
echo enable > /proc/1/net/avm_pa/control

