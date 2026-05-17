#include "cstring_helper.h"

unsigned long long strlen(const unsigned char* str) {
	unsigned long long len = 0;
	while (*str++ != '\0') len++;
	return len;
}

unsigned char* strset(unsigned char* str, unsigned char val, unsigned long long num) {
	while (num--) str[num] = val;
	return str;
}

unsigned char* strrev(unsigned char* str) {
	unsigned char *strtmp = str, *start = str, c;

	if (!str || !*str) return str;

	while (*str != '\0') str++;
	while (strtmp < str) {
		c = *strtmp;
		*strtmp++ = *--str;
		*str = c;
	}
	return start;
}

unsigned char* strcpy(unsigned char* des, const unsigned char* src) {
	unsigned char* start = des;
	if (src) while ((*des++ = *src++) != '\0'); // Copies the '\0' too
	return start;
}

unsigned char* strmove(unsigned char* str, long long posShift) {
	unsigned char *jumpP;
	long long len;
	if (posShift == 0) return str;

	if (posShift < 0) {
		for (len = (long long)strlen(str), jumpP = str; jumpP - str <= len; jumpP++)
			jumpP[posShift] = *jumpP;
	} else {
		for (len = (long long)strlen(str), jumpP = str + len; jumpP >= str; jumpP--)
			jumpP[posShift] = *jumpP;
	}

	return str;
}

unsigned char* strcat(unsigned char* des, const unsigned char* src) {
	while (*des != '\0') des++;
	while (*src != '\0') *des++ = *src++;
	*des = '\0';
	return des;
}

/*unsigned char* strstr(const unsigned char* str, const unsigned char* substr) {
	unsigned long i = 0, j;
	if (substr[0] == '\0') return str;
	while (str[i] != '\0') {
		j = 0;
		while (str[i + j] == substr[j] && substr[j] != '\0') j++;
		if (substr[j] == '\0') return str + i;
		i++;
	}
	return 0;
}*/
unsigned char* strstr(const unsigned char* str, const unsigned char* substr) {
    const unsigned char *h;
    const unsigned char *n;

    // 1. Nếu chuỗi cần tìm là chuỗi rỗng, mặc định trả về chuỗi gốc
    if (*substr == '\0') {
        return (unsigned char*)str;
    }

    // 2. Duyệt qua từng ký tự của chuỗi gốc (mảng mess)
    for (; *str != '\0'; ++str) {

        // 3. Nếu ký tự đầu tiên khớp, bắt đầu soi các ký tự tiếp theo
        if (*str == *substr) {
            h = str;
            n = substr;

            // Chạy vòng lặp so sánh chừng nào còn giống nhau và chưa hết chuỗi
            while (*h != '\0' && *n != '\0' && *h == *n) {
                ++h;
                ++n;
            }

            // 4. Nếu con trỏ 'n' đã chạy đến cõi '\0' -> Tức là khớp 100%
            if (*n == '\0') {
                return (unsigned char*)str; // Trả về con trỏ tại vị trí bắt đầu khớp
            }
        }
    }

    // 5. CHỖ CHÍ MẠNG: Quét hết mảng mà không thấy -> BẮT BUỘC TRẢ VỀ 0 (NULL)
    return 0;
}
int strcmp(const unsigned char* str1, const unsigned char* str2) {
	while (*str1 == *str2 && *str1) str1++, str2++;
	return *str1 - *str2;
}

void* memcpy(void* des, const void* src, long long n) {
	unsigned char* start = des;
	unsigned char* d = (unsigned char*)des;
	const unsigned char* s = (const unsigned char*)src;

	if (!des || !src || n <= 0) return start;
	while (n--) *d++ = *s++;
	return start;
}

unsigned long long str2uint(const unsigned char * str) {
	unsigned long long ans = 0ULL;
	while (*str != '\0') {
		ans *= 10ULL;
		ans += *str++ - '0';
	}
	return ans;
}

long long str2int(const unsigned char * str) {
	if (*str == '+') return (long long)str2uint(str + 1);
	else if (*str == '-') return -(long long)str2uint(str + 1);
	else return (long long)str2uint(str);
}

long double str2float(const unsigned char * str) {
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

unsigned char* uint2str(unsigned long long num, unsigned char* resultBuffer) {
	unsigned char* start = resultBuffer;
	if (!num) *resultBuffer++ = '0'; // Handle zero
	while (num) *resultBuffer++ = num % 10 + '0', num /= 10;
	*resultBuffer = '\0';
	strrev(start); // Pass the saved start pointer
	return resultBuffer;
}

unsigned char* int2str(long long num, unsigned char* resultBuffer) {
	if (num < 0LL) return *resultBuffer = '-', uint2str(-num, resultBuffer + 1);
	else return uint2str(num, resultBuffer);
}

unsigned char* float2str(long double num, unsigned char decimalLen, unsigned char* resultBuffer) {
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

