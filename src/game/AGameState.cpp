// Unit 0x7F010164-0x7F0115C4 (was game/Unk7F010164.cpp): AGameState
// (include/game/AGameState.h) and T2DList<AGameState>'s template copies.

#include <new>
// Nothing here uses it, but the original's .rodata has its
// "[ERROR] %s is to long..." after "bad_alloc", so the file includes it or a
// header that does.
#include "toshi/TRenderName.h"
#include "toshi/TColor.h"
#include "game/AGameState.h"

// The classes AGameState uses, named after their constructors or their
// instance pointers, with only what it uses.

// A GUI element (OpenBarnyard's T2GUIElement): its vtable pointer comes
// after its first 0x48 bytes.
class TUnkGUIElement {
public:
    // Takes the element out of its parent's list.
    void Unk7F2AC218() __asm__("fn_7F2AC218");
    void AddChildHead(TUnkGUIElement *a_pChild) __asm__("fn_7F2AC354");
    // Inline: SetColourIndex loads the element once and shares the store.
    void SetFlag(TUINT32 a_uiFlag, TBOOL a_bSet)
    {
        if (a_bSet == TTRUE)
            m_uiFlags |= a_uiFlag;
        else
            m_uiFlags &= ~a_uiFlag;
    }

    TUINT8 m_aUnk00[0x8];
    TUnkGUIElement *m_pParent; // 0x8
    TUINT8 m_aUnk0C[0x20];
    TINT m_iUnk2C;             // 0x2C
    TINT m_iUnk30;             // 0x30
    TUINT8 m_aUnk34[0xC];
    TUINT32 m_uiFlags;         // 0x40
    TUINT32 m_uiUnk44;         // 0x44

    virtual ~TUnkGUIElement();
    virtual void Unk1();
    virtual void Unk2();
    virtual void Unk3();
    virtual void Unk4();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void Unk6();
    virtual void Unk7();
    virtual void Unk8();
    virtual void Unk9();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void SetVisible(TBOOL a_bVisible);
};

// The rectangle over the screen (0xC8 bytes).
class TUnk7F038C88 : public TUnkGUIElement {
public:
    TUnk7F038C88() __asm__("fn_7F038C88");
    void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight) __asm__("fn_7F038D1C");

    TUINT8 m_aUnk4C[0x48];
    TUINT32 m_uiColour; // 0x94
    TUINT8 m_aUnk98[0x30];
};

// Kept in lbl_80196140 (as in AApplication.cpp): the root GUI element is at 0x4.
class TUnk7F2BA68C {
public:
    void *m_pUnk00;
    TUnkGUIElement *m_pRootElement; // 0x4
};
extern TUnk7F2BA68C *lbl_80196140;

// The GUI system (TUnk7F034AE8::Apply uses it too).
class TUnk801956D8 {
public:
    TUINT8 m_aUnk00[0xCC];
    TUnkGUIElement *m_pUnkCC; // 0xCC
    static TUnk801956D8 *ms_pSingleton __asm__("lbl_801956D8");
};

// The message box (0x2F8 bytes).
class TUnk7F215A70 : public TObject {
public:
    TUnk7F215A70() __asm__("fn_7F215A70");
    virtual ~TUnk7F215A70();
    void Unk7F215C34(const TWCHAR *a_wszUnk1, const TWCHAR *a_wszUnk2, TINT a_iUnk) __asm__("fn_7F215C34");
    void SetVisible(TBOOL a_bVisible) __asm__("fn_7F216390");
    void SetText(const TWCHAR *a_wszText, TINT a_iPriority) __asm__("fn_7F2173A8");

    TUINT8 m_aUnk04[0x2F8 - 0x4];
};

// Keeps the message boxes.
class TUnk80195660 {
public:
    void AddMessageBox(TUnk7F215A70 *a_pMessageBox) __asm__("fn_7F01580C");
    void RemoveMessageBox(TUnk7F215A70 *a_pMessageBox) __asm__("fn_7F015870");
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static TUnk80195660 *ms_pSingleton __asm__("lbl_80195660");
};

// The input map manager (AApplication.cpp's TUnk801956AC).
class TUnk801956AC {
public:
    void PushInputMap(void *a_pInputMap) __asm__("fn_7F02D464");
    void PopInputMap() __asm__("fn_7F02D4A8");
    static TUnk801956AC *ms_pSingleton __asm__("lbl_801956AC");
};

// The game state controller (AApplication.h's TUnk7F0115C4, OpenBarnyard's
// AGameStateController).
class TUnk7F0115C4 {
public:
    void PushState(AGameState *a_pState) __asm__("fn_7F011918");
    void Unk7F011B74() __asm__("fn_7F011B74");
    static TUnk7F0115C4 *ms_pSingleton __asm__("lbl_80195650");
};

// A player (a world entity: its vtable pointer is at 0x14).
class TUnkPlayer {
public:
    TUINT8 m_aUnk00[0x14];
    virtual void Unk0();
    virtual void Unk1();
    virtual void Unk2();
    virtual void Unk3();
    virtual void Unk4();
    virtual void Unk5();
    virtual void Unk6();
    virtual void Unk7();
    virtual void Unk8();
    virtual void Unk9();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual TBOOL Unk80();
};

// The players and their controllers.
class TUnk80195D14 {
public:
    TUINT32 m_uiUnk00;
    TUnkPlayer *m_apPlayers[4]; // 0x4
    TINT m_aiControllers[4];    // 0x14
};
extern TUnk80195D14 *lbl_80195D14;

// The state that asks for a missing controller (game/Unk7F012F1C.cpp).
class AControllerRemovedState : public AGameState {
public:
    AControllerRemovedState(TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F0137B0");
    void AddController(TINT a_iController) __asm__("fn_7F013F4C");

    TUINT8 m_aUnk58[0x2F4 - 0x58];
};

TDEFINE_CLASS(AGameState, TObject, 0x10000, 4);

// The rectangle's colour for each colour index.
static TColor s_aColours[2] __asm__("lbl_80196B50") = { TColor(0), TColor(0x4C004C00) };

AGameState::AGameState()
{
    m_pMessageBox = TNULL;
    m_fMessageTime = 0.0f;
    m_iColourIndex = 0;
    m_pInputMap = TNULL;
    m_pOwnerState = TNULL;
    m_iMessagePriority = -2000;
    m_bUnk50 = TFALSE;
    m_pRectangle = TNULL;
}

AGameState::~AGameState()
{
    m_ChildStates.DeleteAll();

    if (m_pMessageBox) {
        TUnk80195660::ms_pSingleton->RemoveMessageBox(m_pMessageBox);
        delete m_pMessageBox;
        m_pMessageBox = TNULL;
    }
}

TBOOL AGameState::ProcessInput(const TInputInterface::InputEvent *a_pInputEvent)
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); it++) {
        if (it->ProcessInput(a_pInputEvent) == TTRUE)
            return TTRUE;
    }

    return TFALSE;
}

TBOOL AGameState::Unk5(void *a_pUnk)
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); it++) {
        if (it->Unk5(a_pUnk) == TTRUE)
            return TTRUE;
    }

    return TFALSE;
}

TBOOL AGameState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent)
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); it++) {
        TUnk801956AC::ms_pSingleton->PushInputMap(it->m_pInputMap);
        TBOOL bResult = it->ProcessCommand(a_iCommand, a_pInputEvent);
        TUnk801956AC::ms_pSingleton->PopInputMap();

        if (bResult == TTRUE)
            return TTRUE;
    }

    return TFALSE;
}

TBOOL AGameState::Unk7(void *a_pUnk)
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); it++) {
        if (it->Unk7(a_pUnk) == TTRUE)
            return TTRUE;
    }

    return TFALSE;
}

TBOOL AGameState::Unk8(void *a_pUnk)
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); it++) {
        if (it->Unk8(a_pUnk) == TTRUE)
            return TTRUE;
    }

    return TFALSE;
}

TBOOL AGameState::Unk9(void *a_pUnk1, void *a_pUnk2)
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); it++) {
        if (it->Unk9(a_pUnk1, a_pUnk2) == TTRUE)
            return TTRUE;
    }

    return TFALSE;
}

TBOOL AGameState::Unk7F010818()
{
    return TTRUE;
}

TBOOL AGameState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (!Unk7F010818()) {
        AControllerRemovedState *pState = new AControllerRemovedState(1, Unk24());
        TUnk80195D14 *pPlayers = lbl_80195D14;

        for (TINT i = 0; i < 4; i++) {
            if (pPlayers->m_apPlayers[i]->Unk80())
                pState->AddController(pPlayers->m_aiControllers[i]);
        }

        TUnk7F0115C4::ms_pSingleton->PushState(pState);
    } else {
        for (T2DList<AGameState>::Iterator it = m_ChildStates.Begin(); it != m_ChildStates.End();) {
            AGameState *pState = it;
            it++;
            pState->OnUpdate(a_fDeltaTime);
        }

        // The tests are written negated: `x > 0.0f` compiles to a `ble`
        // over the block, the original tests `<=` (and then `>=`) with a
        // cror (as an early return in an inline function does).
        if (m_pMessageBox && !(m_fMessageTime <= 0.0f)) {
            m_fMessageTime -= a_fDeltaTime;

            if (!(m_fMessageTime >= 0.0f))
                HideMessage();
        }

        if (m_pRectangle)
            m_pRectangle->m_uiColour = s_aColours[m_iColourIndex].m_uiValue;
    }

    return TTRUE;
}

void AGameState::ShowMessage(const TWCHAR *a_wszText, TFLOAT a_fTime, TINT a_iPriority)
{
    if (m_fMessageTime <= 0.0f || a_iPriority > m_iMessagePriority) {
        if (m_pMessageBox && !(m_fMessageTime <= 0.0f))
            HideMessage();

        m_fMessageTime = a_fTime;
        m_iMessagePriority = a_iPriority;

        if (m_pMessageBox) {
            m_pMessageBox->SetText(a_wszText, a_iPriority);
            m_pMessageBox->SetVisible(TTRUE);
        }
    }
}

void AGameState::HideMessage()
{
    m_fMessageTime = 0.0f;

    if (m_pMessageBox)
        m_pMessageBox->SetVisible(TFALSE);

    m_iMessagePriority = -2000;
}

void AGameState::Unk21()
{
    for (T2DList<AGameState>::Iterator it = m_ChildStates.Begin(), itEnd = m_ChildStates.End(); it != itEnd; it++)
        it->Unk21();
}

void AGameState::Unk22()
{
    for (T2DList<AGameState>::Iterator it = m_ChildStates.Begin(), itEnd = m_ChildStates.End(); it != itEnd; it++)
        it->Unk22();
}

void AGameState::OnInsertion()
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); it++)
        it->OnInsertion();

    m_HUDParams.Apply();

    TFLOAT fWidth;
    TFLOAT fHeight;
    lbl_80196140->m_pRootElement->GetDimensions(fWidth, fHeight);

    m_pRectangle = new TUnk7F038C88();
    m_pRectangle->SetDimensions(fWidth, fHeight);
    // One expression: the original loads the pointer once for both.
    m_pRectangle->m_iUnk30 = m_pRectangle->m_iUnk2C = 4;
    m_pRectangle->m_uiColour = 0;
    m_pRectangle->SetVisible(TFALSE);
    m_pRectangle->m_uiFlags &= ~1;
    TUnk801956D8::ms_pSingleton->m_pUnkCC->AddChildHead(m_pRectangle);

    if (TUnk80195660::IsSingletonCreated()) {
        m_pMessageBox = new TUnk7F215A70();
        TUnk80195660::ms_pSingleton->AddMessageBox(m_pMessageBox);
        // An empty 16-bit string, written as in TS16_LITERAL
        // (include/toshi/TPString16.h).
        m_pMessageBox->Unk7F215C34((const TWCHAR *)"\0", (const TWCHAR *)"\0", 5);
    }
}

void AGameState::OnRemoval()
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); it++)
        it->OnRemoval();

    m_ChildStates.DeleteAll();
    m_HUDParams.Remove();

    TUnk7F038C88 *pRectangle = m_pRectangle;

    if (pRectangle) {
        pRectangle->Unk7F2AC218();
        pRectangle->m_pParent = TNULL;
        delete m_pRectangle;
        m_pRectangle = TNULL;
    }
}

void AGameState::OnResume(AGameState *a_pPreviousState)
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); it++)
        it->OnResume(a_pPreviousState);

    m_HUDParams.Apply();
}

void AGameState::OnSuspend()
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); it++)
        it->OnDeactivate();

    m_HUDParams.Remove();
}

void AGameState::AddChildState(AGameState *a_pChildState)
{
    m_ChildStates.PushBack(a_pChildState);
    a_pChildState->m_pOwnerState = this;
    a_pChildState->OnInsertion();
}

void AGameState::RemoveChildState(AGameState *a_pChildState)
{
    a_pChildState->Remove();
    a_pChildState->OnRemoval();
    delete a_pChildState;
}

void AGameState::SetColourIndex(TINT a_iIndex)
{
    m_iColourIndex = a_iIndex;
    TBOOL bVisible = a_iIndex == 1;
    m_pRectangle->SetVisible(bVisible);
    m_pRectangle->SetFlag(1, bVisible);
}

void AGameState::SetColour(TINT a_iIndex, TUINT32 a_uiColour)
{
    s_aColours[a_iIndex].m_uiValue = a_uiColour;
}

void AGameState::Unk7F0111E8()
{
    TUnk7F0115C4::ms_pSingleton->Unk7F011B74();
}

void AGameState::OnActivate()
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); it++)
        it->OnActivate();
}

void AGameState::OnDeactivate()
{
    T2DList<AGameState>::Iterator it;

    for (it = m_ChildStates.Begin(); it != m_ChildStates.End(); it++)
        it->OnDeactivate();
}
