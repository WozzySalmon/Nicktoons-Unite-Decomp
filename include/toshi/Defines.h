#ifndef TOSHI_DEFINES_H
#define TOSHI_DEFINES_H

// Basic types used by Blue Tongue's Toshi engine (names as in OpenBarnyard).
typedef signed char TINT8;
typedef unsigned char TUINT8;
typedef short TINT16;
typedef unsigned short TUINT16;
typedef int TINT;
typedef unsigned int TUINT;
typedef long TINT32;
typedef unsigned long TUINT32;
typedef float TFLOAT;
typedef int TBOOL; // bool is 4 bytes with this compiler; the game uses an int type
typedef char TCHAR;
typedef unsigned short TWCHAR; // 16-bit character (TString16)

#define TNULL 0
#define TTRUE 1
#define TFALSE 0

#endif
