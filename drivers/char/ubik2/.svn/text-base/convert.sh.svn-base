# .bash_profile
gcc pcmroute_smpconv.c -Wall -DMAINTEST -DPCMROUTE_SUPPORT_16KHZ -DRESAMPLE_TEST -Wall -ggdb -O0 -o resample
gcc -Wall pcmroute_g722.c pcmroute_smpconv.c -DTESTG722 -DMAINTEST -o g722
sleep 1
./g722     -d DECT1_out.pcm D16.pcm
cp          VOIP2_out.pcm L16.pcm
./resample VOIP3_out.pcm P16.pcm
./resample NT_B1_out.pcm  P8.pcm
cp          SLIC2_out.pcm   L8.pcm
