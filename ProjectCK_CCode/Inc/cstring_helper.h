#ifndef CSTRING_HELPER_H_
#define CSTRING_HELPER_H_

unsigned long str_len(const char* str);
char* strset(char* str, char val, unsigned long long num);
char* strrev(char* str);
char* str_cpy(char* des, const char* src);
char* strmove(char* str, long long posShift);
char* strcat(char* des, const char* src);
const char* strstr(const char* str, const char* substr);

unsigned long long str2uint(const char* str);
long long str2int(const char* str);
long double str2float(const char* str);

char* uint2str(unsigned long long num, char* resultBuffer);
char* int2str(long long num, char* resultBuffer);
char* float2str(long double num, char decimalLen, char* resultBuffer);
//unsigned char* my_sprintf(char *buffer, char *format);

#endif /* CSTRING_HELPER_H_ */
