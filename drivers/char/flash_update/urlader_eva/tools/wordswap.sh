cat $1 |  \
        perl -e 'while (sysread(STDIN,$d,4)){print pack("N",unpack("V",$d));}'   | \
        perl -e 'while (sysread(STDIN,$d,2)){print pack("n",unpack("v",$d));}' \
        > $2
