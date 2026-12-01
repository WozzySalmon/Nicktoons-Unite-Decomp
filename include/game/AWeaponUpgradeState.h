#ifndef GAME_AWEAPONUPGRADESTATE_H
#define GAME_AWEAPONUPGRADESTATE_H

#include "game/AApplication.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/ALetterBoxHudElement.h"
#include "game/ALoadingScreenState.h"
#include "game/ANTGameState.h"
#include "game/ASoundManager.h"
#include "game/ATimmyWeapon.h"
#include "game/TUnk80195710.h"
#include "game/TUnk80195958.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80196100.h"
#include "game/TUnkGUIElement.h"
#include "toshi/TMath.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"

#include "game/TUnk80195D1C.h"

class AWeaponUpgradeState;

// The GUI element made by fn_7F2AE338 (0x60 bytes). fn_7F2AE338 calls
// TUnkGUIElement's constructor (fn_7F2AC23C) and overwrites the vptr at 0x48,
// so this derives from TUnkGUIElement.
class TUnk7F2AE338 : public TUnkGUIElement {
public:
    TUnk7F2AE338() __asm__("fn_7F2AE338");
    void Unk7F2AE3F0(TINT a_iUnk) __asm__("fn_7F2AE3F0");
    void Unk7F1D6DC8();
    void Unk7F1D6ED8(TFLOAT *a_pfValue);

    TUnkGUIElement *m_pUnk4C; // 0x4C
    void *m_pUnk50;           // 0x50
    TFLOAT *m_pFloats54;      // 0x54
    TFLOAT *m_pFloats58;      // 0x58
    TINT m_iUnk5C;            // 0x5C
};

// The 0xEC-byte elements the state puts at 0x60. Base TUnkGUIElement's
// virtuals are slots 1-11; TUnk7F1CEFE4 adds slots 12-14.
class TUnk7F1CF054 : public TUnk7F1CEFE4 {
public:
    TUnk7F1CF054(AWeaponUpgradeState *a_pState) __asm__("fn_7F1CF054");

};

// The two vtable variants selected for that element: the inline constructor
// calls the external base constructor and then stores this class's vtable.
class TUnk7F1D06E4 : public TUnk7F1CF054 {
public:
    TUnk7F1D06E4(AWeaponUpgradeState *a_pState) : TUnk7F1CF054(a_pState) {}
    virtual void Unk12() __asm__("fn_7F1D0050");
    virtual TINT Unk13() __asm__("fn_7F1D06DC");
};

class TUnk7F1D0704 : public TUnk7F1CF054 {
public:
    TUnk7F1D0704(AWeaponUpgradeState *a_pState) : TUnk7F1CF054(a_pState) {}
    virtual void Unk12() __asm__("fn_7F1D035C");
    virtual TINT Unk13() __asm__("fn_7F1D06DC");
};

// The other element constructors, named after their addresses.
class TUnk7F1D41B4 : public TUnk7F1CF054 {
public:
    TUnk7F1D41B4(AWeaponUpgradeState *a_pState) __asm__("fn_7F1D41B4");
};

#include "game/TUnk7F1D4124.h"
// Free helpers in other units, named after their addresses.
void Unk7F00FE58(TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F00FE58");
void Unk7F0111E8() __asm__("fn_7F0111E8");
void Unk7F28FBE8(TFLOAT *a_pfValue) __asm__("fn_7F28FBE8");
TFLOAT Unk7F312390(TFLOAT a_fValue) __asm__("fn_7F312390");

// The weapon-upgrade menu state (0x78 bytes), a Goddard game state. Its
// virtual functions are the overrides in slots 7, 15-17, 20-21 and 24;
// the rest keep their addresses' names. The code is in
// src/game/AWeaponUpgradeState.cpp.
class AWeaponUpgradeState : public ANTGameState {
    TDECLARE_CLASS();

public:
    AWeaponUpgradeState();
    virtual ~AWeaponUpgradeState();

    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TINT Unk23();

    void Unk7F1D65A8();
    void Unk7F1D66C0();
    void Unk7F1D67F8();
    void Unk7F1D6930();
    void Unk7F1D6A58(TINT a_iUnk);
    void Unk7F1D6B78(TINT a_iUnk);

    // Stripped inline functions of this class left their strings in this
    // unit's .rodata (the four character names before TTextureFactoryHAL).
    const TCHAR *UnkStripped8009A45C() TSTRIPPED;
    const TCHAR *UnkStripped8009A464() TSTRIPPED;
    const TCHAR *UnkStripped8009A46C() TSTRIPPED;
    const TCHAR *UnkStripped8009A474() TSTRIPPED;

    TUnk7F2AE338 *m_pUnk58;   // 0x58
    TUnk7F2AE338 *m_pUnk5C;   // 0x5C
    TUnk7F1CEFE4 *m_pUnk60;   // 0x60
    TINT m_iUnk64;            // 0x64
    TINT m_iUnk68;            // 0x68: current page
    TFLOAT m_fUnk6C;          // 0x6C: upgrade meter
    TINT m_iUnk70;            // 0x70: last selected page
    TINT m_iUnk74;            // 0x74: saved HUD flags
};

inline TINT AWeaponUpgradeState::Unk23() { return 1; }

#endif
