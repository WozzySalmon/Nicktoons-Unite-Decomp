#ifndef GAME_ASOUNDBANK_H
#define GAME_ASOUNDBANK_H

#include "toshi/TPString8.h"
#include "toshi/T2Map.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/PPropertyReader.h"

// One sound of a bank (0x18 bytes): what the bank's "Wave" property says.
struct ASoundBankEntry {
    ASoundBankEntry() : m_uiFlags(0), m_iFrequency(0x5622), m_fLength(0.0f), m_iHandle(0), m_iIndex(-1) {}

    TUINT32 m_uiFlags;      // 0x0 (bit 0: streamed, bit 1: ..., bit 2: loaded, bit 3: playing)
    TPString8 m_strName;    // 0x4
    TINT m_iFrequency;      // 0x8
    TFLOAT m_fLength;       // 0xC
    TINT m_iHandle;         // 0x10, the FMOD sample or stream
    TINT m_iIndex;          // 0x14
};

// A sound bank (0x34 bytes): the sounds of one "Bank_<name>.trb" file. Its
// subclasses load them from a directory, a file or a stream.
class ASoundBank {
public:
    typedef T2Map<TPString8, TINT, TPString8::Comparator> NameMap;

    ASoundBank(const TPString8 &a_rName, const TPString8 &a_rPath, TINT a_iStream);
    virtual TINT LoadSounds() = 0;
    virtual TINT UnloadSounds() = 0;
    virtual TINT GetHandle(TINT a_iIndex, TINT a_iUnk);
    virtual void Release(TINT a_iIndex) {}
    virtual ~ASoundBank();

    static ASoundBank *LoadBank(const TString8 &a_rName, TINT a_iUnk) __asm__("fn_7F042E44");
    static ASoundBank *Find(const TPString8 &a_rName);
    static void DestroyAll();
    static void Destroy(ASoundBank *a_pBank);
    static ASoundBank *Create(const TPString8 &a_rName, const TPString8 &a_rLibrary, const TPString8 &a_rType, const TPString8 &a_rPath);

    TINT FindIndex(const TPString8 &a_rName);
    void ReadEntries(PProperties *a_pProperties, TINT a_iUnk) __asm__("fn_7F043B1C");

    ASoundBankEntry &GetEntry(TINT a_iIndex);
    // The handle, loaded through the virtual GetHandle when there is none.
    TINT LoadHandle(TINT a_iIndex, TINT a_iUnk);
    TINT GetRawHandle(TINT a_iIndex);
    TINT GetIndex(TINT a_iIndex);
    TPString8 *GetName(TINT a_iIndex);
    TINT GetFrequency(TINT a_iIndex);
    TFLOAT GetLength(TINT a_iIndex);
    void SetMemory(TINT a_iIndex);
    void SetStream(TINT a_iIndex);

    typedef T2Map<TPString8, ASoundBank *, TPString8::Comparator> BankMap;
    typedef T2DynamicVector<ASoundBankEntry> EntryVector;

    // The banks by name, and the text a bank's extension gets when it has none.
    static BankMap ms_oBanks __asm__("lbl_800E8F3C");
    static TString8 ms_strExtension __asm__("lbl_800E8F30");

    TPString8 m_strName;        // 0x0
    TPString8 m_strPath;        // 0x4
    TPString8 m_strExtension;   // 0x8
    TINT m_iStream;             // 0xC
    ASoundBankEntry *m_pEntries; // 0x10
    TINT m_iFSB;               // 0x14, the FMOD sound bank file
    NameMap m_oNames;           // 0x18
};

// Defined in this order so that game/Unk7F044684.cpp writes the vtables in
// the original's order (ProDG writes them in reverse definition order).

// Opens a bank's sounds from a stream file.
class ASoundBankFile : public ASoundBank {
public:
    virtual ~ASoundBankFile();
    ASoundBankFile(const TPString8 &a_rName, const TPString8 &a_rPath);
    virtual TINT LoadSounds();
    virtual TINT UnloadSounds();
};

class ASoundBankStream : public ASoundBank {
public:
    virtual ~ASoundBankStream();
    ASoundBankStream(const TPString8 &a_rName, const TPString8 &a_rPath);
    virtual TINT LoadSounds();
    virtual TINT UnloadSounds();
};

// Opens each sound from its file when it is first used. Nothing creates it:
// the constructor isn't in the binary, so it is only declared.
class ASoundBankSamples : public ASoundBank {
public:
    ASoundBankSamples(const TPString8 &a_rName, const TPString8 &a_rPath);
    virtual ~ASoundBankSamples();
    virtual TINT LoadSounds();
    virtual TINT UnloadSounds();
    virtual TINT GetHandle(TINT a_iIndex, TINT a_iUnk);
    virtual void Release(TINT a_iIndex);
};

// Loads each sound from its own file in a directory (0x34 bytes; the code is
// in game/Unk7F044684.cpp).
class ASoundBankDir : public ASoundBank {
public:
    virtual ~ASoundBankDir();
    ASoundBankDir(const TPString8 &a_rName, const TPString8 &a_rPath);
    virtual TINT LoadSounds();
    virtual TINT UnloadSounds();
};

#endif
