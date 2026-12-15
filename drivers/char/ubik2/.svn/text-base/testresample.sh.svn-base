# .bash_profile
echo "Check Quality of up and downsampling"
gcc pcmroute_smpconv.c -Wall -DMAINTEST -DPCMROUTE_SUPPORT_16KHZ -DRESAMPLE_TEST -Wall -ggdb -O0 -o resample
rm -rf resample8_down.pcm
rm -rf resample16_up.pcm
sleep 1
if [ -f "$1" ] ; then
  ./resample -d $1
  wine pesq.exe +16000 $1 resample16_up.pcm | grep MOS
fi
if [ -f "$2" ] ; then
  ./resample -u $2
  wine pesq.exe +8000 $2 resample8_down.pcm | grep MOS
fi
