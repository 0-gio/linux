# .bash_profile
echo "Check Quality of G726 En/Decoder"

# input(filename, rate, type)
function mostest() {
    if [ "$3" == "1" ]; then
        e_mode="E" 
        d_mode="D" 
    else
        e_mode="e" 
        d_mode="d" 
    fi
    if [ ".pcm" = "${1:${#1}-4}" ]; then
      filerumpf=${1%%.pcm}
      ./g726 -${e_mode}$2 $1 ${filerumpf}.G726
      ./g726 -${d_mode}$2 ${filerumpf}.G726 ${filerumpf}_out_${2}bit.pcm
      wine pesq.exe +8000 $1 ${filerumpf}_out_${2}bit.pcm | grep MOS
    else
      ./g726 -${e_mode}$2 $1 $1.G726 -a
      ./g726 -${d_mode}$2 $1.G726  ${1}_${2}bit -a
      wine pesq.exe +8000 $1.pcm ${1}_${2}bit.pcm | grep MOS
    fi
}

gcc -Wall g726_test.c g726_avm.c g726.c pcmroute_smpconv.c -O2 -DTESTG722 -DMAINTEST -lrt -o g726 -g
sleep 1
if [ -f "$1" ] ; then
    if [ -z "$2" ] ; then
        rate=4
    else
        rate=$2
    fi
    mostest $1 $rate $3
fi
