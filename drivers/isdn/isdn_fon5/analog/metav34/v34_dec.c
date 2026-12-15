/************************************************/
/*                  MetaModem                   */
/*    Copyright 1997,1998 MetaSoft, Co. Ltd.    */
/*             All rights reserved              */
/*                                              */
/* File: v34_decoder.c                          */
/* Protocol: v34                                */
/* Author: Yuri Ratsin                          */
/* Comment: v34 decoder implementation          */
/*                                              */
/************************************************/

#ifdef PRINT_OUT
  #include <stdio.h>
  #include <stdlib.h>
  #include <ctype.h>
  #include <math.h> 
#endif

#include "shellmap.h"
#include "v34_enc.h"
#include "v34_dec.h"
#include "scram.h"

extern st16tab const conv_enc16;
extern st32tab const conv_enc32;
extern st64tab const conv_enc64;

static symbol_4D const d4_zeroes = {{0,0},{0,0}};
static complex const complex_zeroes = {0,0};
static complex16 const complex16_zeroes= {0,0};

#if defined(SingleChannel)  
static TrellisEncoder stateNN;
static int b;
static int K;
static unsigned int M;
static int L;
static int SWP;
static int P;
static int AMP;
static int J;
static int q;
static int qmask;
static shell_map_ctx smc;
static int Pcount;
static HDFcount;
static BIP;
static BIPshift;
static int Kmask;
static pe PE[2];
static int pa;
/* want history of 32 2D points, or 16 4D points for viterbi decoder*/
/* yt's are input to viterbi decoder --> noise corrupted points     */
/*  assumed to have format 9:7 (7 fractional bits)                  */
/*static complex xt[4];                                             */
static complex xt[3];
/* u's are outputs of unprecoder --> transmitted constellation points*/
/*   are inputs to inverse MAP function                              */
static complex x[3];
/*  these are quantized points in the respective 2D coset (0,1,2,3)*/
/* with associated 2D squared errors                               */
/* may use arrays as per above                                     */
/* eight 4D squared branch errors for each of 8 4D subsets         */
/* indexed array for indexing from viterbi lookup table            */
static unsigned int b_err[M_SIZE];
/* the x and y coords of the points in the eight 4D subsets to which*/
/*   a sequence of 2D points has been sliced                        */
/*   indexed from 0 to 15 --> 8 points for 16 past 4D symbols       */
static symbol_4D br[16][M_SIZE];
/* viterbi trellis state table                                      */
/*   16 4D symbols deep, with 16 states each                        */
/*   each state has 4 entries: cum.path metric,prev.path pointer,x,y*/
/*   circularly addressed                                           */
static unsigned int vt_cpm[M_SIZE*2];
/*static unsigned int vt_ppp[16][32];*/
/*static unsigned int vt_pts[16][32];*/
static  vit_arr vt_a[16][M_SIZE*2];
static int n;
static int m;
static complex h[3];
static int zold;
static unsigned int v0;
static unsigned int qbits[8];
static unsigned int ibits[4];
static rings mjk;
static int vcurrent;
static int filterON;
static Scrambler Sc;
static unsigned state;
/*static unsigned v0_r;*/
static HDFcount_r;
static HDFbadflag;
static HDFbadcount;
static BIPshift_r;
#else
/*#define conv_enc ctx->_conv_enc*/
#define stateNN ctx->_stateNN
#define b ctx->_b
#define K ctx->_K
#define M ctx->_M
#define L ctx->_L
#define SWP ctx->_SWP
#define P ctx->_P
#define AMP ctx->_AMP
#define J ctx->_J
#define q ctx->_q
#define qmask ctx->_qmask
#define smc ctx->_smc
#define Pcount ctx->_Pcount
#define HDFcount ctx->_HDFcount
#define BIP ctx->_BIP
#define BIPshift ctx->_BIPshift
#define Kmask ctx->_Kmask
#define PE ctx->_PE
#define pa ctx->_pa
#define xt ctx->_xt
#define x ctx->_x
#define b_err ctx->_b_err
#define br ctx->_br
#define vt_cpm ctx->_vt_cpm
#define vt_a ctx->_vt_a
#define vt_v0 ctx->_vt_v0
#define n ctx->_n
#define m ctx->_m
#define h ctx->_h
#define zold ctx->_zold
#define v0 ctx->_v0
#define qbits ctx->_qbits
#define ibits ctx->_ibits
#define mjk ctx->_mjk
#define vcurrent ctx->_vcurrent
#define filterON ctx->_filterON
#define Sc       ctx->_Sc
#define state ctx->_state
/*#define v0_r ctx->_v0_r*/
#define HDFcount_r ctx->_HDFcount_r
#define HDFbadflag ctx->_HDFbadflag
#define HDFbadcount ctx->_HDFbadcount
#define BIPshift_r ctx->_BIPshift_r
#define c0_old ctx->_c0_old
#endif

/*
   conventions for v.34

   all constellation points lie on 2D lattice 2Z^2 + (1,1)

   the 2D lattice is partitioned into 4 subsets labeled 0,1,2,3

   0 -->  4Z^2 + (1,1)  (Wei's A)
   1 -->  4Z^2 + (1,3)  (Wei's C)
   2 -->  4Z^2 + (3,3)  (Wei's B)
   3 -->  4Z^2 + (3,1)  (Wei's D)

   the 4D lattice Z^4 is patitioned into 8 subsets which consist of
     pairs of pairs of 2D subsets.  these are labeled 0..7

   0 --> (0,0) + (2,2)
   1 --> (0,1) + (2,3)
   2 --> (0,2) + (2,0)
   3 --> (0,3) + (2,1)
   4 --> (1,1) + (3,3)
   5 --> (1,2) + (3,0)
   6 --> (1,3) + (3,1)
   7 --> (1,0) + (3,2)

   the 4D subset label consists of 3 bits, (Y2 Y1 Y0)
   (Y2 Y1), the inputs to the convolutional encoder, are found from a table
   Y0 is the previous output of the convolutional encoder
*/


static unsigned char const way8label[4][4]={
 {0, 5, 4, 1},
 {7, 2, 3, 6},
 {4, 1, 0, 5},
 {3, 6, 7, 2}
};

static short const invtab[23][23]={
{999,999,999,999,999,999,999,410,388,372,365,362,367,380,392,999,999,999,999,999,999,999,999},
{999,999,999,999,999,403,369,343,320,307,300,296,304,316,330,355,384,999,999,999,999,999,999},
{999,999,999,999,382,345,311,284,261,251,240,238,244,255,274,294,324,360,406,999,999,999,999},
{999,999,999,377,332,292,259,232,210,199,190,186,194,203,222,243,277,310,350,401,999,999,999},
{999,999,383,333,287,249,214,183,167,152,144,142,148,158,177,201,229,263,306,357,412,999,999},
{999,405,346,293,250,205,175,149,128,113,106,103,108,119,135,160,189,226,266,318,371,999,999},
{999,370,313,260,215,176,139,115, 94, 80, 73, 69, 75, 84,102,126,156,193,234,282,340,398,999},
{411,344,286,233,184,150,116, 89, 67, 52, 45, 43, 50, 60, 77, 98,131,165,206,257,314,375,999},
{389,321,262,211,169,130, 95, 68, 47, 33, 25, 22, 28, 39, 55, 79,110,146,185,236,290,349,999},
{374,309,252,200,153,114, 82, 53, 34, 19, 11,  9, 13, 24, 41, 64, 96,133,173,224,279,339,408},
{366,301,241,192,145,107, 74, 46, 27, 12,  3,  1,  6, 17, 35, 58, 87,123,164,216,269,329,396},
{364,297,239,188,143,105, 70, 44, 23, 10,  2,  0,  4, 15, 31, 54, 83,121,162,212,265,326,394},
{368,305,246,196,151,109, 76, 51, 29, 14,  7,  5,  8, 20, 37, 62, 92,125,170,218,273,335,400},
{381,317,256,204,159,120, 86, 61, 40, 26, 18, 16, 21, 30, 48, 71,100,137,181,228,281,347,414},
{393,334,276,223,178,136,104, 78, 57, 42, 36, 32, 38, 49, 65, 90,117,154,197,247,302,359,999},
{999,356,295,245,202,161,129, 99, 81, 66, 59, 56, 63, 72, 91,112,140,179,220,270,322,386,999},
{999,385,325,278,231,191,157,132,111, 97, 88, 85, 93,101,118,141,172,207,253,298,353,999,999},
{999,999,363,312,264,227,195,168,147,134,124,122,127,138,155,180,208,242,288,337,390,999,999},
{999,999,407,352,308,268,235,209,187,174,166,163,171,182,198,221,254,289,327,378,999,999,999},
{999,999,999,404,358,319,285,258,237,225,217,213,219,230,248,271,299,338,379,999,999,999,999},
{999,999,999,999,413,373,342,315,291,280,272,267,275,283,303,323,354,391,999,999,999,999,999},
{999,999,999,999,999,999,399,376,351,341,331,328,336,348,361,387,999,999,999,999,999,999,999},
{999,999,999,999,999,999,999,999,999,409,397,395,402,415,999,999,999,999,999,999,999,999,999}
};

#if V34_Enable16States
static int16 const states16[16][4]= {
{  0,  18, 100, 118},
{ 16,   2, 116, 102},
{ 32,  50,  68,  86},
{ 48,  34,  84,  70},
{ 64,  82,  36,  54},
{ 80,  66,  52,  38},
{ 96, 114,   4,  22},
{112,  98,  20,   6},
{ 73,  91,  45,  63},
{ 89,  75,  61,  47},
{105, 123,  13,  31},
{121, 107,  29,  15},
{  9,  27, 109, 127},
{ 25,  11, 125, 111},
{ 41,  59,  77,  95},
{ 57,  43,  93,  79}
};
#endif

#if V34_Enable32States
static int16 const states32[32][8]={
{ 0, 130,292,422, 72,202,364,494},
{32, 162,260,390,104,234,332,462},
{64, 194,356,486,  8,138,300,430},
{96, 226,324,454, 40,170,268,398},
{128,  2,420,294,200, 74,492,366},
{160, 34,388,262,232,106,460,334},
{192, 66,484,358,136, 10,428,302},
{224, 98,452,326,168, 42,396,270},
{256,386, 36,166,328,458,108,238},
{288,418,  4,134,360,490, 76,206},
{320,450,100,230,264,394, 44,174},
{352,482, 68,198,296,426, 12,142},
{384,258,164, 38,456,330,236,110},
{416,290,132,  6,488,362,204, 78},
{448,322,228,102,392,266,172, 46},
{480,354,196, 70,424,298,140, 14},
{17, 147,309,439, 89,219,381,511},
{49, 179,277,407,121,251,349,479},
{81, 211,373,503, 25,155,317,447},
{113,243,341,471, 57,187,285,415},
{145, 19,437,311,217, 91,509,383},
{177, 51,405,279,249,123,477,351},
{209, 83,501,375,153, 27,445,319},
{241,115,469,343,185, 59,413,287},
{273,403, 53,183,345,475,125,255},
{305,435, 21,151,377,507, 93,223},
{337,467,117,247,281,411, 61,191},
{369,499, 85,215,313,443, 29,159},
{401,275,181, 55,473,347,253,127},
{433,307,149, 23,505,379,221, 95},
{465,339,245,119,409,283,189, 63},
{497,371,213, 87,441,315,157, 31}
};
#endif

#if V34_Enable64States
static int16 const states64[64][16]={
{  0,1538, 68,1606,136,1674,204,1742,1168,658,1236,726,1048,538,1116,606},
{ 64,1602,  4,1542,200,1738,140,1678,1232,722,1172,662,1112,602,1052,542},
{ 33,1571,101,1639,169,1707,237,1775,1201,691,1269,759,1081,571,1149,639},
{ 97,1635, 37,1575,233,1771,173,1711,1265,755,1205,695,1145,635,1085,575},
{960,1474,772,1286,840,1354,908,1422,1872,338,1940,406,2008,474,1820,286},
{896,1410,836,1350,776,1290,972,1486,1808,274,2004,470,1944,410,1884,350},
{993,1507,805,1319,873,1387,941,1455,1905,371,1973,439,2041,507,1853,319},
{929,1443,869,1383,809,1323,1005,1519,1841,307,2037,503,1977,443,1917,383},
{1536,  2,1604, 70,1672,138,1740,206,656,1170,724,1238,536,1050,604,1118},
{1600, 66,1540,  6,1736,202,1676,142,720,1234,660,1174,600,1114,540,1054},
{1569, 35,1637,103,1705,171,1773,239,689,1203,757,1271,569,1083,637,1151},
{1633, 99,1573, 39,1769,235,1709,175,753,1267,693,1207,633,1147,573,1087},
{320,1858,388,1926,456,1994,268,1806,1488,978,1300,790,1368,858,1436,926},
{256,1794,452,1990,392,1930,332,1870,1424,914,1364,854,1304,794,1500,990},
{353,1891,421,1959,489,2027,301,1839,1521,1011,1333,823,1401,891,1469,959},
{289,1827,485,2023,425,1963,365,1903,1457,947,1397,887,1337,827,1533,1023},
{128,1666,196,1734,  8,1546, 76,1614,1040,530,1108,598,1176,666,1244,734},
{192,1730,132,1670, 72,1610, 12,1550,1104,594,1044,534,1240,730,1180,670},
{161,1699,229,1767, 41,1579,109,1647,1073,563,1141,631,1209,699,1277,767},
{225,1763,165,1703,105,1643, 45,1583,1137,627,1077,567,1273,763,1213,703},
{832,1346,900,1414,968,1482,780,1294,2000,466,1812,278,1880,346,1948,414},
{768,1282,964,1478,904,1418,844,1358,1936,402,1876,342,1816,282,2012,478},
{865,1379,933,1447,1001,1515,813,1327,2033,499,1845,311,1913,379,1981,447},
{801,1315,997,1511,937,1451,877,1391,1969,435,1909,375,1849,315,2045,511},
{1664,130,1732,198,1544, 10,1612, 78,528,1042,596,1110,664,1178,732,1246},
{1728,194,1668,134,1608, 74,1548, 14,592,1106,532,1046,728,1242,668,1182},
{1697,163,1765,231,1577, 43,1645,111,561,1075,629,1143,697,1211,765,1279},
{1761,227,1701,167,1641,107,1581, 47,625,1139,565,1079,761,1275,701,1215},
{448,1986,260,1798,328,1866,396,1934,1360,850,1428,918,1496,986,1308,798},
{384,1922,324,1862,264,1802,460,1998,1296,786,1492,982,1432,922,1372,862},
{481,2019,293,1831,361,1899,429,1967,1393,883,1461,951,1529,1019,1341,831},
{417,1955,357,1895,297,1835,493,2031,1329,819,1525,1015,1465,955,1405,895},
{1152,642,1220,710,1032,522,1100,590, 16,1554, 84,1622,152,1690,220,1758},
{1216,706,1156,646,1096,586,1036,526, 80,1618, 20,1558,216,1754,156,1694},
{1185,675,1253,743,1065,555,1133,623, 49,1587,117,1655,185,1723,253,1791},
{1249,739,1189,679,1129,619,1069,559,113,1651, 53,1591,249,1787,189,1727},
{1856,322,1924,390,1992,458,1804,270,976,1490,788,1302,856,1370,924,1438},
{1792,258,1988,454,1928,394,1868,334,912,1426,852,1366,792,1306,988,1502},
{1889,355,1957,423,2025,491,1837,303,1009,1523,821,1335,889,1403,957,1471},
{1825,291,2021,487,1961,427,1901,367,945,1459,885,1399,825,1339,1021,1535},
{640,1154,708,1222,520,1034,588,1102,1552, 18,1620, 86,1688,154,1756,222},
{704,1218,644,1158,584,1098,524,1038,1616, 82,1556, 22,1752,218,1692,158},
{673,1187,741,1255,553,1067,621,1135,1585, 51,1653,119,1721,187,1789,255},
{737,1251,677,1191,617,1131,557,1071,1649,115,1589, 55,1785,251,1725,191},
{1472,962,1284,774,1352,842,1420,910,336,1874,404,1942,472,2010,284,1822},
{1408,898,1348,838,1288,778,1484,974,272,1810,468,2006,408,1946,348,1886},
{1505,995,1317,807,1385,875,1453,943,369,1907,437,1975,505,2043,317,1855},
{1441,931,1381,871,1321,811,1517,1007,305,1843,501,2039,441,1979,381,1919},
{1024,514,1092,582,1160,650,1228,718,144,1682,212,1750, 24,1562, 92,1630},
{1088,578,1028,518,1224,714,1164,654,208,1746,148,1686, 88,1626, 28,1566},
{1057,547,1125,615,1193,683,1261,751,177,1715,245,1783, 57,1595,125,1663},
{1121,611,1061,551,1257,747,1197,687,241,1779,181,1719,121,1659, 61,1599},
{1984,450,1796,262,1864,330,1932,398,848,1362,916,1430,984,1498,796,1310},
{1920,386,1860,326,1800,266,1996,462,784,1298,980,1494,920,1434,860,1374},
{2017,483,1829,295,1897,363,1965,431,881,1395,949,1463,1017,1531,829,1343},
{1953,419,1893,359,1833,299,2029,495,817,1331,1013,1527,953,1467,893,1407},
{512,1026,580,1094,648,1162,716,1230,1680,146,1748,214,1560, 26,1628, 94},
{576,1090,516,1030,712,1226,652,1166,1744,210,1684,150,1624, 90,1564, 30},
{545,1059,613,1127,681,1195,749,1263,1713,179,1781,247,1593, 59,1661,127},
{609,1123,549,1063,745,1259,685,1199,1777,243,1717,183,1657,123,1597, 63},
{1344,834,1412,902,1480,970,1292,782,464,2002,276,1814,344,1882,412,1950},
{1280,770,1476,966,1416,906,1356,846,400,1938,340,1878,280,1818,476,2014},
{1377,867,1445,935,1513,1003,1325,815,497,2035,309,1847,377,1915,445,1983},
{1313,803,1509,999,1449,939,1389,879,433,1971,373,1911,313,1851,509,2047}
};
#endif

static unsigned const BitsPerI[20] = { 2,2,2,2, 3,2,2,2, 0,0,0,0, 3,3,3,2, 3,3,3,3 };

#define abs_dif(res) (((res)>0)?(res):(-res)) 
#define min4Dpath(fir,sec,er11,er12,er21,er22,er31,er32,er41,er42){\
  min=PE[0].Er[er11]+PE[1].Er[er12];fir=er11;sec=er12;\
  temp=PE[0].Er[er21]+PE[1].Er[er22];if(temp<min) {fir=er21;sec=er22;min=temp;}\
  temp=PE[0].Er[er31]+PE[1].Er[er32];if(temp<min) {fir=er31;sec=er32;min=temp;}\
  temp=PE[0].Er[er41]+PE[1].Er[er42];if(temp<min) {fir=er41;sec=er42;min=temp;}\
}
#define min4Dpath2(fir,sec,er11,er12,er21,er22){\
  min=PE[0].Er[er11]+PE[1].Er[er12];fir=er11;sec=er12;\
  temp=PE[0].Er[er21]+PE[1].Er[er22];if(temp<min) {fir=er21;sec=er22;min=temp;}\
}

#if V34_Enable64States
static int __fastcall Viterbi64(v34_decode_ctx_ptr ctx, int re, int im,int c0, symbol_4D *y) {
 int result=0;
 int minstate;
 int ytx, yty;
  ytx=re; yty=im;
  {
    /* quantize and calculate errors as abs(diffx) + abs(diffy) */
    pe *a=&PE[pa];
    int tx,ty,diffx,diffy;
    int vicx[8],vicy[8],erx[8],ery[8];
    int labelin,i;
    tx = ytx-128;ty=yty-128;
    vicx[0]=tx&(~0xFF); vicy[0]=ty&(~0xFF); /*vicx[0]=tx&0xFFFFFF00; vicy[0]=ty&0xFFFFFF00;*/
    diffx=tx-vicx[0];  diffy=ty-vicy[0];
    erx[0]=diffx;       ery[0]=diffy;
    vicx[1]=vicx[0]+256;vicy[1]=vicy[0];
    erx[1]=256-diffx;   ery[1]=diffy;   
    vicx[2]=vicx[0];    vicy[2]=vicy[0]+256;
    erx[2]=diffx;       ery[2]=256-diffy;
    vicx[3]=vicx[1];    vicy[3]=vicy[2];
    erx[3]=erx[1];      ery[3]=ery[2];

    if ((diffx+diffy)<=256) {
      vicx[5]=vicx[1]-512; vicy[5]=vicy[1];
      erx[5]=256+diffx;    ery[5]=diffy;
      vicx[6]=vicx[2];     vicy[6]=vicy[2]-512;
      erx[6]=diffx;        ery[6]=256+diffy;
    }else {
      vicx[5]=vicx[1];     vicy[5]=vicy[1]+512;
      erx[5]=256-diffx;    ery[5]=512-diffy;
      vicx[6]=vicx[2]+512; vicy[6]=vicy[2];
      erx[6]=512-diffx;    ery[6]=256-diffy;
    }/*if*/
    if (diffx>=diffy) {
      vicx[4]=vicx[0]+512; vicy[4]=vicy[0];
      erx[4]=512-diffx;    ery[4]=diffy;
      vicx[7]=vicx[3];     vicy[7]=vicy[3]-512;
      erx[7]=256-diffx;    ery[7]=256+diffy;
    }else {
      vicx[4]=vicx[0];     vicy[4]=vicy[0]+512;
      erx[4]=diffx;        ery[4]=512-diffy;
      vicx[7]=vicx[3]-512; vicy[7]=vicy[3];
      erx[7]=256+diffx;    ery[7]=256-diffy;
    }/*if*/
    for(i=0;i<8;i++) {
      int tempx= (vicx[i]>>8)&3;
      int tempy= (vicy[i]>>8)&3;
      labelin=way8label[tempx][tempy];
      a->Po[labelin].Re=(int16)vicx[i];a->Po[labelin].Im=(int16)vicy[i];
      a->Er[labelin]=erx[i]+ery[i];
    }/*for*/
  }
  pa^=1;
  if (!pa) {
    { /* calc_branch_errs */
      int fir,sec,min,temp,vcrnt;
      c0=(c0^c0_old)&1;
      vcrnt=vcurrent;
      /* 0 --> (0,0) + (4,4) */
      min4Dpath2(fir,sec,0,0,4,4);
      b_err[0] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][0].Fi = PE[0].Po[fir];
      br[vcrnt][0].Se = PE[1].Po[sec];
      /* 1 --> (0,1) + (4,5) */
      min4Dpath2(fir,sec,0,1,4,5,);
      b_err[1] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][1].Fi = PE[0].Po[fir];
      br[vcrnt][1].Se = PE[1].Po[sec];
      /* 2 --> (0,2) + (4,6) */
      min4Dpath2(fir,sec,0,2,4,6);
      b_err[2] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][2].Fi = PE[0].Po[fir];
      br[vcrnt][2].Se = PE[1].Po[sec];
      /* 3 --> (0,3) + (4,7) */
      min4Dpath2(fir,sec,0,3,4,7);
      b_err[3] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][3].Fi = PE[0].Po[fir];
      br[vcrnt][3].Se = PE[1].Po[sec];
      /* 4 --> (1,1) + (5,5) */
      min4Dpath2(fir,sec,1,1,5,5);
      b_err[4] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][4].Fi = PE[0].Po[fir];
      br[vcrnt][4].Se = PE[1].Po[sec];
      /* 5 --> (1,2) + (5,6) */
      min4Dpath2(fir,sec,1,2,5,6);
      b_err[5] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][5].Fi = PE[0].Po[fir];
      br[vcrnt][5].Se = PE[1].Po[sec];
      /* 6 --> (1,3) + (5,7) */
      min4Dpath2(fir,sec,1,3,5,7);
      b_err[6] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][6].Fi = PE[0].Po[fir];
      br[vcrnt][6].Se = PE[1].Po[sec];
      /* 7 --> (1,0) + (5,4) */
      min4Dpath2(fir,sec,1,0,5,4);
      b_err[7] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][7].Fi = PE[0].Po[fir];
      br[vcrnt][7].Se = PE[1].Po[sec];
      /* 8  --> (2,2) + (6,6) */
      min4Dpath2(fir,sec,2,2,6,6);
      b_err[8] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][8].Fi = PE[0].Po[fir];
      br[vcrnt][8].Se = PE[1].Po[sec];
      /* 9  --> (2,3) + (6,7) */
      min4Dpath2(fir,sec,2,3,6,7);
      b_err[9] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][9].Fi = PE[0].Po[fir];
      br[vcrnt][9].Se = PE[1].Po[sec];
      /* 10  --> (2,0) + (6,4) */
      min4Dpath2(fir,sec,2,0,6,4);
      b_err[10] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][10].Fi = PE[0].Po[fir];
      br[vcrnt][10].Se = PE[1].Po[sec];
      /* 11  --> (2,1) + (6,5) */
      min4Dpath2(fir,sec,2,1,6,5);
      b_err[11] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][11].Fi = PE[0].Po[fir];
      br[vcrnt][11].Se = PE[1].Po[sec];
      /* 12  --> (3,3) + (7,7) */
      min4Dpath2(fir,sec,3,3,7,7);
      b_err[12] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][12].Fi = PE[0].Po[fir];
      br[vcrnt][12].Se = PE[1].Po[sec];
      /* 13  --> (3,0) + (7,4) */
      min4Dpath2(fir,sec,3,0,7,4);
      b_err[13] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][13].Fi = PE[0].Po[fir];
      br[vcrnt][13].Se = PE[1].Po[sec];
      /* 14  --> (3,1) + (7,5) */
      min4Dpath2(fir,sec,3,1,7,5);
      b_err[14] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][14].Fi = PE[0].Po[fir];
      br[vcrnt][14].Se = PE[1].Po[sec];
      /* 15  --> (3,2) + (7,6) */
      min4Dpath2(fir,sec,3,2,7,6);
      b_err[15] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][15].Fi = PE[0].Po[fir];
      br[vcrnt][15].Se = PE[1].Po[sec];

      /* 16 --> (4,0) + (0,4) */
      min4Dpath2(fir,sec,4,0,0,4);
      b_err[16] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][16].Fi = PE[0].Po[fir];
      br[vcrnt][16].Se = PE[1].Po[sec];
      /* 17 --> (4,1) + (0,5) */
      min4Dpath2(fir,sec,4,1,0,5,);
      b_err[17] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][17].Fi = PE[0].Po[fir];
      br[vcrnt][17].Se = PE[1].Po[sec];
      /* 18 --> (4,2) + (0,6) */
      min4Dpath2(fir,sec,4,2,0,6);
      b_err[18] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][18].Fi = PE[0].Po[fir];
      br[vcrnt][18].Se = PE[1].Po[sec];
      /* 19 --> (4,3) + (0,7) */
      min4Dpath2(fir,sec,4,3,0,7);
      b_err[19] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][19].Fi = PE[0].Po[fir];
      br[vcrnt][19].Se = PE[1].Po[sec];
      /* 20 --> (5,1) + (1,5) */
      min4Dpath2(fir,sec,5,1,1,5);
      b_err[20] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][20].Fi = PE[0].Po[fir];
      br[vcrnt][20].Se = PE[1].Po[sec];
      /* 21 --> (5,2) + (1,6) */
      min4Dpath2(fir,sec,5,2,1,6);
      b_err[21] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][21].Fi = PE[0].Po[fir];
      br[vcrnt][21].Se = PE[1].Po[sec];
      /* 22 --> (5,3) + (1,7) */
      min4Dpath2(fir,sec,5,3,1,7);
      b_err[22] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][22].Fi = PE[0].Po[fir];
      br[vcrnt][22].Se = PE[1].Po[sec];
      /* 23 --> (5,0) + (1,4) */
      min4Dpath2(fir,sec,5,0,1,4);
      b_err[23] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][23].Fi = PE[0].Po[fir];
      br[vcrnt][23].Se = PE[1].Po[sec];
      /* 24  --> (6,2) + (2,6) */
      min4Dpath2(fir,sec,6,2,2,6);
      b_err[24] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][24].Fi = PE[0].Po[fir];
      br[vcrnt][24].Se = PE[1].Po[sec];
      /* 25  --> (6,3) + (2,7) */
      min4Dpath2(fir,sec,6,3,2,7);
      b_err[25] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][25].Fi = PE[0].Po[fir];
      br[vcrnt][25].Se = PE[1].Po[sec];
      /* 26  --> (6,0) + (2,4) */
      min4Dpath2(fir,sec,6,0,2,4);
      b_err[26] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][26].Fi = PE[0].Po[fir];
      br[vcrnt][26].Se = PE[1].Po[sec];
      /* 27  --> (6,1) + (2,5) */
      min4Dpath2(fir,sec,6,1,2,5);
      b_err[27] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][27].Fi = PE[0].Po[fir];
      br[vcrnt][27].Se = PE[1].Po[sec];
      /* 28  --> (7,3) + (3,7) */
      min4Dpath2(fir,sec,7,3,3,7);
      b_err[28] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][28].Fi = PE[0].Po[fir];
      br[vcrnt][28].Se = PE[1].Po[sec];
      /* 29  --> (7,0) + (3,4) */
      min4Dpath2(fir,sec,7,0,3,4);
      b_err[29] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][29].Fi = PE[0].Po[fir];
      br[vcrnt][29].Se = PE[1].Po[sec];
      /* 30  --> (7,1) + (3,5) */
      min4Dpath2(fir,sec,7,1,3,5);
      b_err[30] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][30].Fi = PE[0].Po[fir];
      br[vcrnt][30].Se = PE[1].Po[sec];
      /* 31  --> (7,2) + (3,6) */
      min4Dpath2(fir,sec,7,2,3,6);
      b_err[31] = min;/*PE[0].Er[fir]+PE[1].Er[sec];*/
      br[vcrnt][31].Fi = PE[0].Po[fir];
      br[vcrnt][31].Se = PE[1].Po[sec];
    }

    { /*update_path_metrics*/
      int curr_min_metric = 0x7FFF/*0x7FFFFFFF*/;
      int i,vcur=vcurrent;
      int cpm[64];
      for(i=0;i<64;i++)
       cpm[i]=vt_cpm[i];
      v0=0;
      /*if (!(--HDFcount)) {*/
      if (--HDFcount<=0) {
        HDFcount=2*P;
        v0=(BIP>>BIPshift)&1;
        if (BIPshift) BIPshift--; else BIPshift=(2*J-1);
      }/*if*/
      if (v0||c0) {
        for (i=0; i<64; i++) {
          int16 const *sti= states64[i];
          int s=sti[0];
          int prevstate=s>>5;
          int branch=(s&0x1F)^v0^c0;
          int minmetric = cpm[prevstate]+b_err[branch];
          unsigned int j, minst=prevstate, minb=branch;
          /* loop through each possible branch from prev state */
          for (j=1; j<16; j++) {
            int metric;
            s=sti[j];
            prevstate=s>>5;
            branch=(s&0x1F)^v0^c0;
            metric=cpm[prevstate]+b_err[branch];
            if(metric < minmetric) {
              minmetric = metric;
              minst = prevstate;
              minb = branch;
            }/*if*/
          }/*for*/
          vt_cpm[i] = minmetric;
          vt_a[vcur][i].vt_ppp = (card16)minst;
          vt_a[vcur][i].vt_pts = (card16)minb;
          if (minmetric < curr_min_metric) {
            curr_min_metric = minmetric;
            minstate = i;
          }/*if*/
        }/*for*/
      }else {
        for(i=0; i<64; i++) {
          int16 const *sti= states64[i];
          int s=sti[0];
          int prevstate=s>>5;
          int branch=(s&0x1F);
          int minmetric = cpm[prevstate]+b_err[branch];
          unsigned int j, minst=prevstate, minb=branch;
          int metric;
          /* loop through each possible branch from prev state */
          j=1;
          do {
            s=sti[j]; prevstate=s>>5;branch=(s&0x1F);
            metric=cpm[prevstate]+b_err[branch];
            if (metric < minmetric) {
              minmetric = metric; minst = prevstate; minb = branch;
            }
            s=sti[j+1]; prevstate=s>>5;branch=(s&0x1F);
            metric=cpm[prevstate]+b_err[branch];
            if (metric < minmetric) {
              minmetric = metric; minst = prevstate; minb = branch;
            }
            j+=2;
          } while(j<15);
          s=sti[15]; prevstate=s>>5;branch=(s&0x1F);
          metric=cpm[prevstate]+b_err[branch];
          if (metric < minmetric) {
              minmetric = metric; minst = prevstate; minb = branch;
          }
          vt_cpm[i] = minmetric;
          vt_a[vcur][i].vt_ppp = (card16)minst;
          vt_a[vcur][i].vt_pts = (card16)minb;
          if (minmetric < curr_min_metric) {
            curr_min_metric = minmetric; minstate = i;
          }/*if*/
        }/*for*/
      }/*if*/
      
      for (i=0; i < 64; i++) vt_cpm[i] -= curr_min_metric;
/*    for (i=0; i < 64; i++) vt_cpm[i]-= (vt_cpm[i]>>8);*/
    }

    if (n>=15) {
      int branch,vcur=vcurrent;
      {/*trace back*/
        int i, nextstate, lastbaud, v0_r;
        nextstate = minstate;
        for (i=0; i<15; i++)  nextstate = vt_a[(vcur-i)&0xF][nextstate].vt_ppp;
        branch = vt_a[(vcur-15)&0xF][nextstate].vt_pts;
        v0_r=0;
        /*if (!(--HDFcount_r)) {*/
        if (--HDFcount_r <= 0) {
          if (HDFbadflag) { HDFbadcount++; HDFbadflag= 0; }
          HDFcount_r=2*P;
          v0_r=(BIP>>BIPshift_r)&1;
          if (BIPshift_r) {
            BIPshift_r--; 
          }else {
            BIPshift_r=(2*J-1);
            result=HDFbadcount+1;
            HDFbadcount=0;
          }/*if*/
        }/*if*/
        i=((c0_old&0x8000)>>15u);/* 100.0000.0000.0000 extract c0 bit 15 step back */
        if ((state^branch^v0_r^i)&1) HDFbadflag=1;
        state = nextstate;
        lastbaud = (vcur-15)&0xF;
        *y=br[lastbaud][branch]; /* 4d assign*/
        y->Fi.Re+=128;y->Fi.Im+=128;
        y->Se.Re+=128;y->Se.Im+=128;
      }
    }/*if*/
   c0_old&= 0xfffe;/*1111.1111.1111.1110*/
   c0_old|= c0;/*set c0 bit for current 4D point*/
   c0_old<<= 1;/*shift right for the next step*/
  }
  else c0_old|= c0;/*set c0 bit for first 2Dpoint */
  return(result);
}/*Viterbi64*/
#endif

#if V34_Enable32States
static int __fastcall Viterbi32(v34_decode_ctx_ptr ctx, int re, int im,int c0, symbol_4D *y ) {
 int result=0;
 int  minstate;
 int ytx, yty;
  ytx=re; yty=im;
  {
    /* quantize and calculate errors as abs(diffx) + abs(diffy) */
    pe *a=&PE[pa];
    int tx,ty,diffx,diffy;
    int vicx[8],vicy[8],erx[8],ery[8];
    int labelin,i;
    tx = ytx-128;ty=yty-128;
    vicx[0]=tx&(~0xFF); vicy[0]=ty&(~0xFF);
    diffx=tx-vicx[0];  diffy=ty-vicy[0];
    erx[0]=diffx;       ery[0]=diffy;
    vicx[1]=vicx[0]+256;vicy[1]=vicy[0];
    erx[1]=256-diffx;   ery[1]=diffy;   
    vicx[2]=vicx[0];    vicy[2]=vicy[0]+256;
    erx[2]=diffx;       ery[2]=256-diffy;
    vicx[3]=vicx[1];    vicy[3]=vicy[2];
    erx[3]=erx[1];      ery[3]=ery[2];

    if ((diffx+diffy)<=256) {
      vicx[5]=vicx[1]-512; vicy[5]=vicy[1];
      erx[5]=256+diffx;    ery[5]=diffy;
      vicx[6]=vicx[2];     vicy[6]=vicy[2]-512;
      erx[6]=diffx;        ery[6]=256+diffy;
    }else {
      vicx[5]=vicx[1];     vicy[5]=vicy[1]+512;
      erx[5]=256-diffx;    ery[5]=512-diffy;
      vicx[6]=vicx[2]+512; vicy[6]=vicy[2];
      erx[6]=512-diffx;    ery[6]=256-diffy;
    }/*if*/
    if (diffx>=diffy) {
      vicx[4]=vicx[0]+512; vicy[4]=vicy[0];
      erx[4]=512-diffx;    ery[4]=diffy;
      vicx[7]=vicx[3];     vicy[7]=vicy[3]-512;
      erx[7]=256-diffx;    ery[7]=256+diffy;
    }else {
      vicx[4]=vicx[0];     vicy[4]=vicy[0]+512;
      erx[4]=diffx;        ery[4]=512-diffy;
      vicx[7]=vicx[3]-512; vicy[7]=vicy[3];
      erx[7]=256+diffx;    ery[7]=256-diffy;
    }/*if*/
    for (i=0;i<8;i++) {
      int tempx=(vicx[i]>>8)&3;
      int tempy=(vicy[i]>>8)&3;
      labelin=way8label[tempx][tempy];
      a->Po[labelin].Re=(int16)vicx[i];a->Po[labelin].Im=(int16)vicy[i];
      a->Er[labelin]=erx[i]+ery[i];
    }/*for*/
  }

  pa^=1;
  if (!pa) {
    c0=(c0^c0_old)&1;
    { /* calc_branch_errs */
      int fir,sec,min,temp,vcrnt;
      vcrnt=vcurrent;
      /* 0 --> (0,0) + (2,2) + (4,4) + (6,6) */
      min4Dpath(fir,sec,0,0,2,2,4,4,6,6);
      b_err[0] = min;
      br[vcrnt][0].Fi = PE[0].Po[fir];
      br[vcrnt][0].Se = PE[1].Po[sec];
      /* 1 --> (0,1) + (2,3) + (4,5) + (6,7) */
      min4Dpath(fir,sec,0,1,2,3,4,5,6,7);
      b_err[1] = min;
      br[vcrnt][1].Fi = PE[0].Po[fir];
      br[vcrnt][1].Se = PE[1].Po[sec];
      /* 2 --> (0,2) + (2,0) + (4,6) + (6,4) */
      min4Dpath(fir,sec,0,2,2,0,4,6,6,4);
      b_err[2] = min;
      br[vcrnt][2].Fi = PE[0].Po[fir];
      br[vcrnt][2].Se = PE[1].Po[sec];
      /* 3 --> (0,3) + (2,1) + (4,7) + (6,5) */
      min4Dpath(fir,sec,0,3,2,1,4,7,6,5);
      b_err[3] = min;
      br[vcrnt][3].Fi = PE[0].Po[fir];
      br[vcrnt][3].Se = PE[1].Po[sec];
      /* 4 --> (1,1) + (3,3) + (5,5) + (7,7) */
      min4Dpath(fir,sec,1,1,3,3,5,5,7,7);
      b_err[4] = min;
      br[vcrnt][4].Fi = PE[0].Po[fir];
      br[vcrnt][4].Se = PE[1].Po[sec];
      /* 5 --> (1,2) + (3,0) + (5,6) + (7,4) */
      min4Dpath(fir,sec,1,2,3,0,5,6,7,4);
      b_err[5] = min;
      br[vcrnt][5].Fi = PE[0].Po[fir];
      br[vcrnt][5].Se = PE[1].Po[sec];
      /* 6 --> (1,3) + (3,1) + (5,7) + (7,5) */
      min4Dpath(fir,sec,1,3,3,1,5,7,7,5);
      b_err[6] = min;
      br[vcrnt][6].Fi = PE[0].Po[fir];
      br[vcrnt][6].Se = PE[1].Po[sec];
      /* 7 --> (1,0) + (3,2) + (5,4) + (7,6) */
      min4Dpath(fir,sec,1,0,3,2,5,4,7,6);
      b_err[7] = min;
      br[vcrnt][7].Fi = PE[0].Po[fir];
      br[vcrnt][7].Se = PE[1].Po[sec];
      /* 8  --> (4,0) + (6,2) + (0,4) + (2,6) */
      min4Dpath(fir,sec,4,0,6,2,0,4,2,6);
      b_err[8] = min;
      br[vcrnt][8].Fi = PE[0].Po[fir];
      br[vcrnt][8].Se = PE[1].Po[sec];
      /* 9  --> (4,1) + (6,3) + (0,5) + (2,7) */
      min4Dpath(fir,sec,4,1,6,3,0,5,2,7);
      b_err[9] = min;
      br[vcrnt][9].Fi = PE[0].Po[fir];
      br[vcrnt][9].Se = PE[1].Po[sec];
      /* 10  --> (4,2) + (6,0) + (0,6) + (2,4) */
      min4Dpath(fir,sec,4,2,6,0,0,6,2,4);
      b_err[10] = min;
      br[vcrnt][10].Fi = PE[0].Po[fir];
      br[vcrnt][10].Se = PE[1].Po[sec];
      /* 11  --> (4,3) + (6,1) + (0,7) + (2,5) */
      min4Dpath(fir,sec,4,3,6,1,0,7,2,5);
      b_err[11] = min;
      br[vcrnt][11].Fi = PE[0].Po[fir];
      br[vcrnt][11].Se = PE[1].Po[sec];
      /* 12  --> (1,5) + (3,7) + (5,1) + (7,3) */
      min4Dpath(fir,sec,1,5,3,7,5,1,7,3);
      b_err[12] = min;
      br[vcrnt][12].Fi = PE[0].Po[fir];
      br[vcrnt][12].Se = PE[1].Po[sec];
      /* 13  --> (5,2) + (7,0) + (1,6) + (3,4) */
      min4Dpath(fir,sec,5,2,7,0,1,6,3,4);
      b_err[13] = min;
      br[vcrnt][13].Fi = PE[0].Po[fir];
      br[vcrnt][13].Se = PE[1].Po[sec];
      /* 14  --> (5,3) + (7,1) + (1,7) + (3,5) */
      min4Dpath(fir,sec,5,3,7,1,1,7,3,5);
      b_err[14] = min;
      br[vcrnt][14].Fi = PE[0].Po[fir];
      br[vcrnt][14].Se = PE[1].Po[sec];
      /* 15  --> (5,0) + (7,2) + (1,4) + (3,6) */
      min4Dpath(fir,sec,5,0,7,2,1,4,3,6);
      b_err[15] = min;
      br[vcrnt][15].Fi = PE[0].Po[fir];
      br[vcrnt][15].Se = PE[1].Po[sec];
    }

    { /*update_path_metrics*/
      int curr_min_metric = 0x7FFF/*0x7FFFFFFF*/;
      int i,vcurr=vcurrent;
      int cpm[32];
      for(i=0;i<32;i++) cpm[i]=vt_cpm[i];
      v0=0;
      /*if (!(--HDFcount)) {*/
      if (--HDFcount <= 0) {
        HDFcount=2*P;
        v0=(BIP>>BIPshift)&1;
        if (BIPshift) BIPshift--; else BIPshift=(2*J-1);
      }/*if*/
      if (v0||c0) {
        for (i=0; i<32; i++) {
          int16 const *sti= states32[i];
          int s=sti[0];
          int prevstate=s>>4;
          int branch=(s&0xF)^v0^c0;
          int minmetric =cpm[prevstate]+b_err[branch];
          unsigned j, minst=prevstate,minb=branch;
          /* loop through each possible branch from prev state */
          for (j=1; j<8; j++) {
            int metric;
            s=*(sti+j); prevstate=s>>4;
            branch=(s&0xF)^v0^c0;
            metric=cpm[prevstate]+b_err[branch];
            if (metric < minmetric) {
              minmetric = metric; minst = prevstate; minb = branch;
            }/*if*/
          }/*for*/
          vt_cpm[i] = minmetric;
          vt_a[vcurr][i].vt_ppp = (card16)minst;
          vt_a[vcurr][i].vt_pts = (card16)minb;
          if (minmetric < curr_min_metric) {
            curr_min_metric = minmetric;  minstate = i;
          }/*if*/
        }/*for*/
      }else {
        for (i=0; i<32; i++) {
          int16 const *sti= states32[i];
          int s=sti[0];
          int prevstate=s>>4;
          int branch=(s&0xF);
          int minmetric =cpm[prevstate]+b_err[branch];
          unsigned j, minst=prevstate,minb=branch;
          int metric;
          /* loop through each possible branch from prev state */
          j=1;
          do {
            s=*(sti+j); prevstate=s>>4;
            branch=(s&0xF); metric=cpm[prevstate]+b_err[branch];
            if (metric < minmetric) {
              minmetric = metric; minst = prevstate; minb = branch;
            }
            s=*(sti+j+1); prevstate=s>>4;
            branch=(s&0xF); metric=cpm[prevstate]+b_err[branch];
            if (metric < minmetric) {
              minmetric = metric; minst = prevstate; minb = branch;
            }
            j+=2;
          } while(j<7);
          s=*(sti+7); prevstate=s>>4;
          branch=(s&0xF); metric=cpm[prevstate]+b_err[branch];
          if (metric < minmetric) {
            minmetric = metric; minst = prevstate; minb = branch;
          }
          vt_cpm[i] = minmetric;
          vt_a[vcurr][i].vt_ppp = (card16)minst;
          vt_a[vcurr][i].vt_pts = (card16)minb;
          if (minmetric < curr_min_metric) {
            curr_min_metric = minmetric; minstate = i;
          }/*if*/
        }/*for*/
      }/*if*/

      for (i=0; i<32; i++) vt_cpm[i]-= curr_min_metric;
    }

    if (n>=15) {
      int branch;
      {/*trace back*/
        int i, nextstate, lastbaud, v0_r;
        nextstate = minstate;
        for(i=0; i<15; i++) nextstate= vt_a[(vcurrent-i)&0xF][nextstate].vt_ppp;
        branch = vt_a[(vcurrent-15)&0xF][nextstate].vt_pts;
        v0_r=0;
        /*if (!(--HDFcount_r)) {*/
        if (--HDFcount_r <= 0) {
          if (HDFbadflag) { HDFbadcount++; HDFbadflag=0; }
          HDFcount_r=2*P;
          v0_r=(BIP>>BIPshift_r)&1;
          if (BIPshift_r) {
            BIPshift_r--; 
          }else {
            BIPshift_r=(2*J-1);
            result=HDFbadcount+1;
            HDFbadcount=0;
          }/*if*/
        }/*if*/
        i=((c0_old&0x8000)>>15u);/* 100.0000.0000.0000 extract c0 bit 15 step back */
        if ((state^branch^v0_r^i)&1) HDFbadflag=1;
        state= nextstate;
        lastbaud= (vcurrent-15)&0xF;
        *y=br[lastbaud][branch]; /* 4d assign*/
        y->Fi.Re+=128;y->Fi.Im+=128;
        y->Se.Re+=128;y->Se.Im+=128;
      }
    }/*if*/
   c0_old&= 0xfffe;/*1111.1111.1111.1110*/
   c0_old|= c0;/*set c0 bit for current 4D point*/
   c0_old<<= 1;/*shift right for the next step*/
  }
  else c0_old|= c0;/*set c0 bit for first 2Dpoint */
  return(result);
}/*Viterbi32*/
#endif

#if V34_Enable16States
#define sum_err(x,y) (unsigned)((x)+(y))

static int __fastcall Viterbi16(v34_decode_ctx_ptr ctx, int re, int im, int c0,symbol_4D *y ) {
 int result=0;
 int minstate= 0;
 int ytx, yty;

  ytx=re; yty=im;

  { /*quantize 4 and calculate errors as abs(diffx) + abs(diffy)*/
    pe *a=&PE[pa];
    int tx,ty, diffx,diffy;
    /*subtract 1 for subset 0*/
    tx= ytx-128;
    /* round to nearest multiple of 4 , still 9:7 */
    tx= ((tx<0)?(tx+(1<<(9-1))):(tx+((1<<(9-1))-1)));
    /*tx&= 0xFFFFFE00; tx+= 128;*/
    tx= tx&(~0x1FF);tx+= 128;
    ty= yty-128;
    ty= ((ty<0)?(ty+(1<<(9-1))):(ty+((1<<(9-1))-1)));
    /*ty&= 0xFFFFFE00; ty+= 128;*/
    ty= ty&(~0x1FF);ty+= 128;
    /* calculating 0 subset done, figure out rest as offset from 0 */
    diffx = ytx-tx;
    /*  tx >>=7; */
    diffy = yty-ty;
    /*  ty >>=7; */
    /* know these already */
    a->Po[0].Re= a->Po[1].Re= (int16)tx;
    a->Po[0].Im= a->Po[3].Im= (int16)ty;
    if (diffx<0) {
      a->Er[0]= a->Er[1]= -diffx;
      a->Er[2]= a->Er[3]= 256+diffx;
      a->Po[2].Re = (int16)(tx-256);
      a->Po[3].Re = (int16)(tx-256);
    }else {
      a->Er[0]= a->Er[1]= diffx;
      a->Er[2]= a->Er[3]= 256-diffx;
      a->Po[2].Re= (int16)(tx+256);
      a->Po[3].Re= (int16)(tx+256);
    }/*if*/
    if (diffy<0) {
      a->Er[0]-= diffy;
      a->Er[3]-= diffy;
      a->Er[1]+= (256+diffy);
      a->Er[2]+= (256+diffy);
      a->Po[1].Im= (int16)(ty-256);
      a->Po[2].Im= (int16)(ty-256);
    }else {
      a->Er[0]+= diffy;
      a->Er[3]+= diffy;
      a->Er[1]+= (256-diffy);
      a->Er[2]+= (256-diffy);
      a->Po[1].Im= (int16)(ty+256);
      a->Po[2].Im= (int16)(ty+256);
    }/*if*/
  }

  pa^=1;
  if (!pa) {
    { unsigned erra, errb;
      /* calc_branch_errs */
      /* 0 --> (0,0) + (2,2) */
      /* 1 --> (0,1) + (2,3) */
      /* 2 --> (0,2) + (2,0) */
      /* 3 --> (0,3) + (2,1) */
      /* 4 --> (1,1) + (3,3) */
      /* 5 --> (1,2) + (3,0) */
      /* 6 --> (1,3) + (3,1) */
      /* 7 --> (1,0) + (3,2) */
      c0=(c0^(int)c0_old)&1;

      /* 0 --> (0,0) + (2,2) */
      erra= sum_err(PE[0].Er[0],PE[1].Er[0]);
      errb= sum_err(PE[0].Er[2],PE[1].Er[2]);
      if (erra < errb) { b_err[0]= erra;
        br[vcurrent][0].Fi = PE[0].Po[0];
        br[vcurrent][0].Se = PE[1].Po[0];
      }else { b_err[0]= errb;
        br[vcurrent][0].Fi = PE[0].Po[2];
        br[vcurrent][0].Se = PE[1].Po[2];
      }/*if*/
      /* 1 --> (0,1) + (2,3) */
      erra= sum_err(PE[0].Er[0],PE[1].Er[1]);
      errb= sum_err(PE[0].Er[2],PE[1].Er[3]);
      if (erra < errb) { b_err[1]= erra;
        br[vcurrent][1].Fi = PE[0].Po[0];
        br[vcurrent][1].Se = PE[1].Po[1];
      }else { b_err[1]= errb;
        br[vcurrent][1].Fi = PE[0].Po[2];
        br[vcurrent][1].Se = PE[1].Po[3];
      }/*if*/
      /* 2 --> (0,2) + (2,0) */
      erra= sum_err(PE[0].Er[0],PE[1].Er[2]);
      errb= sum_err(PE[0].Er[2],PE[1].Er[0]);
      if (erra < errb) { b_err[2]= erra;
        br[vcurrent][2].Fi = PE[0].Po[0];
        br[vcurrent][2].Se = PE[1].Po[2];
      }else { b_err[2]= errb;
        br[vcurrent][2].Fi = PE[0].Po[2];
        br[vcurrent][2].Se = PE[1].Po[0];
      }/*if*/
      /* 3 --> (0,3) + (2,1) */
      erra= sum_err(PE[0].Er[0],PE[1].Er[3]);
      errb= sum_err(PE[0].Er[2],PE[1].Er[1]);
      if (erra < errb) { b_err[3]= erra;
        br[vcurrent][3].Fi = PE[0].Po[0];
        br[vcurrent][3].Se = PE[1].Po[3];
      }else { b_err[3]= errb;
        br[vcurrent][3].Fi = PE[0].Po[2];
        br[vcurrent][3].Se = PE[1].Po[1];
      }/*if*/
      /* 4 --> (1,1) + (3,3) */
      erra= sum_err(PE[0].Er[1],PE[1].Er[1]);
      errb= sum_err(PE[0].Er[3],PE[1].Er[3]);
      if (erra < errb) { b_err[4]= erra;
        br[vcurrent][4].Fi = PE[0].Po[1];
        br[vcurrent][4].Se = PE[1].Po[1];
      }else { b_err[4]= errb;
        br[vcurrent][4].Fi = PE[0].Po[3];
        br[vcurrent][4].Se = PE[1].Po[3];
      }/*if*/
      /* 5 --> (1,2) + (3,0) */
      erra= sum_err(PE[0].Er[1],PE[1].Er[2]);
      errb= sum_err(PE[0].Er[3],PE[1].Er[0]);
      if (erra < errb) { b_err[5]= erra;
        br[vcurrent][5].Fi = PE[0].Po[1];
        br[vcurrent][5].Se = PE[1].Po[2];
      }else { b_err[5]= errb;
        br[vcurrent][5].Fi = PE[0].Po[3];
        br[vcurrent][5].Se = PE[1].Po[0];
      }/*if*/
      /* 6 --> (1,3) + (3,1) */
      erra= sum_err(PE[0].Er[1],PE[1].Er[3]);
      errb= sum_err(PE[0].Er[3],PE[1].Er[1]);
      if (erra < errb) { b_err[6]= erra;
        br[vcurrent][6].Fi = PE[0].Po[1];
        br[vcurrent][6].Se = PE[1].Po[3];
      }else { b_err[6]= errb;
        br[vcurrent][6].Fi = PE[0].Po[3];
        br[vcurrent][6].Se = PE[1].Po[1];
      }/*if*/
      /* 7 --> (1,0) + (3,2) */
      erra= sum_err(PE[0].Er[1],PE[1].Er[0]);
      errb= sum_err(PE[0].Er[3],PE[1].Er[2]);
      if (erra < errb) { b_err[7]= erra;
        br[vcurrent][7].Fi = PE[0].Po[1];
        br[vcurrent][7].Se = PE[1].Po[0];
      }else { b_err[7]= errb;
        br[vcurrent][7].Fi = PE[0].Po[3];
        br[vcurrent][7].Se = PE[1].Po[2];
      }/*if*/
    }
    { /*update_path_metrics*/
      int curr_min_metric = /*0x7FFFFFFF*/0x7FFF;
      int i;
      int cpm[16];
      v0=0;
      if (--HDFcount<=0) {
        HDFcount=2*P; v0=(unsigned)((BIP>>BIPshift)&1);
        if (BIPshift) BIPshift--; else BIPshift=(2*J-1);
      }/*if*/
      for (i=0; i<16; i++) cpm[i]=(int)vt_cpm[i];
      for (i=0; i<16; i++) {
        int16 const *sti= states16[i]; 
        int minmetric = /*0x7FFFFFFF*/0x7FFF;
        int j, minst= 0, minb= 0;
        /* loop through each possible branch from prev state */
        for (j=0; j<4; j++) {
          int s=*(sti+j);
          int prevstate=s>>3;
          int branch=(int)((s&0x7)^v0^c0);
          int metric=cpm[prevstate]+(int)b_err[branch];
          if (metric < minmetric) {
            minmetric = metric; minst = prevstate; minb = branch;
          }/*if*/
        }/*for*/
        vt_cpm[i] = (unsigned)minmetric;
        vt_a[vcurrent][i].vt_ppp= (card16)minst;
        vt_a[vcurrent][i].vt_pts= (card16)minb;
        if (minmetric < curr_min_metric) {
          curr_min_metric = minmetric; minstate = i;
        }
      }
      for (i=0; i<16; i++) vt_cpm[i]-= (unsigned)curr_min_metric;
/*    for (i=0; i<16; i++) vt_cpm[i]-= (vt_cpm[i]>>4);*/
    }

    if (n>=15) {
      int branch;
      {/*trace back*/
        int i, nextstate, lastbaud, v0_r;
        nextstate = minstate;
        for (i=0; i<15; i++) nextstate= vt_a[(vcurrent-i)&0xF][nextstate].vt_ppp;
        branch = vt_a[(vcurrent-15)&0xF][nextstate].vt_pts;
        v0_r=0;
        if (--HDFcount_r<=0) {
          if (HDFbadflag) { HDFbadcount++; HDFbadflag=0; }
          HDFcount_r=2*P;
          v0_r=(BIP>>BIPshift_r)&1;
          if (BIPshift_r) {
            BIPshift_r--; 
          }else {
            BIPshift_r=(2*J-1);
            result=HDFbadcount+1;
            HDFbadcount=0;
          }/*if*/
        }
        i= (int)((c0_old&0x8000u)>>15u); /*100.0000.0000.0000 extract c0 bit 15 step back*/
        if ((state^branch^v0_r^i)&1)
          HDFbadflag=1;
        state = (unsigned)nextstate;
        lastbaud = (vcurrent-15)&0xF;
        *y=br[lastbaud][branch]; /*4d assign*/
      }
    }/*if*/
    c0_old&= 0xfffe;/*1111.1111.1111.1110*/
    c0_old|= (unsigned)c0;/*set c0 bit for current 4D point*/
    c0_old<<= 1;/*shift right for the next step*/
  }/*if*/
  else c0_old|= (unsigned)c0;/*set c0 bit for first 2Dpoint */
  return (result);
}/*Viterbi16*/
#endif

/*decode one 2d point*/
int __fastcall v34_decode(v34_decode_ctx_ptr ctx, /*decoding channel context*/
                          int re, /*format 9:7=1 sign bit,8 magnitude,7 fractional*/
                          int im,  /*format 9:7=1 sign bit,8 magnitude,7 fractional*/
                          int c0
                         ){
 int znew,result;
 symbol_4D y;

  znew= 0; result= 0;

#if V34_Enable64States
  if (stateNN==state64) { result= Viterbi64(ctx,re,im,c0,&y); } else
#endif
#if V34_Enable32States
  if (stateNN==state32) { result= Viterbi32(ctx,re,im,c0,&y); } else
#endif
#if V34_Enable16States
  { result= Viterbi16(ctx,re,im,c0,&y); }
#endif
  { }

  if (!pa) {
    if (n>=15) {
      for(;;) {
        complex u,v,p,c,co;
        int label,l3; int32 L_temp;

        if (filterON) {
          /* h - 1:14, x - 8:7, product - 9:21 */
          /*p.Re*/L_temp = int_mul16(x[0].Re,h[0].Re) - int_mul16(x[0].Im,h[0].Im) +
                int_mul16(x[1].Re,h[1].Re) - int_mul16(x[1].Im,h[1].Im) +
                int_mul16(x[2].Re,h[2].Re) - int_mul16(x[2].Im,h[2].Im);
          p.Re=(int)((L_temp<(int32)0)?((L_temp+((int32)1<<(14-1)))>>14):((L_temp+(((int32)1<<(14-1))-1))>>14));
          /* rounding 7 fractional to the nearest multiple of 2w */
          if (b<56) { /* if b<56, w=1 */
            c.Re=((p.Re<0)?((p.Re+(1<<(8-1)))>>7):((p.Re+((1<<(8-1))-1))>>7));
            /*c.Re&=0xFFFFFFFE;*/ c.Re&=(~1);
          }else { /* if b>=56, w=2 */
            c.Re=((p.Re<0)?((p.Re+(1<<(9-1)))>>7):((p.Re+((1<<(9-1))-1))>>7));
            /*c.Re&=0xFFFFFFFC;*/ c.Re&=(~3);
          }/*if*/
          /*p.Im*/L_temp = int_mul16(x[0].Im,h[0].Re) + int_mul16(x[0].Re,h[0].Im) +
                int_mul16(x[1].Im,h[1].Re) + int_mul16(x[1].Re,h[1].Im) +
                int_mul16(x[2].Im,h[2].Re) + int_mul16(x[2].Re,h[2].Im);
          p.Im=(int)((L_temp<(int32)0)?((L_temp+((int32)1<<(14-1)))>>14):((L_temp+(((int32)1<<(14-1))-1))>>14));
          /* rounding 7 fractional to the nearest multiple of 2w */
          if (b<56) { /* if b<56, w=1 */
            c.Im=((p.Im<0)?((p.Im+(1<<(8-1)))>>7):((p.Im+((1<<(8-1))-1))>>7));
            /*c.Im&=0xFFFFFFFE;*/ c.Im&=(~1);
          }else { /* if b>=56, w=2 */
            c.Im=((p.Im<0)?((p.Im+(1<<(9-1)))>>7):((p.Im+((1<<(9-1))-1))>>7));
            /*c.Im&=0xFFFFFFFC;*/ c.Im&=(~3);
          }/*if*/
          x[2] = x[1]; x[1] = x[0];
        }else {
          p.Re=p.Im=c.Re=c.Im=0;
        }/*if*/
        /* compute x(n) */
        x[0].Re = y.Fi.Re - p.Re;
        x[0].Im = y.Fi.Im - p.Im;
        /* compute u(n) */
        u.Re = (y.Fi.Re>>7) - c.Re;
        u.Im = (y.Fi.Im>>7) - c.Im;
        label=way8label[(u.Re>>1)&3][(u.Im>>1)&3]; l3= label&3;
        if      (l3==0) { v.Re =  u.Re; v.Im =  u.Im; }
        else if (l3==1) { v.Re = -u.Im; v.Im =  u.Re; }
        else if (l3==2) { v.Re = -u.Re; v.Im = -u.Im; }
        else            { v.Re =  u.Im; v.Im = -u.Re; }
        {
          unsigned int po;
          int ReInx, ImInx;
          ReInx=(v.Re+43)>>2; ImInx=(v.Im+43)>>2;
          if (ReInx<0) ReInx=0; else if (ReInx>22) ReInx=22;
          if (ImInx<0) ImInx=0; else if (ImInx>22) ImInx=22;
          po= (unsigned)invtab[ReInx][ImInx];
          if (po==999) po=0;
          qbits[m] = po & qmask;
          mjk[m] = (int)(((po>>q)<M)?(po>>q):(M-1));
        }
        if (m&1) {
          ibits[m>>1]= (unsigned)(((znew-zold)&3)<<1)|(((label-znew)>>1)&1);
          zold= znew; m++;
          break; /* two 2D (Fi,Se) processed */ 
        }else {
          znew=label; y.Fi=y.Se; co=c; m++;
        }/*if*/
      }/*for*/
    }else {
      n++;
    }/*if*/

    vcurrent= (vcurrent+1)&0xF;
    if (m==8) { m=0;
#if 1
      { /*inverse parser*/
        unsigned int j;
        int i;
				card32 ui;
        if (K) { /*shell mapper is active*/
          /*S1,...,Sk-1 bits*/
          ui= unshell_map(&smc,mjk);
          if ((SWP>>Pcount)&1) j= (unsigned)K; else j= (unsigned)(K-1);
          PutNbits(Sc,ui,j);
          /*1-st group of I & Q bits*/
          if ((AMP)&&((AMP>>Pcount)&1)) {
            PutAuxBit(Sc,ibits[0]&1); PutNbits(Sc,ibits[0]>>1,2);
          }else {
            PutNbits(Sc,ibits[0],3);
          }/*if*/
          PutNbits(Sc,qbits[0],(unsigned)q); PutNbits(Sc,qbits[1],(unsigned)q);
          /*groups 2,3,4 of I & Q bits*/
          for (i=1; i<4; i++) {
            PutNbits(Sc,ibits[i],3); j= (unsigned)(i<<1);
            PutNbits(Sc,qbits[j],(unsigned)q); PutNbits(Sc,qbits[j+1],(unsigned)q);
          }/*for*/
        }else {
          int fr=b-1+((SWP>>Pcount)&1);
          i= (fr-8)<<2;
          /*1-st group of I bits*/
          if ((AMP)&&((AMP>>Pcount)&1)) {
            PutAuxBit(Sc,ibits[0]&1); PutNbits(Sc,ibits[0],BitsPerI[i++]-1u);
          }else {
            PutNbits(Sc,ibits[0],BitsPerI[i++]);
          }/*if*/
          /*groups 2,3,4 of I bits*/
          for (j=1; j<4; j++) PutNbits(Sc,ibits[j],BitsPerI[i++]);
        }/*if*/
        if (--Pcount<0) Pcount= P-1;
      }
#else
      { /* build_bitstream */
        unsigned int j;
        card32 i;
        if (K) {
          i= unshell_map(&smc,mjk);
          if ((SWP>>Pcount)&1) { PutNbits(Sc,i,K);
          }else {
            if (K-1) PutNbits(Sc,i,K-1);
          }/*if*/
          for (i= 0; i<4; i++) {
            PutNbits(Sc,ibits[i],3); j= (unsigned)(i<<1);
            PutNbits(Sc,qbits[j],q); PutNbits(Sc,qbits[j+1],q);
          }/*for*/
        }else {
          int fr=b-1+((SWP>>Pcount)&1);
          i= (fr-8)<<2;
          for (j=0; j<4; j++) PutNbits(Sc,ibits[j],BitsPerI[i++]);
        }/*if*/
        if (--Pcount<0) Pcount= P-1;
      }
#endif
    }/*if*/
  }/*if*/
  return result; /*???*/
}/*v34_decode*/

static unsigned char const q_tab[32]= {
  0,1,0,2,0,0,0,3,0,0,0,0,0,0,0,4,
  0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,5};

void __fastcall v34_decode_init( /*initiate V.34 decoder*/
  v34_decode_ctx_ptr ctx,        /*decoding channel context*/
  Scrambler scrm,                /*scrambler*/
  int ib,                        /*number of bits per mapping frame*/
  int iK,                        /*number of bits put into shell mapper*/
  int iM,                        /*number of rings*/
  int iL,                        /*number of signal points*/
  int iSWP,                      /*switch pattern*/
  int iP,                        /*number of mapping frames per data frame*/
  int iAMP,                      /*auxiliary channel multiplexing pattern*/
  int iJ,                        /*J estj J*/
  TrellisEncoder stateXX         /* 0 - 16, 1 - 32 or 2 - 64*/
        )
{
  int i, j;
  Sc= scrm;
  b=ib; K=iK; M=(unsigned)iM; L=iL; SWP=iSWP; P=iP; AMP=iAMP; J=iJ;
  stateNN= stateXX;
  qmask=((L/(int)M)>>2)-1; q=(int)q_tab[qmask];
  Pcount= P-1;
  if (J==7) BIP=0x1DFE; else BIP=0x77FA;
  HDFcount=HDFcount_r=1;
  BIPshift=BIPshift_r=1;
  HDFbadflag=0;HDFbadcount=0;
  state=0;
  v0=1;/*not obligate*/
  Kmask=((int32)1<<K)-1;
  pa=0;
  shell_map_init(&smc,(int)M,K);
  zold=0;
  vcurrent=0;
  n=0;m=0;
  for (i=0; i<3; i++) { h[i]=x[i]=xt[i]=complex_zeroes; }
  filterON=0;
  for (i=0; i<16; i++) {
    PE[0].Po[i]=PE[1].Po[i]= complex16_zeroes;
    PE[0].Er[i] = 0;
    PE[1].Er[i] = 0;
    b_err[i] = 0;
    b_err[i+8] = 0;
  }
  for (i=0; i<16; i++) {
    for (j=0; j<M_SIZE; j++) br[i][j]= d4_zeroes;
  }/*for*/
  for (i=0; i<16; i++) {
    for(j=0; j<(M_SIZE*2)/*32*/; j++) {
      vt_cpm[j] = 0;
      vt_a[i][j].vt_ppp = 0;
      vt_a[i][j].vt_pts = 0;
    }/*for*/
  }/*for*/
}/*v34_decode_init*/

void __fastcall v34_decode_filter_init(
  v34_decode_ctx_ptr ctx, /*encoding channel context*/
  short hr1, short hi1, /*1-st precoder coefficient (coded as in v34)*/
  short hr2, short hi2, /*2-nd precoder coefficient*/
  short hr3, short hi3  /*3-rd precoder coefficient*/
  )
{
  h[0].Re= (int)hr1; h[0].Im= (int)hi1;
  h[1].Re= (int)hr2; h[1].Im= (int)hi2;
  h[2].Re= (int)hr3; h[2].Im= (int)hi3;
  filterON=0;
  if (h[0].Re||h[0].Im||h[1].Re||h[1].Im||h[2].Re||h[2].Im) filterON=1;
}/*v34_decode_filter_init*/

