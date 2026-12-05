#ifndef GAME_AGODDARDSLOTSELECT_H
#define GAME_AGODDARDSLOTSELECT_H

#include "game/ANTGameState.h"
#include "game/AGoddardSaveState.h"
#include "game/TUnkGUIElement.h"
#include "game/TUnk801956C0.h"
#include "game/ALetterBoxHudElement.h"
#include "toshi/T2Locale.h"
#include "game/ALoadingScreenState.h"
#include "game/TUnk7F0124B0.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk7F20EFA4.h"
#include "game/AApplication.h"

class PPropertyValue;
class TUnk7F2AECAC;
class TUnk7F00F70C;

class TUnk7F0147DC;
class TUnk7F240314;

// The callback record written by fn_7F1D8838 and passed to fn_7F20F8C4.
class TUnk7F1D8838Data {
public:
    class AGoddardSlotSelect *m_pOwner; // 0x0
    TINT m_iIndex;                      // 0x4
};

typedef void (*TUnk7F1D8838CallbackFn)(TUnk7F1D8838Data *);
void Unk7F20F8C4(TUnk7F20EFA4 *a_pMenu, void *a_p0, TUnk7F1D8838CallbackFn a_pCallback, TUnk7F1D8838Data *a_pData) __asm__("Unk7F20F8C4__12TUnk7F20EFA4PC12TUnk7F1D7E78PFPv_vPv");

// The save-slot selection state of a Goddard game (0x354 bytes). Its code is
// in src/game/AGoddardSlotSelect.cpp. The overrides take their names from
// AGameState; the others are named after their addresses.
class AGoddardSlotSelect : public ANTGameState {
    TDECLARE_CLASS();

public:
    AGoddardSlotSelect();
    virtual ~AGoddardSlotSelect();

    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnActivate();
    virtual void OnDeactivate();

    // An inline member the original linker removed: its "" is the four
    // zero bytes after "bad_alloc" in this unit's .rodata.
    const TCHAR *UnkStripped() TSTRIPPED;

    void Unk7F1D7B78(AGoddardSaveState *a_pState, TUnk7F240314 *a_pMemory);
    void Unk7F1D8740();
    void Unk7F1D8778();

    TINT m_iUnk58;                    // 0x58
    TINT m_iAnswer5C;                 // 0x5C
    TUnk7F240314 *m_pUnk60;           // 0x60
    TINT m_iSlot64;                   // 0x64
    TUINT8 m_aUnk68[0xC0];            // 0x68
    TUnk7F1D8838Data m_aCallback[3];      // 0x128
    AGoddardSaveState *m_pState140;   // 0x140
    TINT m_iStep144;                  // 0x144
    TUnk7F20EFA4 *m_pMenu148;         // 0x148
    TUnkGUIElement *m_pElement14C;    // 0x14C
    TUnk7F0124B0 m_oProp150;          // 0x150
    TUnk7F0124B0 m_oProp1D0;          // 0x1D0
    TUnk7F0124B0 m_oProp250;          // 0x250
    TUnk7F0124B0 m_oProp2D0;          // 0x2D0
    TINT m_iUnk350;                   // 0x350
};

inline const TCHAR *AGoddardSlotSelect::UnkStripped() { return ""; }

#endif
