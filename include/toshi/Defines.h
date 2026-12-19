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
typedef long long TINT64;
typedef unsigned long long TUINT64;
typedef float TFLOAT;
typedef int TBOOL; // bool is 4 bytes with this compiler; the game uses an int type
typedef char TCHAR;
typedef unsigned short TWCHAR; // 16-bit character (TString16)

// A 16-bit string literal. ProDG's wchar_t has 4 bytes (and no -fshort-wchar),
// the game's 16-bit strings 2: they are written as narrow literals with a 0
// byte before each character (big-endian), which also keeps them in the
// order of the code, as literals.
#define TS16_LITERAL(STR) ((const TWCHAR *)STR)

#define TNULL 0
#define TTRUE 1
#define TFALSE 0

// The original linker left out the functions nothing calls (SN ngcld's
// --strip-unused), but their float constants and strings stayed in the
// file's .rodata. A function declared TSTRIPPED is compiled into the section
// .stripped, which the build removes from the object (tools/project.py), so
// only its data is left. What such a function did can't be seen: any code
// that gives the same data is as good.
#define TSTRIPPED __attribute__((section(".stripped")))

// The game's asserts are compiled out but still evaluate their expression
// (TPString8Pool::Remove calls End() and drops the result).
#define TASSERT(X) ((void)(X))

#endif
