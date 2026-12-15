datpath="."
#make

echo ------------------------- start all tests --------------
echo ------------------------- Q.23 go -------------------
for i in  go go_1 go_2; do
	echo  testing $i.aud
	./rxdtmf $datpath/$i.pcm > test_$i.txt 
        diff  $datpath/test_$i.ref test_$i.txt || echo FAIL ----------------------- Test Failed !
        diff  $datpath/test_$i.ref test_$i.txt && echo PASS
done


echo ------------------------- Telefon 1999 -------------------
for i in  bartoch ascom sinus euroset tarsis tarsisfrei; do
	echo  testing $i.aud
	./rxdtmf $datpath/telefon/$i.pcm > test_$i.txt 
        diff  $datpath/telefon/test_$i.ref test_$i.txt || echo FAIL ----------------------- Test Failed !
        diff  $datpath/telefon/test_$i.ref test_$i.txt && echo PASS
done

echo ------------------------- Mitschnitt Testfeld -------------------
for i in  mitschnitt_CP710_fehler  mitschnitt_CP710_fehler2 mitschnitt_CP710_alle_Ziffern mitschnitt_CP710_fehler_neu1; do
	echo  testing $i.pcm
	./rxdtmf $datpath/testfeld/$i.pcm > test_$i.txt 
        diff  $datpath/testfeld/test_$i.ref test_$i.txt || echo FAIL ----------------------- Test Failed !
        diff  $datpath/testfeld/test_$i.ref test_$i.txt && echo PASS
done

echo ------------------------- Mitschnitt Marios Zeug -------------------
for i in  TelefonicaDomo1 TelefonicaDomo2 Malden_DTMF_Length_200ms_1 Malden_DTMF_Length_200ms_2	; do
	echo  testing $i.pcm
	./rxdtmf $datpath/mario/$i.pcm > test_$i.txt 
        diff  $datpath/mario/test_$i.ref test_$i.txt || echo FAIL ----------------------- Test Failed !
        diff  $datpath/mario/test_$i.ref test_$i.txt && echo PASS
done

echo ------------------------- Q.23 nogo -------------------
for i in  nogo nogo1 nogo2; do
	echo  testing $i.aud
	./rxdtmf $datpath/$i.pcm > test_$i.txt 
        diff  $datpath/test_nothing.ref test_$i.txt || echo FAIL ----------------------- Test Failed !
        diff  $datpath/test_nothing.ref test_$i.txt && echo PASS
done

echo ------------------------- Talkoff Tests -------------------
for i in  miteltalkoff dtmf1 t79; do
	echo  testing $i.aud
	./rxdtmf $datpath/$i.pcm > test_$i.txt 
        diff  $datpath/test_nothing.ref test_$i.txt || echo FAIL ----------------------- Test Failed !
        diff  $datpath/test_nothing.ref test_$i.txt && echo PASS
done
echo ------------------------- End of all tests -------------------


