#!/bin/sh

case $1 in
start)
        cd /dev
        for td in `ls kdsldptrace*` ; do 
            cat /dev/$td > /var/$td &
        done
;;
stop)
        killall cat
;;
tftp)
        cd /var
        for td in `ls kdsldptrace*` ; do 
            tftp -p -l /var/$td -r $td 192.168.178.252
        done
;;
esac


