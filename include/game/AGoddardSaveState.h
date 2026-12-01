#ifndef GAME_AGODDARDSAVESTATE_H
#define GAME_AGODDARDSAVESTATE_H

#include "game/AApplication.h"
#include "game/ANTGameState.h"
#include "toshi/TPString8.h"
#include "toshi/TString16.h"

class AGoddardSaveState;

// The input-map manager (AApplication.cpp's TUnk801956AC); GetInputMap takes
// the pooled string by value (a pointer to the caller's TPString8).
class TUnk801956AC {
public:
    static TUnk801956AC *ms_pSingleton __asm__("lbl_801956AC");
    void *GetInputMap(const TPString8 &a_rName) __asm__("FindMap__16AInputMapManagerRC9TPString8");
    // Pushes and pops the input map around a game state.
    void Unk7F02D464(void *a_pUnk) __asm__("PushInputMap__16AInputMapManagerP9AInputMap");
    void Unk7F02D4A8() __asm__("PopInputMap__16AInputMapManager");
    // AInputMapManager's string-to-ID lookups (OpenBarnyard).
    TINT GetCommandCode(const TPString8 &a_rName) __asm__("GetCommandCode__16AInputMapManagerRC9TPString8");
    TINT GetDoodadFromKey(const TPString8 &a_rName) __asm__("GetDoodadFromKey__16AInputMapManagerRC9TPString8");
};

// The number dialog (game/Unk7F014118.cpp): the answer goes to a_pAnswer.
// 0x88 bytes: both this unit and AGoddardSaveState.cpp allocate exactly
// this size in their TMalloc(0x88) before fn_7F0147DC.
class TUnk7F0147DC : public AGameState {
public:
    TUnk7F0147DC(TINT a_iText, TINT *a_pAnswer, TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F0147DC");

    // fn_7F0147DC writes these fields; the 0x78 one is a TString16.
    TUINT8 m_aPad58[4];     // 0x58..0x5B
    TINT m_aUnk5C[7];       // 0x5C..0x77
    TString16 m_oUnk78;     // 0x78..0x83
    TINT m_iUnk84;          // 0x84..0x87
};

// The save/load bases (game/Unk7F240B04.cpp and AApplication.cpp). Their
// GetClass and Delete are inherited from the real classes, so the vtable
// slots carry the originals' mangled names.
class SaveLoadSKU : public TObject {
public:
    virtual TClass *GetClass() const;
    static TClass ms_oClass;
};

class TUnk7F240BBC : public SaveLoadSKU {
public:
    virtual ~TUnk7F240BBC();
};

// The base of the two save/load menu objects (vtable slots as in
// AApplication.cpp's TUnk7F240BBCBase). Its functions are out of line.
class TUnk7F240BBCBaseGoddard : public TUnk7F240BBC {
public:
    virtual void Unk4() __asm__("fn_7F0102FC");
    virtual void Unk5() __asm__("fn_7F011534");
    virtual void Unk6() __asm__("fn_7F0103CC");
    virtual void Unk7() __asm__("fn_7F241714");
    virtual void Unk8() __asm__("fn_7F012C8C");
    virtual void Unk9() __asm__("fn_7F012CAC");
    virtual void Unk10() __asm__("fn_7F010740");
    virtual void Unk11() __asm__("fn_7F011538");
    virtual void Unk12() __asm__("fn_7F0109F4");
    virtual void Unk13() __asm__("fn_7F010AAC");
    virtual void Unk14() __asm__("fn_7F011554");
    virtual void Unk15() __asm__("fn_7F2413D8");
    virtual void Unk16() __asm__("fn_7F241088");
    virtual void Unk17() __asm__("fn_7F2410CC");
    virtual void Unk18() __asm__("fn_7F010FE0");
    virtual void Unk19() __asm__("fn_7F010F1C");
    virtual void Unk20() __asm__("fn_7F24164C");
    virtual void Unk21() __asm__("fn_7F24166C");
    virtual void Unk22() __asm__("fn_7F010AFC");
    virtual void Unk23() __asm__("fn_7F010B9C");
    virtual void Unk24() __asm__("fn_7F01155C");
    virtual void Unk25() __asm__("fn_7F011564");
    virtual void Unk26() __asm__("fn_7F012EBC");
    virtual void Unk27() __asm__("fn_7F012DD4");
    virtual void Unk28() __asm__("fn_7F241194");
    virtual void Unk29() __asm__("fn_7F2411E0");
    virtual void Unk30() __asm__("fn_7F24122C");
    virtual void Unk31() __asm__("fn_7F2412EC");
    virtual void Unk32() __asm__("fn_7F241338");
    virtual void Unk33() __asm__("fn_7F241384");
    virtual void Unk34() __asm__("fn_7F24128C");
    virtual void Unk35() __asm__("Unk34__8SaveLoad"); // SaveLoad::Unk34, inherited
    virtual void Unk36() __asm__("fn_7F2413D0");
};

class TUnk7F240BBCGoddard : public TUnk7F240BBCBaseGoddard {
public:
    TUnk7F240BBCGoddard(TUnk7F240314 *a_pMemory, TINT a_iUnk) __asm__("fn_7F240BBC");
    TINT m_aUnk[0xAC / 4 - 1]; // 0x4..0xA8
};

// The slot list the save state pushes while it is saving (0xB4 bytes).
class TUnk7F1D7108 : public TUnk7F240BBCGoddard {
public:
    TUnk7F1D7108(AGoddardSaveState *a_pState, TUnk7F240314 *a_pMemory) __asm__("fn_7F1D7108");
    virtual ~TUnk7F1D7108();
    virtual void Unk17() __asm__("fn_7F1D715C");

    AGoddardSaveState *m_pUnkAC;
    TUnk7F240314 *m_pUnkB0;
};

// The menu that asks where to save (0xB4 bytes, constructor fn_7F00F70C).
// 0xB4 bytes: the slot-select state's TMalloc(0xB4) before fn_7F00F70C
// proves this size; the members beyond the parent are not read here.
class TUnk7F00F70C : public TUnk7F240BBCGoddard {
public:
    // Code in game/Unk7F00F70C.cpp: *a_pAnswer becomes 1, 2 (result -8) or
    // 0 when the base is done.
    TUnk7F00F70C(TINT *a_pAnswer, TUnk7F240314 *a_pMemory);
    virtual ~TUnk7F00F70C();
    virtual void Unk17();

    TINT *m_pAnswerAC;        // 0xAC
    TUnk7F240314 *m_pMemoryB0;// 0xB0
};

class TUnk7F00D59C;

// The object the main menu's save/load screen (TUnk7F00D59C) opens for
// its save entry (0xB4 bytes, game/Unk7F00F598.cpp): when the base is
// done, the screen goes to the step for its result, or (result 1) to the
// save screen TUnk7F00F7F0.
class TUnk7F00F598 : public TUnk7F240BBCGoddard {
public:
    TUnk7F00F598(TUnk7F00D59C *a_pScreen, TUnk7F240314 *a_pMemory);
    virtual void Unk17();
    virtual ~TUnk7F00F598();

    TUnk7F00D59C *m_pScreen;   // 0xAC
    TUnk7F240314 *m_pMemory;   // 0xB0
};

// The state that saves and loads a Goddard game (0x6C bytes). Its own
// functions keep their addresses' names. The code is in
// src/game/AGoddardSaveState.cpp.
class AGoddardSaveState : public ANTGameState {
    TDECLARE_CLASS();

public:
    AGoddardSaveState() __asm__("fn_7F1D72D8");
    virtual ~AGoddardSaveState();

    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent) __asm__("fn_7F1D778C");
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime) __asm__("fn_7F1D74D8");
    virtual void OnInsertion() __asm__("fn_7F1D7744");
    virtual void OnRemoval() __asm__("fn_7F1D7764");
    virtual void OnActivate() __asm__("fn_7F1D7784");
    virtual void OnDeactivate() __asm__("fn_7F1D7788");

    void Unk7F1D73C0() __asm__("fn_7F1D73C0");
    void Unk7F1D7474(TINT a_iStep) __asm__("fn_7F1D7474");
    void Unk7F1D7494() __asm__("fn_7F1D7494");
    void Unk7F1D77BC(TINT a_iUnk) __asm__("fn_7F1D77BC");

    TINT m_iStep;                 // 0x58
    TUnk7F240314 *m_pUnk5C;       // 0x5C
    TINT m_iUnk60;                // 0x60
    TINT m_iUnk64;                // 0x64
    TINT m_iUnk68;                // 0x68
};

#endif
