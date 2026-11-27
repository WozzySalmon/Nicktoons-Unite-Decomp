#ifndef TOSHI_TTSF_H
#define TOSHI_TTSF_H

#include "toshi/Defines.h"

class TFile;

// A four-character tag as the files store it: the first character in the
// low byte.
#define TFOURCC(A, B, C, D) \
    ((TUINT32)(A) | ((TUINT32)(B) << 8) | ((TUINT32)(C) << 16) | ((TUINT32)(D) << 24))

enum Endianess {
    Endianess_Little,
    Endianess_Big,
};

// Byte swaps. A macro, not an inline function: the original's code keeps the
// low byte's zero-extension and its shift apart (clrlwi, then slwi), which
// GCC only gives when the 16-bit shift is on the expression itself. The
// high half must be a 16-bit local, and the halves ORed in this order.
#define SWAP16(X) ((TUINT8)((X) >> 8) | (TUINT16)((TUINT16)(TUINT8)(X) << 8))

inline TUINT32 SWAP32(TUINT32 a_uiValue)
{
    TUINT16 uiHigh = a_uiValue >> 16;
    return SWAP16(uiHigh) | ((TUINT32)SWAP16(a_uiValue) << 16);
}

class TFORM {
public:
    TUINT32 m_uiUnk;
};

// Toshi's tagged file format ("TSFL" little-endian, "TSFB" big-endian):
// hunks with a tag and a size, nested in forms. As in OpenBarnyard (TTSF.h,
// in TTRB.h there), but the form stack holds 32 entries of 0xC bytes. The
// code is in src/toshi/TTSF.cpp.
class TTSF {
public:
    struct Header {
        TUINT32 m_uiMagic;    // 0x0
        TUINT32 m_uiFileSize; // 0x4
    };

    struct FileInfo {
        TUINT32 m_uiFileStartOffset; // 0x0
        TUINT32 m_uiFileSize;        // 0x4
        TUINT32 m_uiUnk8;            // 0x8
    };

    struct Hunk {
        TUINT32 m_uiName; // 0x0
        TUINT32 m_uiSize; // 0x4
    };

    // Converts a value read from the file to the machine's byte order.
    TUINT32 ConvertEndian32(TUINT32 a_uiValue) const
    {
        if (m_eEndianess != Endianess_Big)
            a_uiValue = SWAP32(a_uiValue);
        return a_uiValue;
    }

    TINT m_eEndianess; // 0x0
    TFile *m_pFile;    // 0x4
};

class TTSFI : public TTSF {
public:
    TTSFI();
    ~TTSFI();

    TUINT32 Open(const TCHAR *a_szFilePath);
    TUINT32 Open(TFile *a_pFile);
    void Close();
    TUINT8 ReadHunk();
    TUINT8 ReadFORM(TFORM *a_pForm);
    TUINT8 ReadHunkData(void *a_pDst);
    TUINT32 ReadAlignmentPad();
    // Returns the number of bytes read.
    TUINT32 ReadRaw(void *a_pDst, TUINT32 a_uiSize);
    TINT ReadCompressed(void *a_pBuffer, TUINT32 a_uiSize);
    TUINT8 SkipHunk();

    const Hunk &GetCurrentHunk() const { return m_oCurrentHunk; }
    TBOOL IsCurrentHunk(TUINT32 a_uiName) const { return m_oCurrentHunk.m_uiName == a_uiName; }
    TUINT32 PushForm();
    TUINT32 PopForm();

    TUINT32 m_uiFileInfoCount;  // 0x8
    FileInfo m_aFileInfo[32];   // 0xC
    Header m_oHeader;           // 0x18C
    TUINT32 m_uiMagic;          // 0x194
    Hunk m_oCurrentHunk;        // 0x198
    // Set while the file was given to Open: Close then doesn't destroy it.
    TBOOL m_bExternalFile;      // 0x1A0
    TUINT32 m_uiReadPos;        // 0x1A4
};

#endif
