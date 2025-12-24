#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int (__cdecl *PrimeCounter_t)(int, int);
typedef char* (__cdecl *translation_t)(long);

int main(void){
    const char *lib1 = "libv1.dll";
    const char *lib2 = "libv2.dll";
    const char *cur = lib1;
    HMODULE h = LoadLibraryA(cur);
    if (!h){ printf("Plaki plaki for FILE LOADING...", cur); return 1; }

    PrimeCounter_t PrimeCounter = (PrimeCounter_t)GetProcAddress(h, "PrimeCounter");
    translation_t translation = (translation_t)GetProcAddress(h, "translation");
    if (!PrimeCounter || !translation){
        printf("Plaki plaki for find proc-adress", cur);
        FreeLibrary(h);
        return 1;
    }

    char line[256];
    printf("prog2 (runtime) ready. Commands: 0 change, 1 A B, 2 x\n", cur);

    while (fgets(line, sizeof(line), stdin)){
        char cmd;
        if (sscanf(line, " %c", &cmd) != 1) continue;

        if (cmd == '0'){
            const char *newlib = (cur == lib1) ? lib2 : lib1;
            HMODULE h2 = LoadLibraryA(newlib);
            if (!h2) { printf("Plaki plaki for FILE LOADING...", newlib); return 1; }
            PrimeCounter_t pc2 = (PrimeCounter_t)GetProcAddress(h2, "PrimeCounter");
            translation_t tr2 = (translation_t)GetProcAddress(h2, "translation");
            if (!pc2 || !tr2) {
                printf("Plaki plaki for find proc-adress", newlib);
                FreeLibrary(h);
                return 1;
            }
            FreeLibrary(h);
            h = h2;
            cur = newlib;
            PrimeCounter = pc2;
            translation = tr2;
            printf("Success changed! Now loaded: %s\n", cur);
            continue;
        }

        if (cmd == '1'){
            int A, B;
            if (sscanf(line+1, " %d %d", &A, &B) >= 2){
                int cnt = PrimeCounter(A, B);
                printf("Primes in [%d, %d] = %d\n", A, B, cnt);
            }
            else{
                printf("Unknown arguments\n");
            }
        }
        else if (cmd == '2'){
            long x;
            if(sscanf(line+1, " %ld", &x) >= 1){
                char *s = translation(x);
                if (s){
                    printf("translation(%ld) = %s\n", x, s);
                    free(s);
                }
                else{
                    printf("ERROR: translation return NULL");
                }
            }
            else{
                printf("Unknown arguments");
            }
        }
        else{
            printf("Unknown command");
        }
    }

    FreeLibrary(h);
    return 0;

}