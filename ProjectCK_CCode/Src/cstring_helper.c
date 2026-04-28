#include "cstring_helper.h"

unsigned long str_len(const char* str) {
	unsigned long long len = 0;
	while (*str++ != '\0') len++;
	return len;
}

char* strset(char* str, char val, unsigned long long num) {
	while (num--) str[num] = val;
	return str;
}

char* strrev(char* str) {
	char *strtmp = str, *start = str, c;

	if (!str || !*str) return str;

	while (*str != '\0') str++;
	while (strtmp < str) {
		c = *strtmp;
		*strtmp++ = *--str;
		*str = c;
	}
	return start;
}

char* str_cpy(char* des, const char* src) {
	char* start = des;
	if (src) while ((*des++ = *src++) != '\0'); // Copies the '\0' too
	return start;
}

char* strmove(char* str, long long posShift) {
	char *jumpP;
	long long len;
	if (posShift == 0) return str;

	if (posShift < 0) {
		for (len = (long long)str_len(str), jumpP = str; jumpP - str <= len; jumpP++)
			jumpP[posShift] = *jumpP;
	} else {
		for (len = (long long)str_len(str), jumpP = str + len; jumpP >= str; jumpP--)
			jumpP[posShift] = *jumpP;
	}

	return str;
}

char* strcat(char* des, const char* src) {
	while (*des != '\0') des++;
	while (*src != '\0') *des++ = *src++;
	*des = '\0';
	return des;
}

const char* strstr(const char* str, const char* substr) {
	unsigned long i = 0, j;
	if (substr[0] == '\0') return str;
	while (str[i] != '\0') {
		j = 0;
		while (str[i + j] == substr[j] && substr[j] != '\0') j++;
		if (substr[j] == '\0') return str + i;
		i++;
	}
	return str;
}

unsigned long long str2uint(const char * str) {
	unsigned long long ans = 0ULL;
	while (*str != '\0') {
		ans *= 10ULL;
		ans += *str++ - '0';
	}
	return ans;
}

long long str2int(const char * str) {
	if (*str == '+') return (long long)str2uint(str + 1);
	else if (*str == '-') return -(long long)str2uint(str + 1);
	else return (long long)str2uint(str);
}

long double str2float(const char * str) {
	long double signFactor = 1.0L;
	unsigned long long integerPart = 0ULL, decimalPart = 0ULL, decimalFactor = 1ULL;

	if (*str == '-') signFactor = -1.0L, str++;
	else if (*str == '+') str++;

	while (*str != '\0' && *str != '.') {
		integerPart *= 10ULL;
		integerPart += *str++ - '0';
	}

	if (*str++ == '\0') return integerPart * signFactor;

	while (*str != '\0') {
		decimalPart *= 10ULL;
        decimalFactor *= 10ULL;
		decimalPart += *str++ - '0';
	}

	return ((long double)integerPart + (long double)decimalPart / (long double)decimalFactor) * signFactor;
}

char* uint2str(unsigned long long num, char* resultBuffer) {
	char* start = resultBuffer;
	if (!num) *resultBuffer++ = '0'; // Handle zero
	while (num) *resultBuffer++ = num % 10 + '0', num /= 10;
	*resultBuffer = '\0';
	strrev(start); // Pass the saved start pointer
	return resultBuffer;
}

char* int2str(long long num, char* resultBuffer) {
	if (num < 0LL) return *resultBuffer = '-', uint2str(-num, resultBuffer + 1);
	else return uint2str(num, resultBuffer);
}

char* float2str(long double num, char decimalLen, char* resultBuffer) {
	long double abs = num < 0.0L ? -num : num;
	unsigned long long integerPart = abs;

	if (num < 0.0L) *resultBuffer++ = '-';

	resultBuffer = uint2str(integerPart, resultBuffer);

	if (decimalLen > 0) {
		*resultBuffer++ = '.';
		while (decimalLen--) {
			abs = (abs - integerPart) * 10.0L;
			integerPart = abs;
			*resultBuffer++ = integerPart + '0';
		}
		*resultBuffer = '\0';
	}

	return resultBuffer;
}


