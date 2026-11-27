#ifndef _STRING_H
#define _STRING_H

// The C library functions the game's code calls (in main.dol's .text).
#ifdef __cplusplus
extern "C" {
#endif
void *memcpy(void *a_pDst, const void *a_pSrc, unsigned int a_uiSize);
char *strcpy(char *a_szDst, const char *a_szSrc);
char *strncpy(char *a_szDst, const char *a_szSrc, unsigned int a_uiSize);
unsigned int strlen(const char *a_szString);
int strcmp(const char *a_szA, const char *a_szB);
int strncmp(const char *a_szA, const char *a_szB, unsigned int a_uiSize);
int stricmp(const char *a_szA, const char *a_szB);
int strnicmp(const char *a_szA, const char *a_szB, unsigned int a_uiSize);
char *strchr(const char *a_szString, int a_iChar);
char *strcat(char *a_szDst, const char *a_szSrc);
char *strstr(const char *a_szString, const char *a_szFind);
char *strupr(char *a_szString);
char *strlwr(char *a_szString);
#ifdef __cplusplus
}
#endif

#endif
