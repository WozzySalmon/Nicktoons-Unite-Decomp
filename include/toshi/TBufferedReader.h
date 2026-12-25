#ifndef TOSHI_TBUFFEREDREADER_H
#define TOSHI_TBUFFEREDREADER_H

#include "toshi/Defines.h"

// A buffered reader (0x30 bytes) over callbacks that read and seek the real
// file: TNativeFile (src/toshi/TNativeFile_GC.cpp) reads the disc through
// it. Its code (0x7F2BB44C-0x7F2BB7EC) is in lib/vmtext_libs and isn't
// decompiled; the functions keep their address names.
class TBufferedReader {
public:
    // Reads a_iSize bytes into a_pBuffer and returns the count read.
    typedef TINT (*t_ReadFunc)(void *a_pBuffer, TINT a_iSize, void *a_pUserData);
    // Moves the real file's position (a_iOrigin 0: set, 1: from the current
    // position).
    typedef void (*t_SeekFunc)(TINT a_iOrigin, TINT a_iOffset, void *a_pUserData);

    // Allocates a buffer of a_iSize bytes aligned to a_iAlignment.
    TBufferedReader(TINT a_iSize, TINT a_iAlignment) __asm__("fn_7F2BB44C");
    ~TBufferedReader();

    void SetCallbacks(t_ReadFunc a_fnRead, t_SeekFunc a_fnSeek)
    {
        m_fnRead = a_fnRead;
        m_fnSeek = a_fnSeek;
    }

    void Unk7F2BB500(TINT a_iMode, TINT a_iSize, void *a_pUserData) __asm__("fn_7F2BB500");
    void Unk7F2BB530() __asm__("fn_7F2BB530");
    TUINT Read(void *a_pBuffer, TUINT a_uiSize) __asm__("fn_7F2BB594");
    TUINT Tell() __asm__("fn_7F2BB72C");
    void Seek(TINT a_iOrigin, TINT a_iOffset) __asm__("fn_7F2BB734");

    void *m_pBuffer;         // 0x0
    TINT m_iSize;            // 0x4
    TINT m_iAlignment;       // 0x8
    TUINT8 m_aUnk0C[0x1C];   // 0xC
    t_ReadFunc m_fnRead;     // 0x28
    t_SeekFunc m_fnSeek;     // 0x2C
};

#endif
