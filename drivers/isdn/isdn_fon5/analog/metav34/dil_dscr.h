/*AZ. DIL descriptor example for debugging*/

unsigned short DIL_descriptor[18]={
    0x0009u, /*N=9*/
    0x1004u, /*Lsp= 5, Ltp= 17*/
    0x001au, /*sp= 11010*/
    0x46ebu,
    0x0001u, /*tp=1 0100 0110 1110 1011 */
    0x0400u, /*h2=4, h1=0*/    /* l2=30  l1=6  */
    0x0102u, /*h4=1, h3=2*/    /* l4=12  l3=18 */
    0x0300u, /*h6=3, h5=0*/    /* l6=24  l5=6  */
    0x0501u, /*h8=5, h7=1*/    /* l8=36  l7=12 */
    0x0201u, /*REF2=2,REF1=1*/
    0x0403u, /*REF4=4,REF3=3*/
    0x0605u, /*REF6=6,REF5=5*/
    0x0807u, /*REF8=8,REF7=7*/

    0x1905u, /*ts2= 25, ts1= 5*/
    0x3c25u, /*ts4= 60, ts3= 37*/
    0x5347u, /*ts6= 83, ts5= 71*/
    0x7f66u, /*ts8= 127, ts7= 102*/
    0x0010u  /*ts9= 16*/
  };
