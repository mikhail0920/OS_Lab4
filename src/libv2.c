#define BUILDING_DLL
#include "contracts.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

API int PrimeCounter(int A, int B) {
    if (A > B) { int t = A; A = B; B = t; }
    if (B < 2) return 0;
    int low = A < 2 ? 2 : A;
    int n = B;
    char *isprime = (char*)malloc((n + 1) * sizeof(char));
    if (!isprime) return -1;
    memset(isprime, 1, (n + 1));
    isprime[0] = isprime[1] = 0;
    for (int p = 2; p * p <= n; ++p) {
        if (isprime[p]) {
            for (int k = p * p; k <= n; k += p) isprime[k] = 0;
        }
    }
    int cnt = 0;
    for (int i = low; i <= B; ++i) if (isprime[i]) ++cnt;
    free(isprime);
    return cnt;
}

API char* translation(long x) {
    int neg = x < 0;
    unsigned long ux = neg ? (unsigned long)(-x) : (unsigned long)x;
    char buf[256];
    int pos = 0;
    if (ux == 0) buf[pos++] = '0';
    while (ux > 0) {
        buf[pos++] = (char)('0' + (ux % 3));
        ux /= 3;
    }
    if (neg) buf[pos++] = '-';
    buf[pos] = '\0';
    char *res = (char*)malloc(pos + 1);
    if (!res) return NULL;
    for (int i = 0; i < pos; ++i) res[i] = buf[pos - 1 - i];
    res[pos] = '\0';
    return res;
}
