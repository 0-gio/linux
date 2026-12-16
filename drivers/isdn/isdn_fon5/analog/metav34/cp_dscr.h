/*AZ. CP example for debugging*/
static unsigned short CP[39]={
    0x6058u, /*CPt, drn=22*/
    0xffffu, /*Alaw, speed capapbs: 4800...33600, Id=3*/
    0xaaaau, /*RMS- 3ambIka :)*/
    0xbd3du, /*a1=-0x3e, a2=0x3e*/
    0xc040u, /*b1=-0x40, b2=0x40*/
    0x1210u, /*mi0=0; mi1=1; mi2= 2; mi3=1;*/
    0x0003u, /*mi4=3; mi5=0; d/a..0*/

    0xfffeu,
    0xffefu,
    0xfeffu,
    0xffffu,
    0xffffu, /*constellation mask (Mi=125)*/
    0xffffu,
    0xffffu,
    0xffffu,

    0xaffau,
    0xffffu,
    0xfaffu,
    0xffffu, /*constellation mask (Mi=120)*/
    0xfffau,
    0xffffu,
    0xffffu,
    0xffffu,

    0xfff7u,
    0xffffu,
    0xffffu,
    0xffffu, /*constellation mask (Mi=127)*/
    0xffffu,
    0xffffu,
    0xffffu,
    0xffffu,

    0xfff1u,
    0xf81fu,
    0x2f4fu,
    0x2fffu, /*constellation mask (Mi=106)*/
    0xff8fu,
    0xffefu,
    0xffffu,
    0xffffu
  };
