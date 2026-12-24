#ifndef GAME_TUNK80195DE0_H
#define GAME_TUNK80195DE0_H

#include "game/T2GUIElement.h"
#include "toshi/T2Array.h"
#include "toshi/TArray.h"
#include "toshi/TSortedArray.h"
#include "toshi/TSingleton.h"

class T2GUITextureSection;

// A character's two texture section names (the second is its "bad" look).
struct TUnk80195DE0Names {
    TUnk80195DE0Names() {}
    TUnk80195DE0Names(const TCHAR *a_szName, const TCHAR *a_szName2) : m_szName(a_szName), m_szName2(a_szName2) {}

    const TCHAR *m_szName;  // 0x0
    const TCHAR *m_szName2; // 0x4
};

// The HUD's icon tables: texture section names by key.
typedef TKeyedArray<TINT, const TCHAR *> TUnk80195DE0Icons;
typedef TKeyedArray<TINT, TUnk80195DE0Names> TUnk80195DE0Icons2;

// The in-game HUD's manager (0x44 bytes, constructor fn_7F205A24, code in
// game/TUnk80195DE0.cpp; vtable lbl_800A37E8 after its data). AApplication
// creates it. Its two roots (0x24 and 0x28) hang under the GUI system's
// root element.
class TUnk80195DE0 : public TSingleton<TUnk80195DE0> {
public:
    // 13 instructions off (the order of the member stores and the GUI
    // system's load), so it keeps its label.
    TUnk80195DE0() __asm__("fn_7F205A24");
    void Update(TFLOAT a_fDeltaTime);
    virtual ~TUnk80195DE0();
    // Fill the icon tables (not written yet).
    void InitWeaponIcons() __asm__("fn_7F205DE8");
    // Written, not matching (see docs/unit_notes.md).
    void InitCharacterIcons() __asm__("fn_7F208C7C");
    // TTRUE while a fly-through state is on.
    TBOOL IsFlyThroughPlaying();
    // Scales the HUD's root (0x24), and moves it.
    void ScaleRoot(TFLOAT a_fScale);
    void MoveRoot(TFLOAT a_fX, TFLOAT a_fY);
    // Texture sections of the HUD's icon tables (sorted by key): the name
    // in 0x4's table, and the first and second names in 0x14's.
    T2GUITextureSection *GetWeaponIcon(TINT a_iKey) __asm__("fn_7F20992C");
    T2GUITextureSection *GetCharacterIcon(TINT a_iKey) __asm__("fn_7F209A9C");
    T2GUITextureSection *GetCharacterBadIcon(TINT a_iKey) __asm__("fn_7F209C0C");

    // 0x0: the singleton base
    TUnk80195DE0Icons m_oUnk04;  // 0x4
    TUnk80195DE0Icons2 m_oUnk14; // 0x14
    T2GUIElement *m_pUnk24;        // 0x24: the HUD's root
    T2GUIElement *m_pUnk28;        // 0x28
    TFLOAT m_fUnk2C;                 // 0x2C: time to the next flash
    T2Array<TINT, 4> m_aiUnk30; // 0x30: each player's energy bar is flashing
};

// The HUD's colour and player-name helpers (code in game/TUnk80195DE0.cpp).
TINT BlendColour(TUINT32 a_uiColour, TUINT32 a_uiTarget, TUINT32 *a_puiOut, TINT a_iAlpha, TFLOAT a_fStep);
TINT IsSameColour(TUINT32 a_uiColour1, TUINT32 a_uiColour2, TINT a_iAlpha);
const TWCHAR *GetPlayerName(TINT a_iPlayer);
const TWCHAR *GetCharacterName(TINT a_iPlayer);

#endif
