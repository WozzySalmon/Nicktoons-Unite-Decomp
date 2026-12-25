#ifndef TOSHI_TWIDECHAR_H
#define TOSHI_TWIDECHAR_H

#include "toshi/Defines.h"

// The C library's wide string functions (main.dol's own code).
extern "C" {
TWCHAR *wcschr(const TWCHAR *a_wszString, TWCHAR a_wcFind);
TINT wcscmp(const TWCHAR *a_wszA, const TWCHAR *a_wszB);
TWCHAR *wcscpy(TWCHAR *a_wszDst, const TWCHAR *a_wszSrc);
TINT wcslen(const TWCHAR *a_wszString);
TINT wcsncmp(const TWCHAR *a_wszA, const TWCHAR *a_wszB, TINT a_iLength);
TWCHAR *wcsncpy(TWCHAR *a_wszDst, const TWCHAR *a_wszSrc, TINT a_iLength);
}

#endif
