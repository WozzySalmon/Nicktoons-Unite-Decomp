#ifndef GAME_TUNK7F0154C0_H
#define GAME_TUNK7F0154C0_H

#include "game/AHudElement.h"
#include "toshi/T2DList.h"
#include "toshi/TMemory.h"
#include "toshi/TSingleton.h"

// The HUD element manager at AApplication+0x54 (AApplication.h's
// TUnk7F0154C0, AGameState.cpp's TUnk80195660): 0x10 bytes, the TSingleton
// base at 0, the element list at 4 and the vtable pointer at 0xC. Its
// methods keep AApplication.h's names, or their addresses where the
// header has none. The code is in src/game/Unk7F0154C0.cpp.
class TUnk7F0154C0 : public TSingleton<TUnk7F0154C0> {
public:
    TUnk7F0154C0();
    virtual ~TUnk7F0154C0();

    TBOOL Init();
    void Shutdown();
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F0155D8");
    bool IsReady();
    // AGameState.cpp's names for the two functions that attach and detach
    // one of its message boxes.
    TBOOL AddMessageBox(AHudElement *a_pMessageBox);
    void RemoveMessageBox(AHudElement *a_pMessageBox);

    // The out-of-line copies of T2DList<AHudElement>'s Begin, End and
    // PushBack (their mangled instances are named fn_ in the original).
    static T2DList<AHudElement>::Iterator Begin(const T2DList<AHudElement> *a_pList);
    static T2DList<AHudElement>::Iterator End(const T2DList<AHudElement> *a_pList);
    static void PushBack(T2DList<AHudElement> *a_pList, AHudElement *a_pElement);

    T2DList<AHudElement> m_List; // 0x4
};

#endif
