#include "contracts.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    char line[256];
    printf("prog1 (linked) ready. Cmd format: 1 A B   2 x\n");
    while (fgets(line, sizeof(line), stdin)) {
        char cmd;
        if (sscanf(line, " %c", &cmd) != 1) continue;
        if (cmd == '0') {
            printf("Command 0: in linked-regime not supported\n");
        } else if (cmd == '1') {
            int A, B;
            if (sscanf(line+1, " %d %d", &A, &B) >= 2) {
                int cnt = PrimeCounter(A, B);
                printf("Primes in [%d,%d] = %d\n", A, B, cnt);
            } else {
                printf("Unknown arguments\n");
            }
        } else if (cmd == '2') {
            long x;
            if (sscanf(line+1, " %ld", &x) >= 1) {
                char *s = translation(x);
                if (s) {
                    printf("translation(%ld) = %s\n", x, s);
                    free(s);
                } else {
                    printf("Error: translation return NULL\n");
                }
            } else {
                printf("Unknown arguments\n");
            }
        } else {
            printf("Unknown command\n");
        }
    }
    return 0;
}