// Unit 0x7F006B28-0x7F0077A0 (was game/Unk7F006B28.cpp): AFrontEndMainMenuState
// (include/game/AFrontEndMainMenuState.h), the Nicktoons main menu, and the
// TRB loader helpers that precede it. The strings "Main" and "" are data of
// the source files before this one; they are referenced by their labels.

#include <new>
#include "toshi/TTRB.h"
#include "toshi/TMemory.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "game/AApplication.h"
#include "game/AGameLoader.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AFrontEndPreLevelMovieState.h"
#include "game/AFrontEndSplashState.h"
#include "game/TUnk7F006C0C.h"
#include "game/AGoddardSaveState.h"
#include "game/TUnk801956D8.h"
#include "game/TUnk801956B4.h"
#include "game/TUnk80195710.h"
#include "game/ANickToonsWorldState.h"

extern const TCHAR lbl_80043080[] __asm__("lbl_80043080");
extern const TCHAR lbl_80043098[] __asm__("lbl_80043098");
void PrintMemInfo(const TCHAR *a_szName, TMemory::MemBlock *a_pMemBlock);
void Unk7F006B28(TTRB **a_ppTRB, void **a_ppSymbol, const TCHAR *a_szName) __asm__("fn_7F006B28");
void Unk7F006BC0(TTRB **a_ppTRB, void **a_ppSymbol) __asm__("fn_7F006BC0");

const void *Unk7F06D3C0(TINT a_iLevel) __asm__("fn_7F06D3C0");
void Unk7F00FD48(const void *a_pLevel) __asm__("fn_7F00FD48");

// The picture-name table in this unit's .sdata: the first two words are
// empty in the original. Three words are used so GCC puts each in .sdata.
static const TCHAR *s_pszUnk0 = TNULL;
static const TCHAR *s_pszUnk1 = TNULL;
static const TCHAR *s_pszUnk2 = "bkg_Splash_NTU_NTSC_ENG";

void Unk7F006B28(TTRB **a_ppTRB, void **a_ppSymbol, const TCHAR *a_szName)
{
    *a_ppTRB = new TTRB;
    if ((*a_ppTRB)->Load(a_szName, 0) != TTRB::ERROR_OK) {
        if (*a_ppTRB)
            delete *a_ppTRB;
        *a_ppTRB = TNULL;
        return;
    }
    *a_ppSymbol = (*a_ppTRB)->GetSymbolAddress(lbl_80043080);
}

void Unk7F006BC0(TTRB **a_ppTRB, void **a_ppSymbol)
{
    if (*a_ppTRB)
        delete *a_ppTRB;
    *a_ppTRB = TNULL;
    *a_ppSymbol = TNULL;
}

void TUnk7F006C0C::Unk00(TINT a_iFlag)
{
    m_pUnk20 = lbl_80043098;
    TFree(m_pUnk18);
    TFree(m_pUnk1C);
    if (a_iFlag & 1)
        TFree(this);
}

TClass *AFrontEndMainMenuState::GetClass() const { return &ms_oClass; }
TObject *AFrontEndMainMenuState::CreateTObject() { return new AFrontEndMainMenuState(); }
TObject *AFrontEndMainMenuState::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AFrontEndMainMenuState(); }
void AFrontEndMainMenuState::InitialiseClass() {}
void AFrontEndMainMenuState::DeinitialiseClass() {}

AFrontEndMainMenuState::AFrontEndMainMenuState(TBOOL a_bUnk)
{
    m_bUnk70 = a_bUnk;
    m_pUnk58 = TNULL;
    m_iUnk5C = 0;
    m_pPicture = TNULL;
    m_pUnk6C = TNULL;
    m_iUnk60 = -1;
    m_fUnk68 = 0.0f;
    m_iUnk74 = 1;
    AGameLoader::Unk7F00FCF4();
    void *pInputMap = TUnk801956AC::ms_pSingleton->GetInputMap(TPString8::Create(TUnk80196050::GetTPString8Pool(), "FrontEndInputMap"));
    m_pInputMap = pInputMap;
}

AFrontEndMainMenuState::~AFrontEndMainMenuState()
{
    AGameLoader::Unk7F00FCF8();
}

void AFrontEndMainMenuState::Unk7F006DFC() {}

void AFrontEndMainMenuState::OnInsertion()
{
    AFrontEndState::OnInsertion();
    Unk7F006DFC();
    if (m_bUnk70) {
        m_pUnk58 = new TUnk7F00A524(this, 1);
        m_pUnk58->Unk01();
    } else {
        m_pUnk58 = new TUnk7F00B874(this);
        m_pUnk58->Unk01();
    }
    TUnk801956B4::ms_pSingleton->Unk7F02F098();
}

void AFrontEndMainMenuState::OnRemoval()
{
    TUnk7F03800C *pPicture = m_pPicture;

    if (pPicture) {
        pPicture->RemoveFromParent();
        delete m_pPicture;
        m_pPicture = TNULL;
    }

    TUnk7F00B270 *pMenu = m_pUnk58;

    if (pMenu) {
        pMenu->Unk02();
        delete m_pUnk58;
        m_pUnk58 = TNULL;
    }

    TUnk80195710::ms_pSingleton->Unk7F03A2AC(0.0f);
    for (;;) {
        TBOOL bLoop = (TUnk80195710::ms_pSingleton->m_pUnk24 != &TUnk80195710::ms_pSingleton->m_pUnk24) ||
                      (TUnk80195710::ms_pSingleton->m_pUnk1C != TNULL);
        if (bLoop == TFALSE)
            break;
        TUnk80195710::ms_pSingleton->Update(1.0f);
    }

    AFrontEndState::OnRemoval();
}

TBOOL AFrontEndMainMenuState::Unk7F006FE0(TINT a_iLevel)
{
    Unk7F00FD48(Unk7F06D3C0(a_iLevel));
    return TTRUE;
}

TBOOL AFrontEndMainMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_pUnk58 != TNULL) {
        if (m_pUnk58->Unk09() != TFALSE) {
            m_fUnk68 += a_fDeltaTime;
            if (!(m_fUnk68 <= 30.0f)) {
                TUnk7F0115C4::ms_pSingleton->Shutdown();
                TUnk7F0115C4 *pController = TUnk7F0115C4::ms_pSingleton;
                AFrontEndSplashState *pSplash = new AFrontEndSplashState();
                pController->Unk7F011918(pSplash);
                return TTRUE;
            }
        }
        m_pUnk58->Unk06(a_fDeltaTime);
        if (m_pUnk58 != TNULL)
            goto parent;
    }

    if (m_iUnk5C != TFALSE) {
        TUnk801956B4::ms_pSingleton->Unk7F02F098();
        if (m_iUnk60 == 14 || m_iUnk60 == 4 || m_iUnk60 == 17) {
            AFrontEndPreLevelMovieState *pPre = new AFrontEndPreLevelMovieState(TFALSE);
            pPre->SetLevel(m_iUnk60);
            TUnk7F0115C4::ms_pSingleton->Shutdown();
            TUnk7F0115C4::ms_pSingleton->Unk7F011918(pPre);
            return TTRUE;
        }

        Unk7F006FE0(m_iUnk60);
        return TTRUE;
    }

    Unk7F0111E8();
    return TFALSE;

parent:
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AFrontEndMainMenuState::OnActivate()
{
    g_oTheApp.SetUnk74(0);
    AFrontEndState::OnActivate();

    if (m_pUnk58)
        m_pUnk58->Unk07();

    TUnkGUIElement *pRoot = lbl_80196140->m_pRootElement;
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);

    m_pUnk6C = new TUnk7F2029D8("data/matlibs/gui_plasma.ttl", "GradientBg", "PlasmaCloud", "PlasmaCloudAdditive");
    m_pUnk6C->SetDimensions(fWidth, fHeight);
    pRoot->AddChildHead(m_pUnk6C);
    m_pUnk6C->Tick(0.0f);
    TUnk801956D8::ms_pSingleton->m_uiUnkD0 = 0xF;
    PrintMemInfo("FE", TNULL);
    m_iUnk74 = 1;
}

void AFrontEndMainMenuState::OnDeactivate()
{
    if (m_pPicture) {
        m_pPicture->RemoveFromParent();
        delete m_pPicture;
        m_pPicture = TNULL;
    }

    if (m_pUnk6C) {
        m_pUnk6C->RemoveFromParent();
        delete m_pUnk6C;
        m_pUnk6C = TNULL;
    }

    TBOOL bSound = (TUnk80195730::ms_pSingleton != TNULL);
    if (bSound == TTRUE && m_iUnk74 == 1)
        TUnk80195730::ms_pSingleton->Unk05();

    AFrontEndState::OnDeactivate();
    g_oTheApp.SetUnk74(0);

    if (m_pUnk58)
        m_pUnk58->Unk08();
}

void AFrontEndMainMenuState::SetPicture(const TCHAR *a_szName)
{
    if (a_szName == TNULL) {
        TUnk7F03800C *pPicture = m_pPicture;

        if (pPicture) {
            pPicture->RemoveFromParent();
            delete m_pPicture;
            m_pPicture = TNULL;
        }
        return;
    }

    if (m_pPicture == TNULL) {
        TUnkGUIElement *pRoot = lbl_80196140->m_pRootElement;
        m_pPicture = new TUnk7F03800C();
        pRoot->AddChildHead(m_pPicture);
        TFLOAT fWidth, fHeight;
        pRoot->GetDimensions(fWidth, fHeight);
        m_pPicture->SetDimensions(fWidth, fHeight);
    } else {
        m_pPicture->Unk7F038488();
    }
    m_pPicture->SetTexture(a_szName);
    m_pUnk6C->m_uiFlags &= ~1;
}

void AFrontEndMainMenuState::Unk7F007518()
{
    SetPicture(TNULL);
    m_pUnk6C->m_uiFlags |= 1;
}

void AFrontEndMainMenuState::OnSuspend() {}

void AFrontEndMainMenuState::OnResume(AGameState *a_pPreviousState) {}

TBOOL AFrontEndMainMenuState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent)
{
    if ((m_bUnk50 & 1) == 0)
        return TFALSE;
    m_fUnk68 = 0.0f;
    return m_pUnk58 == TNULL ? TFALSE : m_pUnk58->Unk03();
}

TBOOL AFrontEndMainMenuState::ProcessInput(const TInputInterface::InputEvent *a_pInputEvent)
{
    if ((m_bUnk50 & 1) == 0)
        return TFALSE;
    return m_pUnk58 == TNULL ? TFALSE : m_pUnk58->Unk04();
}

void AFrontEndMainMenuState::Unk4(const TInputInterface::InputEvent *a_pInputEvent)
{
    if (m_pUnk58)
        m_pUnk58->Unk05();
}

void AFrontEndMainMenuState::SetMenu(TUnk7F00B270 *a_pMenu)
{
    if (a_pMenu)
        a_pMenu->Unk01();
    m_pUnk58 = a_pMenu;
}

void AFrontEndMainMenuState::Unk7F0076A0(TINT a_iUnk)
{
    m_iUnk60 = a_iUnk;
    m_iUnk5C = 1;
}

TClass AFrontEndMainMenuState::ms_oClass("AFrontEndMainMenuState", &AFrontEndState::ms_oClass, AFrontEndMainMenuState::CreateTObject, AFrontEndMainMenuState::CreateTObjectInPlace,
                       AFrontEndMainMenuState::InitialiseClass, AFrontEndMainMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AFrontEndMainMenuState), 4);
