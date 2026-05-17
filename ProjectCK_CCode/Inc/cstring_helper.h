#ifndef CSTRING_HELPER_H_
#define CSTRING_HELPER_H_

unsigned long long strlen(const unsigned char* str);
unsigned char* strset(unsigned char* str, unsigned char val, unsigned long long num);
unsigned char* strrev(unsigned char* str);
unsigned char* strcpy(unsigned char* des, const unsigned char* src);
unsigned char* strmove(unsigned char* str, long long posShift);
unsigned char* strcat(unsigned char* des, const unsigned char* src);
unsigned char* strstr(const unsigned char* str, const unsigned char* substr);
unsigned char* strstr2(const unsigned char* str, const unsigned char* substr);
int strcmp(const unsigned char* str1, const unsigned char* str2);

void* memcpy(void* des, const void* src, long long n);

unsigned long long str2uint(const unsigned char* str);
long long str2int(const unsigned char* str);
long double str2float(const unsigned char* str);

unsigned char* uint2str(unsigned long long num, unsigned char* resultBuffer);
unsigned char* int2str(long long num, unsigned char* resultBuffer);
unsigned char* float2str(long double num, unsigned char decimalLen, unsigned char* resultBuffer);

#endif /* CSTRING_HELPER_H_ */
