#ifndef TOSHI_TCOMPRESS_H
#define TOSHI_TCOMPRESS_H

#include "toshi/Defines.h"

class TFile;

// Toshi's compressed data (OpenBarnyard's TCompress): only what TTSFI uses.
// The code is in another unit (fn_7F2BAB9C), not decompiled yet.
class TCompress {
public:
    // The header of a compressed block, as in the file (0x10 bytes; TTSFI
    // adds its size to the read position).
    struct Header {
        TUINT32 m_uiMagic;          // 0x0
        TUINT32 m_uiVersion;        // 0x4
        TUINT32 m_uiCompressedSize; // 0x8
        TUINT32 m_uiSize;           // 0xC
    };

    // Reads the header; 0 when it is valid.
    static TINT GetHeader(TFile *a_pFile, Header &a_rHeader) __asm__("fn_7F2BAB9C");
    static TINT Decompress(TFile *a_pFile, Header *a_pHeader, TUINT8 *a_pBuffer, TUINT32 a_uiSize) __asm__("fn_7F2BAC74");
};

#endif
