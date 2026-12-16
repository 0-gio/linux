
algos="pclink"

list="6 12 25 35 40 60"

for dB in $list
	do
		for what in $algos
			do
				./dectecho emil2_mitpause.aud $what 1 $dB
				sox -r 8k -e signed -b16 -c1 --type raw  NE_ECout.pcm $what.$dB.emil2_mitpause.wav
				./dectecho emil2_vertauscht.aud $what 1 $dB
				sox -r 8k -e signed -b16 -c1 --type raw  NE_ECout.pcm $what.$dB.emil2_vertauscht.wav
				./dectecho emil2_orig.aud $what 1 $dB
				sox -r 8k -e signed -b16 -c1 --type raw  NE_ECout.pcm $what.$dB._emil2_orig.wav
				./dectecho WN.aud $what 1 $dB
				./dectecho dtag_voices.au $what 1 $dB
				sox -r 8k -e signed -b16 -c1 --type raw  NE_ECout.pcm $what.$dB.dtag_voices.wav
				./dectecho G168_CSS_SingleTalk.aud $what 1 $dB
				sox -r 8k -e signed -b16 -c1 --type raw  NE_ECout.pcm $what.$dB.G168_CSS_SingletTalk.wav
			done
	done



