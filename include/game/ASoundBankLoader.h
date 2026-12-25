#ifndef GAME_ASOUNDBANKLOADER_H
#define GAME_ASOUNDBANKLOADER_H

#include "toshi/T2DynamicVector.h"
#include "game/TStaticSingleton.h"

class TStringPools;

// A sound the preloader keeps: the sound bank (as the sound manager
// returns it) and 1 when it is a wave bank, 0 when it is a sound bank.
struct APreloadedSound {
    APreloadedSound() {}
    APreloadedSound(void *a_pBank, TINT a_iFlag) : m_pBank(a_pBank), m_iFlag(a_iFlag) {}
    // Two entries are equal when they hold the same bank.
    TBOOL operator==(const APreloadedSound &a_rOther) const { return m_pBank == a_rOther.m_pBank; }

    void *m_pBank; // 0x0
    TINT m_iFlag;  // 0x4
};

// The sound loader at ASoundBankLoader::ms_pSingleton (0x38 bytes): it loads the sound banks
// a level asks for and remembers them, so that they can be freed together.
// The code is in game/AGUIAnimatedPicture.cpp.
class ASoundBankLoader : public TStaticSingletonCleared<ASoundBankLoader> {
public:
    typedef T2DynamicVector<APreloadedSound> Vector;

    ASoundBankLoader();
    virtual ~ASoundBankLoader();

    static ASoundBankLoader *ms_pSingleton __asm__("_16ASoundBankLoader.ms_pSingleton");

    // Remembers a bank (once).
    void AddLevelBank(void *a_pBank, TINT a_iFlag);
    void AddCommonBank(void *a_pBank);
    // Load the named banks and remember them in the first / second list.
    void LoadLevelBanks(const TCHAR **a_ppNames, TINT a_iCount);
    void LoadCommonBanks(const TCHAR **a_ppNames, TINT a_iCount);
    // Unload the banks of the first / second list (and empty it for 1).
    void UnloadLevelBanks(TINT a_iClear);
    void UnloadCommonBanks(TINT a_iClear);
    // A stand-in for a function the original linker removed: it used the
    // vector's Size before the other vector functions, so the Size
    // instance comes right after Clear (it returned the first list's size).
    TINT UnkStripped() TSTRIPPED;

    Vector m_oLevelBanks;  // 0x4: loaded for a level
    Vector m_oCommonBanks; // 0x1C
};

#endif
