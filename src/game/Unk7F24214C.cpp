// Unit 0x7F24214C-0x7F24272C: TUnk7F24214C, the memory-card job that looks
// for the save file and the free space (include/game/TUnk7F24187C.h).
#include <new>
#include "game/TUnk7F24187C.h"
#include "game/SaveLoadSKU.h"
// The menu header's L"" is the 4 bytes after "bad_alloc" in the .rodata.
#include "game/TUnk7F20EFA4.h"

// A memory-card file's handle (Nintendo's CARDFileInfo).
struct TUnk7F24214CFile {
    TINT m_iChannel;   // 0x0
    TINT m_iFileNo;    // 0x4
    TINT m_iOffset;    // 0x8
    TINT m_iLength;    // 0xC
    TUINT16 m_uiBlock; // 0x10
};

extern "C" {
// The memory-card library (Nintendo's SDK): open and close a file, and read
// the free bytes and file entries.
TINT fn_80034C50(TINT a_iChannel, const TCHAR *a_szFileName, TUnk7F24214CFile *a_pFile);
TINT fn_80034D6C(TUnk7F24214CFile *a_pFile);
TINT fn_80031E28(TINT a_iChannel, TINT *a_piBytesFree, TINT *a_piFilesFree);
}

// The memory card file's name (game/SaveLoadSKU.cpp).
extern const TCHAR *g_szSaveFileName __asm__("lbl_80195F24");
// The free bytes a new save file needs (defined at the end of the file, so
// the compiler loads it instead of using the number).
extern const TINT g_iSaveFileBytes;

TUnk7F24214C::TUnk7F24214C()
{
}

GCSaveLoadState *TUnk7F24214C::Unk27(TFLOAT a_fDeltaTime)
{
    TUnk7F24214CFile oFile;

    GCSaveLoadState::Unk27(a_fDeltaTime);

    m_pSKU->m_iUnk98 = -1;
    m_pSKU->m_iUnmountResult = fn_80034C50(0, g_szSaveFileName, &oFile);
    if (m_pSKU->m_iUnmountResult == 0) {
        m_pSKU->m_iUnk98 = oFile.m_iFileNo;
        m_pSKU->m_iUnmountResult = fn_80034D6C(&oFile);
    }
    if (m_pSKU->m_iUnmountResult != 0 && m_pSKU->m_iUnmountResult != -4) {
        switch (m_pSKU->m_iMode) {
        case 0:
        case 1:
            m_pSKU->m_iResult = -6;
            delete this;
            return new TUnk7F24359C(0);
        case 5:
        case 6:
            m_pSKU->m_iResult = -6;
            delete this;
            return new TUnk7F2441E0(0, 1);
        case 2:
        case 3:
        case 4:
            m_pSKU->m_iResult = -6;
            delete this;
            return new TUnk7F24359C(0);
        }
    }

    m_pSKU->m_iUnk9C = 0;
    m_pSKU->m_iUnkA0 = 0;
    m_pSKU->m_iUnmountResult = fn_80031E28(0, &m_pSKU->m_iUnk9C, &m_pSKU->m_iUnkA0);

    switch (m_pSKU->m_iMode) {
    case 0:
    case 1:
        if (m_pSKU->m_iUnmountResult != 0) {
            m_pSKU->m_iResult = -6;
            delete this;
            return new TUnk7F24359C(0);
        } else if (m_pSKU->m_iUnk98 >= 0) {
            delete this;
            return new TUnk7F243160();
        } else if (m_pSKU->m_iUnk9C < g_iSaveFileBytes || m_pSKU->m_iUnkA0 <= 0) {
            m_pSKU->m_iResult = -4;
            delete this;
            return new TUnk7F243808(0x3BD, 1, 0, 0);
        } else {
            m_pSKU->m_iResult = -2;
            delete this;
            return TNULL;
        }
    case 5:
    case 6:
        if (m_pSKU->m_iUnmountResult != 0) {
            m_pSKU->m_iResult = -6;
            delete this;
            return new TUnk7F2441E0(0, 1);
        } else if (m_pSKU->m_iUnk98 >= 0) {
            delete this;
            return new TUnk7F243BF8(0);
        } else if (m_pSKU->m_iUnk9C < g_iSaveFileBytes || m_pSKU->m_iUnkA0 <= 0) {
            m_pSKU->m_iResult = -4;
            delete this;
            return new TUnk7F243808(0x3C6, 0, 0, 0);
        } else {
            delete this;
            return new TUnk7F243BF8(1);
        }
    case 2:
        if (m_pSKU->m_iUnmountResult != 0) {
            m_pSKU->m_iResult = -6;
            delete this;
            return new TUnk7F24359C(0);
        } else if (m_pSKU->m_iUnk98 >= 0) {
            delete this;
            return new TUnk7F243160();
        } else if (m_pSKU->m_iUnk9C < g_iSaveFileBytes || m_pSKU->m_iUnkA0 <= 0) {
            m_pSKU->m_iResult = -4;
            delete this;
            return new TUnk7F243808(0x3C6, 0, 0, 1);
        } else {
            m_pSKU->m_iResult = -2;
            delete this;
            return TNULL;
        }
    case 3:
        if (m_pSKU->m_iUnmountResult != 0) {
            m_pSKU->m_iResult = -6;
            delete this;
            return new TUnk7F24359C(0);
        } else if (m_pSKU->m_iUnk98 >= 0) {
            delete this;
            return new TUnk7F243160();
        } else if (m_pSKU->m_iUnk9C < g_iSaveFileBytes || m_pSKU->m_iUnkA0 <= 0) {
            m_pSKU->m_iResult = -4;
            delete this;
            return new TUnk7F243808(0x3C6, 0, 1, 0);
        } else {
            m_pSKU->m_iResult = -2;
            delete this;
            return TNULL;
        }
    case 4:
        if (m_pSKU->m_iUnmountResult != 0) {
            m_pSKU->m_iResult = -6;
            delete this;
            return new TUnk7F24359C(0);
        } else if (m_pSKU->m_iUnk98 >= 0) {
            delete this;
            return new TUnk7F243160();
        } else {
            m_pSKU->m_iResult = -2;
            delete this;
            return new TUnk7F243808(0x3CB, 0, 1, 0);
        }
    }
    return this;
}

TUnk7F24214C::~TUnk7F24214C()
{
}

const TINT g_iSaveFileBytes = 0x4000;
