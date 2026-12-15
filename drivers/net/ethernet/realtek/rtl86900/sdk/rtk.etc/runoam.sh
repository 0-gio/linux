#!/bin/sh

exeCmd="eponoamd "
i=0
result=`flash get EPON_LLID_TBL.$i.macAddr | sed 's/macAddr=//g'`
if [ "$result" == "" ]
then
    macaddr=`flash get ELAN_MAC_ADDR | sed 's/ELAN_MAC_ADDR=//g'`
    exeCmd=$exeCmd" -mac "$i" "$macaddr" "
    i=$((i+1))
    result=`flash get EPON_LLID_TBL.$i.macAddr | sed 's/macAddr=//g'`
fi

while [ "$result" != "" ]
do
macaddr=`flash get EPON_LLID_TBL.$i.macAddr | sed 's/macAddr=//g'`
exeCmd=$exeCmd"-mac "$i" "$macaddr" "

i=$((i+1))
result=`flash get EPON_LLID_TBL.$i.macAddr | sed 's/macAddr=//g'`

result1=`echo $result | grep 'fail'`
if [ "$result1" != "" ]
then
    break
fi

done

$exeCmd &

