// Unit 0x7F1C9F80-0x7F1CAEC0: AInGameMainMenuState
// (include/game/AInGameMainMenuState.h), the in-game (pause) menu state.
// Its screens are in the files before it (include/game/TUnk7F1C84DC.h) and
// in game/Unk7F1CAEC0.cpp.

#include <new>
#include "toshi/TRenderName.h"
#include "game/AInGameMainMenuState.h"
#include "game/TUnk7F1CAEC0.h"
#include "game/TUnk7F1CBB30.h"
#include "game/TUnk7F1CEA3C.h"
#include "game/TUnk7F1C84DC.h"
#include "game/TUnk7F2029D8.h"
#include "game/TUnk7F2AE338.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk801956B4.h"
#include "game/TUnk80195958.h"
#include "game/AGUISystem.h"
#include "game/AGameLoader.h"
#include "game/AGoddardSaveState.h"
#include "game/AControllerRemovedState.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "toshi/TMath.h"

TFLOAT Unk7F312390(TFLOAT a_fValue) __asm__("fn_7F312390");

// A command from no device (as Unk7F012F1C returns). Inline: the
// constructor stores the words through the member's address.
static inline void ClearCommand(TUnkCommand *a_pCommand)
{
    a_pCommand->m_iUnk00 = -1;
    a_pCommand->m_iUnk04 = -1;
    a_pCommand->m_iCommand = 7;
    a_pCommand->m_pUnk0C = TNULL;
}

TDEFINE_CLASS_NORUNTIME(AInGameMainMenuState, ANTGameState, 0x10000, 1);

AInGameMainMenuState::AInGameMainMenuState(TINT a_iKind)
{
    m_iKind = a_iKind;
    m_pUnk58 = TNULL;
    m_pMenu = TNULL;
    m_iUnk64 = 0;
    m_iUnk68 = 0;
    m_iUnk6C = 0;
    m_pDevice = TNULL;
    ClearCommand(&m_oCommand);
    m_iUnk88 = 0;
    m_iUnk8C = 0;
    m_iUnk90 = 0;
    m_pUnk98 = TNULL;
    m_pUnk9C = TNULL;
    m_fUnk94 = 0.0f;
    m_fUnkA0 = 0.0f;
    void *pInputMap = TUnk801956AC::ms_pSingleton->GetInputMap(TPString8::Create(TUnk80196050::GetTPString8Pool(), "FrontEndInputMap"));
    m_pInputMap = pInputMap;
}

AInGameMainMenuState::AInGameMainMenuState(TINT a_iKind, TUnk7F1CA0A4Command a_oCommand)
{
    m_iKind = a_iKind;
    m_pUnk58 = TNULL;
    m_pMenu = TNULL;
    m_iUnk64 = 0;
    m_iUnk68 = 0;
    m_iUnk6C = 0;
    m_pDevice = TNULL;
    m_oCommand = a_oCommand;
    m_iUnk88 = 0;
    m_iUnk8C = 0;
    m_pUnk98 = TNULL;
    m_pUnk9C = TNULL;
    m_fUnk94 = 0.0f;
    m_fUnkA0 = 0.0f;
    void *pInputMap = TUnk801956AC::ms_pSingleton->GetInputMap(TPString8::Create(TUnk80196050::GetTPString8Pool(), "FrontEndInputMap"));
    m_pInputMap = pInputMap;
}

AInGameMainMenuState::~AInGameMainMenuState() {}

void AInGameMainMenuState::Unk7F1CA1DC() {}

void AInGameMainMenuState::OnInsertion()
{
    AGameState::OnInsertion();
    Unk7F1CA1DC();
    switch (m_iKind) {
    case 0:
        Unk7F1CAAF4(0);
        m_pMenu = new TUnk7F1CBB30(this, 0);
        break;
    case 2:
        Unk7F1CAAF4(1);
        m_pMenu = new TUnk7F1CD46C(this, 1);
        break;
    case 3:
        Unk7F1CAAF4(1);
        m_pMenu = new TUnk7F1CD46C(this, 0);
        break;
    case 4:
        Unk7F1CAAF4(1);
        m_pMenu = new TUnk7F1CD46C(this, 2);
        break;
    case 5:
        m_pMenu = new TUnk7F1C9628(this, m_oCommand);
        break;
    case 6:
        Unk7F1CAC30();
        m_pMenu = new TUnk7F1C976C(this);
        break;
    case 7:
        m_pMenu = new TUnk7F1CE4A4(this);
        break;
    case 8:
        m_pMenu = new TUnk7F1CE810(this);
        break;
    case 1:
    default:
        m_pMenu = new TUnk7F1CDE44(this);
        break;
    }
    if (m_pDevice)
        m_pMenu->SetDevice(m_pDevice);
    m_pMenu->Unk01();
}

void AInGameMainMenuState::OnRemoval()
{
    if (m_pUnk58) {
        m_pUnk58->RemoveFromParent();
        delete m_pUnk58;
        m_pUnk58 = TNULL;
    }
    if (m_pUnk98) {
        m_pUnk98->RemoveFromParent();
        delete m_pUnk98;
        m_pUnk98 = TNULL;
    }
    if (m_pUnk9C) {
        m_pUnk9C->RemoveFromParent();
        delete m_pUnk9C;
        m_pUnk9C = TNULL;
    }
    AGameState::OnRemoval();
}

TBOOL AInGameMainMenuState::Unk7F1CA550()
{
    Unk7F0111E8();
    return TTRUE;
}

static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}
TBOOL AInGameMainMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_pMenu == TNULL) {
        if (m_iUnk64 == 1 || m_iUnk68 == 1) {
            Unk7F1CA550();
            return TTRUE;
        } else if (m_iUnk6C == 1) {
            Unk7F1CAAC4();
            return TFALSE;
        } else {
            Unk7F1CA550();
            return TTRUE;
        }
    }
    m_pMenu->Unk08(a_fDeltaTime);
    if (m_pMenu == TNULL)
        return TTRUE;
    if (m_iUnk88 == 1) {
        if (m_iUnk8C == 1) {
            if (!(m_fUnk94 <= 0.0f))
                m_fUnk94 -= a_fDeltaTime;
            else
                Unk7F1CAD0C(a_fDeltaTime);
        } else if (m_iUnk90 == 0) {
            m_pUnk58->Unk7F202FE0(1.0f);
        } else {
            m_pUnk58->Unk7F202FE0(TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk80);
        }
    }
    if (m_pUnk9C) {
        m_fUnkA0 += a_fDeltaTime + a_fDeltaTime;
        TMath::NormaliseAngle(m_fUnkA0);
        TFLOAT fAlpha = (Unk7F312390(m_fUnkA0) + 1.0f) * 0.5f;
        fAlpha = TMath::Max(0.2f, fAlpha);
        TINT iAlpha = (TINT)(fAlpha * 255.0f);
        m_pUnk9C->m_iUnk3C = MakeColour(iAlpha, 0xFF, iAlpha, 0xFF);
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AInGameMainMenuState::OnActivate()
{
    AGameState::OnActivate();
    m_pMenu->Unk09();
    AGUISystem::ms_pSingleton->m_uiVisibleMask = 4;
}

void AInGameMainMenuState::OnDeactivate()
{
    if (m_pUnk58)
        m_pUnk58->m_uiFlags &= ~1;
    if (m_pUnk9C)
        m_pUnk9C->m_uiFlags &= ~1;
    AGameState::OnDeactivate();
    if (m_pMenu)
        m_pMenu->Unk10();
}

void AInGameMainMenuState::OnSuspend() {}

void AInGameMainMenuState::OnResume(AGameState *a_pPreviousState) {}

TBOOL AInGameMainMenuState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent)
{
    if (m_pMenu)
        return m_pMenu->ProcessCommand(a_iCommand, a_pInputEvent);
    return TFALSE;
}

TBOOL AInGameMainMenuState::ProcessInput(const TInputInterface::InputEvent *a_pInputEvent)
{
    if (m_pMenu)
        return m_pMenu->ProcessInput(a_pInputEvent);
    return TFALSE;
}

void AInGameMainMenuState::Unk4(const TInputInterface::InputEvent *a_pInputEvent)
{
    if (m_pMenu)
        m_pMenu->Unk05(a_pInputEvent);
}

TBOOL AInGameMainMenuState::Unk8(void *a_pInputEvent)
{
    if (m_pMenu)
        return m_pMenu->Unk07();
    return TTRUE;
}

TBOOL AInGameMainMenuState::Unk7(void *a_pUnk)
{
    if (m_pMenu && m_iKind == 5 && TUnk801956B4::IsSingletonCreated() == TTRUE &&
        TUnk801956B4::ms_pSingleton->m_iUnkEC == 0 && Unk7F012F60(static_cast<TObject *>(a_pUnk)) == TTRUE)
        return m_pMenu->Unk06(a_pUnk);
    if (m_iKind != 0) {
        Unk7F013040(static_cast<TObject *>(a_pUnk), this);
        if (TUnk80195958::IsSingletonCreated())
            TUnk80195958::ms_pSingleton->m_iUnk94 = 0;
    } else {
        return AGameState::Unk7(a_pUnk);
    }
}

TBOOL AInGameMainMenuState::Unk25(TInputDevice *a_pDevice)
{
    return ANTGameState::Unk7(a_pDevice);
}

void AInGameMainMenuState::SetMenu(TUnk7F1CAEC0 *a_pMenu)
{
    if (a_pMenu)
        a_pMenu->Unk01();
    m_pMenu = a_pMenu;
}

void AInGameMainMenuState::Unk7F1CAAAC()
{
    m_iUnk64 = 1;
}

void AInGameMainMenuState::Unk7F1CAAB8()
{
    m_iUnk6C = 1;
}

void AInGameMainMenuState::Unk7F1CAAC4()
{
    AGameLoader::Unk7F00FE58(0x12, 0);
}

void AInGameMainMenuState::SetInputEvent(void *a_pInputEvent)
{
    m_pDevice = static_cast<TInputDevice *>(a_pInputEvent);
}

void AInGameMainMenuState::Unk7F1CAAF4(TINT a_iFadeIn)
{
    m_iUnk88 = 1;
    m_iUnk8C = a_iFadeIn;
    m_iUnk90 = a_iFadeIn;
    if (a_iFadeIn == 1)
        m_fUnk94 = TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk7C;
    else
        m_fUnk94 = 0.0f;
    Unk7F1CAB48();
}

void AInGameMainMenuState::Unk7F1CAB48()
{
    TUnkGUIElement *pRoot = lbl_80196140->m_pRootElement;
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);
    m_pUnk58 = new TUnk7F2029D8("data/matlibs/gui_plasma.ttl", "GradientBg", "PlasmaCloud", "PlasmaCloudAdditive");
    m_pUnk58->SetDimensions(fWidth, fHeight);
    pRoot->AddChildHead(m_pUnk58);
    m_pUnk58->Tick(0.0f);
    m_pUnk58->Unk7F202FE0(0.0f);
}

void AInGameMainMenuState::Unk7F1CAC30()
{
    m_pUnk98 = new TUnk7F2AE338();
    m_pUnk98->Unk7F1D6DC8();
    lbl_80196140->m_pRootElement->AddChildHead(m_pUnk98);
    m_pUnk9C = new TUnk7F2AE338();
    m_pUnk9C->Unk7F1D6ED8(&m_fUnkA0);
    lbl_80196140->m_pRootElement->Unk7F2AC3C0(m_pUnk9C, m_pUnk98);
    m_pUnk98->m_uiFlags |= 1;
    m_pUnk9C->m_uiFlags |= 1;
}

void AInGameMainMenuState::Unk7F1CACE8()
{
    m_pUnk98->m_uiFlags &= ~1;
    m_pUnk9C->m_uiFlags &= ~1;
}

void AInGameMainMenuState::Unk7F1CAD0C(TFLOAT a_fDeltaTime)
{
    TBOOL bFading = TFALSE;
    TFLOAT fAlpha = a_fDeltaTime * TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk78 + m_pUnk58->Unk7F20303C(2);
    TMath::Clip(fAlpha, 0.0f, 1.0f);
    if (!(fAlpha >= TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk80)) {
        m_pUnk58->Unk7F202FE0(fAlpha);
        bFading = fAlpha < TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk80;
    }
    m_iUnk8C = bFading;
}
