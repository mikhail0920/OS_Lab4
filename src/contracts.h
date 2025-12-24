#ifndef CONTRACTS_H
#define CONTRACTS_H

#ifdef _WIN32
    #ifdef BUILDING_ALL
        #define API __declspec(dllexport)
    #else
        #define API __declspec(dllimport)
    #endif
#else
    #define API
#endif

#ifdef __cplusplus
extern "C" {
#endif

API int PrimeCounter(int A, int B);
API char* translation(long x);

#ifdef __cplusplus
}
#endif

#endif