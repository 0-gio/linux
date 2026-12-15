#include "stdafx.h"
#include "basop.h"

#ifdef WIN32
#include <windows.h>
#endif

#include <stdio.h>
#ifdef WIN32
#include <assert.h>
#endif
#include <string.h>
#include <time.h>
#include <limits.h>

#ifndef WIN32
#define stricmp strcmp
#endif

#include "CodecWrapper.h"
#include "Audio/G.723.1/AudioEncoderG7231.h"
#include "Audio/G.723.1/AudioDecoderG7231.h"

//#define TEST_G711A
//#define TEST_G711U
//#define TEST_G726_16
//#define TEST_G726_24
//#define TEST_G726_32
//#define TEST_G726_40
#define TEST_G729A
//#define TEST_G7231_63
//#define TEST_G7231_53
//#define TEST_ILBC_20
//#define TEST_ILBC_30
//#define TEST_G7222
//#define TEST_SPEEX
#define TEST_G722_64
//#define TEST_G722_56
//#define TEST_G722_48


// flags
static int g_makeRef = 0;
static int g_compare = 0;
static int g_bench = 1;

int g_1 = 0, g_2 = 0, g_3 = 0, g_4 = 0, g_5 = 0, g_6 = 0;
//extern int g_1, g_2, g_3, g_4, g_5, g_6;

// TODO : benchmark mechanismen reichen nicht unter WIN32
#ifdef WIN32
unsigned int GetProcessTimes_User(void)
{
	FILETIME dummy, user;
	ULARGE_INTEGER t;
	BOOL b = GetProcessTimes(GetCurrentProcess(), &dummy, &dummy, &dummy, &user);
	assert(b);
	t.HighPart = user.dwHighDateTime;
	t.LowPart  = user.dwLowDateTime;
	return (unsigned int)(t.QuadPart / 10 / 1000);
}
void startBench(unsigned int * start) { * start = GetProcessTimes_User(); }
void stopBench(unsigned int * stop) {*stop = GetProcessTimes_User() - *stop;}
#elif defined(BASOP_MIPS_OPTIMIZE)
void startBench(unsigned int * start) {* start = clock()/1000;}
void stopBench(unsigned int * stop) {*stop = clock()/1000 - *stop;}
#else
#error  NO WAY TO GET TIME INFORMATION
#endif

#define SAMPLESIZE  sizeof(__int16)

long getFileSize(FILE * file)
{
	long filesize;

	// Get file size.
	if(fseek(file, 0, SEEK_END) != 0) {
		perror("fseek end");
		return -1;
	}
	filesize = ftell(file);
	if(filesize == -1) {
		perror("fseek end");
		return -1;
	}
	if(fseek(file, 0, SEEK_SET) != 0) {
		perror("fseek set");
		return -1;
	}

	return filesize;
}

int makeReference(char * name, char * subname, void * buffer, size_t len) {
	FILE * file;
	char fileName[30];
	size_t nameSize = strlen(name);
	size_t subnameSize = strlen(subname);

	if(nameSize + subnameSize >= 30) return -1;

	strcpy(fileName,name);
	strcpy(fileName+nameSize,subname);

	file = fopen(fileName, "wb");
	if(file == NULL) {
		perror("fopen");
		return 1;
	}

	fwrite(buffer, len, 1, file);
	if(fclose(file) != 0) {
		perror("fclose");
		return 1;
	}
	return 0;
}

// TODO : nicht alles auf ein mal lesen um weniger speicher allozieren zu müssen
int compareWithReference(char * name, char * subname, void * buffer, size_t len) {
	FILE * file;
	char fileName[30];
	void * refBuf = 0;
	size_t i;
	int isSame = 1;
	size_t refSize;
	size_t nameSize = strlen(name);
	size_t subnameSize = strlen(subname);

	if(nameSize + subnameSize >= 30) return 1;

	strcpy(fileName,name);
	strcpy(fileName+nameSize,subname);

	refBuf = malloc(len);
	if(refBuf == 0) return 1;

	file = fopen(fileName, "rb");
	if(file == NULL) {
		perror("fopen");
		return 1;
	}

	refSize = getFileSize(file);
	if(refSize == -1)
		return 1;
	if(refSize > len) {
		printf("*** g_compare %s%s with reference: output is smaller than expected\n",
			   name, subname);
		refSize = len;
	}

	if(fread(refBuf, 1, refSize, file) != refSize) {
		perror("fread");
		return 1;
	}

	if(fclose(file) != 0) {
		perror("fclose");
		return 1;
	}
	
	isSame = (len == refSize)  &&  (memcmp(buffer, refBuf, len) == 0);

	free(refBuf);

	printf("*** g_compare %s%s with reference: %s\n", name, subname, isSame ? "Equal" : "Different");

	return 0;
}

void TestCodec(char * name, struct SAudioEncoder *pEnc, struct SAudioDecoder *pDec,
			   void * pBuffer, size_t len, size_t align)
{
	int i;
	size_t nSamplesRaw = len / SAMPLESIZE, nSamplesRawDec;
	size_t nBytesCoded;
	unsigned int time;

	/* Align to framing */
    nSamplesRaw -= nSamplesRaw % align;

	puts(name);
	printf("  encoder ");
	startBench(&time);
	for(i=0;i<g_bench;++i)
		pEnc->EncodeFrames(pEnc, pBuffer, nSamplesRaw, (unsigned char *)pBuffer + len, &nBytesCoded);
	stopBench(&time);
#ifdef WIN32
	assert(nBytesCoded <= len);
#endif

	if(g_compare) makeReference(name, "-e-c", (unsigned char *)pBuffer + len, nBytesCoded);
	if(g_makeRef) makeReference(name, "-e-r", (unsigned char *)pBuffer + len, nBytesCoded);
	if(g_compare) compareWithReference(name, "-e-r", (unsigned char *)pBuffer + len, nBytesCoded);
	printf("time=%u (%lu%%)\n", time, (unsigned long)((time * 100 + (g_bench * nSamplesRaw / 8) / 2 - 1) / (g_bench * nSamplesRaw / 8)));

	printf("  decoder ");
	startBench(&time);
	for(i=0;i<g_bench;++i) {
		nSamplesRawDec = len / SAMPLESIZE;
		pDec->Decode(pDec, (unsigned char *)pBuffer + len, &nBytesCoded, (void*)((unsigned char *)pBuffer + 2 * len), &nSamplesRawDec);
	}
	stopBench(&time);
#ifdef WIN32
	assert(nSamplesRawDec <= nSamplesRaw);
#endif

	if(g_compare) makeReference(name, "-d-c", (unsigned char *)pBuffer + 2*len, nSamplesRawDec * sizeof(__int16));
	if(g_makeRef) makeReference(name, "-d-r", (unsigned char *)pBuffer + 2*len, nSamplesRawDec * sizeof(__int16));
	if(g_compare) compareWithReference(name, "-d-r", (unsigned char *)pBuffer + 2*len, nSamplesRawDec * sizeof(__int16));
	printf("time=%u (%lu%%)\n",time, (unsigned long)((time * 100 + (g_bench * nSamplesRaw / 8) / 2 - 1) / (g_bench * nSamplesRaw / 8)));
}

void TestCodec2(enum e_Audio codec, char * name, void * pBuffer, size_t filesize)
{
	struct SAudioEncoder *pEnc;
	struct SAudioDecoder *pDec;
	struct SCodecInfo ci;
    int ret = CodecWrapper_GetCodecInfo(codec, &ci);
	if(!ret) {
		fprintf(stderr, "GetCodecInfo failed %s (%u)\n", name, (unsigned)codec);
		return;
	}
	pEnc = CodecWrapper_CreateEncoder(codec);
	pDec = CodecWrapper_CreateDecoder(codec);
    TestCodec(name, pEnc, pDec, pBuffer, filesize, ci.outputFreq * ci.ms10 / 10000);
	CodecWrapper_DeleteEncoder(pEnc);
	CodecWrapper_DeleteDecoder(pDec);
}

#ifdef _WIN32
__int16 f1(__int16 a2p)
{
  return (a2p * (__int16)-32768/*0x7fff*/) >> 15;
}

__int16 f2(__int16 a2p)
{
  return -a2p;
}

void Check()
{
	int i;
	for(i = SHRT_MIN; i <= SHRT_MAX; ++i) {
        __int16 f1_ = f1(i);
        __int16 f2_ = f2(i);
		if(f1_ != f2_)
            printf("%8d", i);
	}
    printf("\n");
}
#endif

void Usage()
{
    fputs("usage: exe [-r] [-c] [-b <n>] infile\n"
          "-r: create reference files\n"
          "-c: compare with reference files\n"
          "-b: run codecs <n> times\n", stderr);
}

int main(int argc, char* argv[], char* envp[])
{
	FILE *file;
	size_t filesize;
	void * pBuffer;
	const char * inputFile = NULL;
    int i;

#ifdef _WIN32
	Check();
#endif

    if(argc == 1)
        Usage();

    for(i = 1; i < argc; ++i) {
        if(argv[i][0] == '-'  ||  argv[i][0] == '/') {
            if(!stricmp(argv[i] + 1, "r"))
                g_makeRef = 1;
            else if(!stricmp(argv[i] + 1, "c"))
                g_compare = 1;
            else if(!stricmp(argv[i] + 1, "b")) {
                if(++i == argc) {
                    Usage();
                    exit(1);
                }
            	g_bench = atoi(argv[i]);
                if(g_bench == 0) {
                    Usage();
                    exit(1);
                }
            }
            else {
                Usage();
                exit(1);
            }
        }
        else if(inputFile == NULL)
            inputFile = argv[i];
        else {
            Usage();
            exit(1);
        }
    }

    if(inputFile == NULL)
        inputFile = "audiocodecsperftest.bin";

	// Open file.
	file = fopen(inputFile, "rb");
	if(file == NULL) {
		perror("fopen");
		return 1;
	}
	
	filesize = getFileSize(file);
	if(filesize == -1)
		return 1;

	// Get memory.
	pBuffer = malloc(filesize * (5 - SAMPLESIZE));
	if(pBuffer == NULL) {
		perror("malloc");
		return 1;
	}

    printf("file size is %lu bytes. This is %lu ms.\n", filesize, (unsigned long)(filesize / SAMPLESIZE / 8));

	// Read file.
	if(fread(pBuffer, 1, filesize, file) != filesize) {
		perror("fread");
		free(pBuffer);
		return 1;
	}

	// Close file.
	if(fclose(file) != 0) {
		perror("fclose");
		free(pBuffer);
		return 1;
	}

	// Test each codec.
#ifdef TEST_G711A
    TestCodec2(AudioG711A, "G.711 A-Law", pBuffer, filesize);
#endif
#ifdef TEST_G711U
    TestCodec2(AudioG711u, "G.711 u-Law", pBuffer, filesize);
#endif
#ifdef TEST_G726_16
    TestCodec2(AudioG726_16, "G.726-16", pBuffer, filesize);
#endif
#ifdef TEST_G726_24
    TestCodec2(AudioG726_24, "G.726-24", pBuffer, filesize);
#endif
#ifdef TEST_G726_32
    TestCodec2(AudioG726_32, "G.726-32", pBuffer, filesize);
#endif
#ifdef TEST_G726_40
    TestCodec2(AudioG726_40, "G.726-40", pBuffer, filesize);
#endif
#ifdef TEST_G729A
    TestCodec2(AudioG729, "G.729.a", pBuffer, filesize);
#endif
#ifdef TEST_G7231_63
    TestCodec2(AudioG7231, "G.723.1-63", pBuffer, filesize);
#endif
#ifdef TEST_G7231_53
	{
		struct SAudioEncoderG7231 enc;
		struct SAudioDecoderG7231 dec;
		SAudioEncoderG7231_ctor(&enc, Rate53, true, true);
		SAudioDecoderG7231_ctor(&dec, Rate53, true);
		TestCodec("G.723.1-53", &enc.enc, &dec.dec, pBuffer, filesize);
		SAudioEncoderG7231_dtor(&enc);
		SAudioDecoderG7231_dtor(&dec);
	}
#endif
#ifdef TEST_ILBC_20
    TestCodec2(AudioILBC_20, "ILBC-20", pBuffer, filesize);
#endif
#ifdef TEST_ILBC_30
    TestCodec2(AudioILBC_30, "ILBC-30", pBuffer, filesize);
#endif
#ifdef TEST_G7222
    TestCodec2(AudioG7222, "G.722.2", pBuffer, filesize);
#endif
#ifdef TEST_SPEEX
    TestCodec2(AudioSpeex8, "Speex-NB", pBuffer, filesize);
#endif
#ifdef TEST_G722_64
    TestCodec2(AudioG722_64, "G.722-64", pBuffer, filesize);
#endif
#ifdef TEST_G722_56
	fprintf(stderr, "G722 56k Mode: Encoder nicht implementiert\n");
    //TestCodec2(AudioG722_56, "G.722-56", pBuffer, filesize);
#endif
#ifdef TEST_G722_48
	fprintf(stderr, "G722 48k Mode. Encoder nicht implementiert\n");
    //TestCodec2(AudioG722_48, "G.722-48", pBuffer, filesize);
#endif

	free(pBuffer);

    printf("g: %d, %d, %d, %d, %d, %d\n", g_1, g_2, g_3, g_4, g_5, g_6);

	return 0;
}
