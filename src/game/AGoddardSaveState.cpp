// Unit 0x7F1D7108-0x7F1D78B4: the save/load slot list and AGoddardSaveState.
// The class declarations are in include/game/AGoddardSaveState.h.

#include <new>
#include "game/AGoddardSaveState.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/AGoddardSlotSelect.h"
#include "toshi/TUtil.h"
#include "toshi/TStringManager.h"

// The second source file in this unit starts here; its <new> string is
// between the slot list's vtable and the input map's name.
extern const TCHAR s_szBadAlloc[];
extern const TCHAR s_szInputMap[];

TUnk7F1D7108::TUnk7F1D7108(AGoddardSaveState *a_pState, TUnk7F240314 *a_pMemory)
    : TUnk7F240BBCGoddard(a_pMemory, 1)
{
    m_pUnkAC = a_pState;
    m_pUnkB0 = a_pMemory;
}

void TUnk7F1D7108::Unk17()
{
    TUnk7F240BBCGoddard::Unk17();

    switch (m_aUnk[0x74 / 4 - 1]) {
    case 1: {
        AGoddardSlotSelect *pSelect = new AGoddardSlotSelect();
        pSelect->Unk7F1D7B78(m_pUnkAC, m_pUnkB0);
        TUnk7F0115C4::ms_pSingleton->Unk7F011918(pSelect);
        break;
    }
    case -2:
        m_pUnkAC->Unk7F1D7474(6);
        break;
    case -9:
        m_pUnkAC->Unk7F1D7474(2);
        break;
    case -7:
        m_pUnkAC->Unk7F1D7494();
        m_pUnkAC->Unk7F1D7474(4);
        break;
    default:
        m_pUnkAC->Unk7F1D7494();
        m_pUnkAC->Unk7F1D7474(4);
        break;
    }
}

TUnk7F1D7108::~TUnk7F1D7108()
{
}

TDEFINE_CLASS(AGoddardSaveState, ANTGameState, 0, 4);

AGoddardSaveState::AGoddardSaveState()
{
    m_iStep = 0;
    m_pUnk5C = TNULL;
    m_iUnk60 = 0;
    m_iUnk64 = 0;
    m_iUnk68 = 2;

    void *pInputMap = TUnk801956AC::ms_pSingleton->GetInputMap(
        TPString8::Create(TUnk80196050::GetTPString8Pool(), s_szInputMap));
    m_pInputMap = pInputMap;
}

AGoddardSaveState::~AGoddardSaveState()
{
}

void AGoddardSaveState::Unk7F1D73C0()
{
    m_pUnk5C->m_pUnkC->m_aSlots[0].m_iState = 1;
    TUtil::MemCopy(&m_pUnk5C->m_pUnkC->m_aSlots[0].m_oData, g_oTheApp.m_pUnk6C, 0x38);

    TINT iZero = 0;
    TUnk7F240314_C0 oUnk = g_oTheApp.m_pUnk68->m_pUnkC->m_oUnkC0;
    g_oTheApp.m_pUnk68->Unk7F2405BC(m_pUnk5C);
    g_oTheApp.m_pUnk68->m_pUnkC->m_oUnkC0 = oUnk;
    g_oTheApp.m_unk70 = iZero;
}

void AGoddardSaveState::Unk7F1D7474(TINT a_iStep)
{
    m_iStep = a_iStep;
    if (a_iStep == 0) {
        m_pUnk5C = TNULL;
        m_iUnk60 = 0;
        m_iUnk68 = 2;
    }
}

void AGoddardSaveState::Unk7F1D7494()
{
    if (m_pUnk5C)
        delete m_pUnk5C;
    m_pUnk5C = TNULL;
}

TBOOL AGoddardSaveState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_iStep == 5) {
        if (m_iUnk64) {
            ((TUnk7F1D0750 *)m_iUnk64)->Unk7F1D07F8(1);
            goto flag_set;
        }
        goto cleanup;
    }
    if (m_iStep == 4) {
    case4:
        if (m_iUnk64) {
            ((TUnk7F1D0750 *)m_iUnk64)->Unk7F1D07F8(0);
            goto cleanup;
        }
        goto cleanup;
    }

    AGameState::OnUpdate(a_fDeltaTime);

    switch (m_iStep) {
    case 0: {
        m_pUnk5C = new TUnk7F240314(0x2000, 0x20, 0x2040, 0);
        TUnk7F1D7108 *pList = new TUnk7F1D7108(this, m_pUnk5C);
        pList->Unk32();
        TUnk7F0115C4::ms_pSingleton->Unk7F011918(pList);
        return m_iStep = 1;
    }
    case 6:
        AddChildState(new TUnk7F0147DC(0x3CC, &m_iUnk68, 2, 0));
        return m_iStep = 7;
    case 7:
        if (m_iUnk60 == 0) {
            return m_iStep = 2;
        } else if (m_iUnk60 == 1) {
            delete m_pUnk5C;
            m_pUnk5C = TNULL;
            goto case4;
        }
        break;
    case 2: {
        Unk7F1D73C0();
        delete m_pUnk5C;
        m_pUnk5C = TNULL;
        TUnk7F00F70C *pMenu = new TUnk7F00F70C(&m_iUnk60, g_oTheApp.m_pUnk68);
        pMenu->Unk34();
        TUnk7F0115C4::ms_pSingleton->Unk7F011918(pMenu);
        return m_iStep = 3;
    }
    case 3:
        if (m_iUnk60 == 2) {
            return m_iStep = 0;
        } else {
            goto case4;
        }
        return TTRUE;
    }
    return TTRUE;
flag_set:
    ((TUnk7F1D0750 *)m_iUnk64)->Unk7F1D07F8(1);
cleanup:
    Unk7F0111E8();
    return TTRUE;
}

void AGoddardSaveState::OnInsertion()
{
    AGameState::OnInsertion();
}

void AGoddardSaveState::OnRemoval()
{
    AGameState::OnRemoval();
}

void AGoddardSaveState::OnActivate()
{
}

void AGoddardSaveState::OnDeactivate()
{
}

TBOOL AGoddardSaveState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    TBOOL bResult = AGameState::ProcessCommand(a_iCommand, a_pEvent);
    if (bResult == TFALSE)
        return TFALSE;
    return TTRUE;
}

void AGoddardSaveState::Unk7F1D77BC(TINT a_iUnk)
{
    m_iUnk64 = a_iUnk;
}

const TCHAR s_szBadAlloc[] __asm__("lbl_8009A758") = "bad_alloc";
const TCHAR s_szInputMap[] __asm__("lbl_8009A768") = "FrontEndInputMap";
