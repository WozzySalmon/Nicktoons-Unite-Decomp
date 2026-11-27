#ifndef TOSHI_TTRB_H
#define TOSHI_TTRB_H

#include "toshi/TTSF.h"

// Toshi's relocatable binary (a "TRBF" form in a TSF file): sections, the
// relocations between them and a symbol table. As in OpenBarnyard. The code
// is in src/toshi/TTRB.cpp.
class TTRB {
public:
    typedef TUINT8 ERROR;
    enum {
        ERROR_OK = 0,
        ERROR_NO_HEADER = 1,
        ERROR_NOT_TRBF = 2,
        ERROR_PARSE_ERROR = 3,
        ERROR_WRONG_MAGIC = 4,
        ERROR_FORM_MAGIC = 5,
        ERROR_NO_FILE = 6,
        ERROR_NOT_TRB = 7,
        ERROR_NO_FILEINFO_ON_STACK = 8,
    };

    typedef TUINT8 AllocType;
    enum {
        AllocType_Header,
        AllocType_Data,
        AllocType_Symbols,
    };

    typedef void *(*t_MemoryFuncAlloc)(AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData);
    typedef void (*t_MemoryFuncDealloc)(AllocType a_eType, void *a_pMem, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData);

    struct SecInfo {
        TINT16 m_iUnused;    // 0x0
        TINT16 m_iAlignment; // 0x2: 0 means 32
        TUINT32 m_uiSize;    // 0x4
        void *m_pData;       // 0x8
        TUINT32 m_uiUnk2;    // 0xC
    };

    struct Header {
        TUINT32 m_uiVersion;     // 0x0
        TINT32 m_iSectionCount;  // 0x4
    };

    struct RELCEntry {
        TINT16 m_iHDRX1;    // 0x0: the section of the pointer
        TINT16 m_iHDRX2;    // 0x2: the section it points into
        TUINT32 m_uiOffset; // 0x4: the pointer's offset in HDRX1
    };

    struct TTRBSymbol {
        TINT16 m_iHDRX;         // 0x0
        TINT16 m_iNameOffset;   // 0x2
        TUINT16 m_uiPadding;    // 0x4
        TUINT16 m_uiNameHash;   // 0x6
        TUINT32 m_uiDataOffset; // 0x8
    };

    struct SYMB {
        TINT32 m_iSymbCount;
    };

    TTRB();
    ~TTRB();

    ERROR Load(const TCHAR *a_szFilePath, TUINT32 a_uiUnknown);
    ERROR Load(TFile *a_pFile, TUINT32 a_uiUnknown);
    void Close();
    // a_pForm isn't used (Load passes the file's magic, as in OpenToshi).
    TBOOL ProcessForm(TTSFI &a_rTTSF, TFORM *a_pForm);
    void DeleteSymbolTable();
    static TUINT16 HashString(const TCHAR *a_szString);
    SecInfo *GetSectionInfoList() const;
    SecInfo *GetSectionInfo(TINT a_iIndex) const;
    TTRBSymbol *GetSymbol(TINT a_iIndex) const;
    TINT GetSymbolIndex(const TCHAR *a_szSymbolName);
    TTRBSymbol *GetSymbol(const TCHAR *a_szSymbolName);
    const TCHAR *GetSymbolName(TTRBSymbol *a_pSymbol) const;
    void *GetSymbolAddress(TTRBSymbol &a_rSymbol);
    void *GetSymbolAddress(const TCHAR *a_szSymbolName);
    void SetMemoryFunctions(t_MemoryFuncAlloc a_fnAlloc, t_MemoryFuncDealloc a_fnDealloc, void *a_pUserData);
    static TUINT32 GetHeaderSize(TUINT32 a_uiCount);
    static TUINT32 GetSymbolTableSize(TUINT32 a_uiCount);

    // The defaults SetMemoryFunctions gets in the constructor.
    static t_MemoryFuncAlloc s_cbDefAllocator __asm__("lbl_80196054");
    static t_MemoryFuncDealloc s_cbDefDeallocator __asm__("lbl_80196058");
    static void *s_pDefAllocatorUserData __asm__("lbl_8019605C");

    TTSFI m_oTTSFI;                       // 0x0
    TUINT32 m_uiUnk;                      // 0x1A8
    Header *m_pHeader;                    // 0x1AC
    SYMB *m_pSYMB;                        // 0x1B0
    t_MemoryFuncAlloc m_fnMemAllocator;   // 0x1B4
    t_MemoryFuncDealloc m_fnMemDeallocator; // 0x1B8
    void *m_pMemUserData;                 // 0x1BC
};

#endif
