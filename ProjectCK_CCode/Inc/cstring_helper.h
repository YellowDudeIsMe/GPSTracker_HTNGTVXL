#ifndef CSTRING_HELPER_H_
#define CSTRING_HELPER_H_

unsigned long long strlen(const char* str);
char* strset(char* str, char val, unsigned long long num);
char* strrev(char* str);
char* strcpy(char* des, const char* src);
char* strmove(char* str, long long posShift);
char* strcat(char* des, const char* src);
const char* strstr(const char* str, const char* substr);

void* memcpy(void* des, void* src, long long n);

unsigned long long str2uint(const char* str);
long long str2int(const char* str);
long double str2float(const char* str);

char* uint2str(unsigned long long num, char* resultBuffer);
char* int2str(long long num, char* resultBuffer);
char* float2str(long double num, char decimalLen, char* resultBuffer);

#endif /* CSTRING_HELPER_H_ */
