#ifndef TOSHI_TFILE_H
#define TOSHI_TFILE_H

#include "toshi/Defines.h"

class TString8;

enum TSEEK {
    TSEEK_SET,
    TSEEK_CUR,
    TSEEK_END,
};

// Toshi's file (OpenBarnyard's TFile): only the parts the code here uses.
// The class has 4 bytes of data before its vtable pointer, so the virtual
// functions are called through the pointer at 0x4. Its code is in other
// units (around fn_7F29B914), not decompiled yet.
class TFile {
public:
    virtual TUINT Read(void *a_pDst, TUINT a_uiSize) = 0;         // vtable 0x8
    virtual TUINT Write(const void *a_pSrc, TUINT a_uiSize) = 0;  // vtable 0x10
    virtual TBOOL Seek(TINT a_iOffset, TSEEK a_eOrigin = TSEEK_CUR) = 0; // vtable 0x18
    virtual TUINT Tell() = 0;                                     // vtable 0x20

    // Opens a file (a_iMode 1 is reading) and closes it.
    static TFile *Create(const TString8 &a_rFileName, TINT a_iMode) __asm__("fn_7F29B914");
    void Destroy() __asm__("fn_7F29B96C");

    void *m_pFileSystem; // 0x0
};

#endif
