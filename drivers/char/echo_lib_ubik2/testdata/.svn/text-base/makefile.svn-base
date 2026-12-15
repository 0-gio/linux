
CFLAGS = #-DOFFLINE_DEBUG

all:  	
	rm -f rxdtmf *.o	
	g++ -c  $(CFLAGS) -I ../    rxdtmf.cpp -o rxdtmf.o
	gcc -c  $(CFLAGS) -I ../ ../dtmf_decoder.c -o dtmf_decoder.o
	g++ dtmf_decoder.o rxdtmf.o -o rxdtmf
	./test.sh
	#./rxdtmf mario/TelefonicaDomo2.pcm
