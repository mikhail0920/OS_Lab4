#define BUILDING_ALL
#include "contracts.h"
#include <stdlib.h>
#include <math.h>

static int is_prime_naive(int n){
    if (n < 2) return 0;
    if (n == 2) return 1;
    if ((n & 1) == 0) return 0;
    int r = (int)sqrt((double)n);
    for (int i = 3; i <= r; i += 2){
        if (n % i == 0) return 0;
    }
    return 1;
}

API int PrimeCounter(int A, int B){
    if (A > B) { int t = A; A = B; B = t; }
    int cnt = 0;
    for (int i = A; i <= B; ++i) if (is_prime_naive(i)) ++cnt;
    return cnt;
}

API char* translation(long x){
    int neg = x < 0;
    unsigned long ux = neg ? (unsigned long)(-x) : (unsigned long)x;
    char buf[128];
    int pos = 0;
    if (ux == 0) buf[pos++] = '0';
    while (ux > 0){
        buf[pos++] = (char)('0' + (ux & 1));
        ux >>= 1;
    }
    if (neg) buf[pos++] = '-';
    buf[pos] = '\0';
    char *res = (char*)malloc(pos + 1);
    if (!res) return NULL;
    for (int i = 0; i < pos; ++i) res[i] = buf[pos - 1 - i];
    res[pos] = '\0';
    return res;
}