// Unit 0x7F23D16C-0x7F23EF68 (was game/Unk7F23D16C.cpp): ASSeqState
// (include/game/ASSeqState.h), the state that plays a scripted sequence.

#include <new>
// Nothing here uses them, but the original's .rodata has these strings
// after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"

#include "game/ASSeqState.h"
#include "game/AApplication.h"
#include "game/ASBL1SandyEscortState.h"
#include "game/AGoddardSaveState.h"
#include "game/ASSeqFade.h"
#include "game/TUnk80195670.h"
#include "game/TUnk801956B8.h"
#include "game/TUnk80195958.h"
#include "game/TUnk80195960.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk80195AE0.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk80195C50.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195D30.h"
#include "game/TUnk80195F00.h"
#include "game/TUnk80195710.h"
#include "toshi/TMemory.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"

TDEFINE_CLASS_NORUNTIME(ASSeqState, ANTGameState, 0x10000, 1);

ASSeqState::ASSeqState(const TString8 &a_rName, TINT a_iUnk)
    : m_oUnk5C(a_rName.m_pBuffer, (T2Allocator *)TNULL),
      m_oLetterBox(0.5625f, 0.5f)
{
    ms_pSingleton = this;
    m_iUnkC0 = 0;
    m_pUnkC4 = TNULL;
    m_oUnkD0.m_iUnk5C = 0;

    m_iUnk388 = a_iUnk;
    m_iUnk390 = 0;
    m_iUnk394 = 0;
    m_iUnk398 = 0;
    m_iUnk3A0 = 0;
    m_iUnk3A4 = 1;
    m_fUnk3A8 = 0.0f;
    m_fUnk39C = 0.0f;
    TUnk80195D14::ms_pSingleton->Unk7F1C7358();
    m_oUnkD0.m_pUnk60 = TNULL;
    m_oUnkD0.m_pUnk64 = TNULL;
    for (TINT i = 0; i < 4; i++) {
        m_aiUnk148[i] = 0;
        m_aUnk158[i].m_uiFlags &= ~1u;
        m_aiUnk138[i] = 0;
    }
}

ASSeqState::~ASSeqState()
{
    Unk7F23EE44(0);
    if (m_pUnk38C) {
        m_pUnk38C->RemoveFromParent();
        if (m_pUnk38C)
            delete m_pUnk38C;
    }
    TBOOL bChanged = TFALSE;
    for (TINT i = 0; i < 4; i++) {
        if (m_aiUnk138[i]) {
            TUnk7F05A498::ms_pSingleton->Unk7F05A778(m_aiUnk138[i]);
            m_aiUnk138[i] = 0;
            bChanged = TTRUE;
        }
    }
    if (bChanged)
        Unk7F2AEFB4();
    m_oUnk318.Unk7F2AE610(2);
    for (TINT i = 3; i >= 0; i--)
        (&m_aUnk158[i])->~TUnk7F2AE5C0();
    m_oUnkD0.~TUnk7F218C84();
    m_oLetterBox.~ALetterBoxHudElement();
    m_oUnk5C.~TString8();
    ms_pSingleton = TNULL;
}

TBOOL ASSeqState::ProcessInput(const TInputInterface::InputEvent *a_pInputEvent)
{
    return AGameState::ProcessInput(a_pInputEvent);
}

void ASSeqState::Unk7F23D43C()
{
    ASSeqState *pState = this;
    if (pState->m_iUnk394) {
        pState->m_iUnk394 = 0;
                const TFLOAT fOne = 1.0f;
        const TFLOAT fZero = 0.0f;
        pState->m_pUnk38C->m_uiFlags &= ~1u;
        pState->m_oUnkD0.m_pUnk60 = TNULL;
        pState->m_oUnkD0.m_pUnk64 = TNULL;
        for (TINT i = 0; i < 4; i++) {
            pState->m_aiUnk148[i] = 0;
            TUnk7F2AE5C0 *pIcon = &pState->m_aUnk158[i];
            pIcon->Unk7F2AC218();
            pIcon->m_pParent = TNULL;
            pIcon->m_uiFlags &= ~1u;
            pIcon->m_oTransform.m_aVectors[0].x = fOne;
            pIcon->m_oTransform.m_aVectors[0].y = fZero;
            pIcon->m_oTransform.m_aVectors[1].x = fZero;
            pIcon->m_oTransform.m_aVectors[1].y = fOne;
            pIcon->m_oTransform.m_aVectors[2].x = fZero;
            pIcon->m_oTransform.m_aVectors[2].y = fZero;
            if (pState->m_aiUnk138[i]) {
                TUnk7F05A498::ms_pSingleton->Unk7F05A778(pState->m_aiUnk138[i]);
                pState->m_aiUnk138[i] = 0;
            }
        }
        TUnk7F2AE5C0 *pName = &pState->m_oUnk318;
        pName->m_uiFlags &= ~1u;
        pName->m_oTransform.m_aVectors[0].x = fOne;
        pName->m_oTransform.m_aVectors[0].y = fZero;
        pName->m_oTransform.m_aVectors[1].x = fZero;
        pName->m_oTransform.m_aVectors[1].y = fOne;
        pName->m_oTransform.m_aVectors[2].x = fZero;
        pName->m_oTransform.m_aVectors[2].y = fZero;
        Unk7F2AEFB4();
    }
}

TBOOL ASSeqState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if ((a_iCommand == 7 || a_iCommand == 0xA) && !(m_fUnk39C > 0.0f)) {
        if (m_oUnkD0.m_iUnk5C == 1)
            Unk7F23D43C();
        m_fUnk39C = 0.75f;
        return TTRUE;
    }
    return TFALSE;
}

void ASSeqState::OnInsertion()
{
    Unk7F23EE44(1);
    TUnk80195958::ms_pSingleton->Unk13();
    m_iUnk3A0 = m_HUDParams.m_uiFlags;
    TFLOAT fWidth, fHeight;
    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    pRoot->GetDimensions(fWidth, fHeight);
    TUnk7F218C84 *pOverlay = &m_oUnkD0;
    pOverlay->m_iUnk30 = 7;
    pOverlay->m_iUnk2C = 7;
    pOverlay->Unk7F2AC9D8( fWidth, fHeight * 0.125f);
    if (g_oTheApp.m_unkBC)
        pOverlay->Unk7F2AC9D8( fWidth, fHeight * 0.1f);
    pOverlay->Unk7F218D74(fWidth * 0.9f);
    pRoot->AddChildTail(pOverlay);

    m_pUnkC4 = TUnk80195F00::ms_pSingleton->Unk7F23AB94(m_oUnk5C.m_pBuffer);
    if (m_pUnkC4 && m_iUnk388)
        m_pUnkC4->m_bPlaying = m_iUnk388;

    m_fUnkC8 = TUnk80195960::ms_pSingleton->m_pUnk164->m_fUnk98;
    m_pInputMap = TUnk801956AC::ms_pSingleton->GetInputMap(lbl_80196C1C);
    m_fUnkCC = 0.0f;
    TUnk80195AE0::ms_pSingleton->Unk7F0C47C0(1);
    m_iUnkC0 = 1;
    TUnk80195710::ms_pSingleton->Unk7F03A324(1, 1.0f);
    AGameState::OnInsertion();
    TUnk7F21863C *pOverlay2 = (TUnk7F21863C *)TMalloc(0xDC, TNULL, "", -1);
    pOverlay2 = new (pOverlay2) TUnk7F21863C();
    m_pUnk38C = pOverlay2;
    (TUnk801956D8::ms_pSingleton->GetRootElement())->AddChildTail(pOverlay2);
    pOverlay2->m_uiFlags &= ~1u;
    pOverlay2->m_oTransform.m_aVectors[1].x = 64.0f;
    pOverlay2->m_oTransform.m_aVectors[0].y = 0.0f;
    TUnk80195D14::ms_pSingleton->m_Unk2B0.Unk7F1DFD80(0);

    TPString8 sName;
    sName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "Godray", TNULL);
    ANTWorldEntity *pEntity = ANTEntityManager::ms_pSingleton->Unk7F081A3C(sName);
    if (pEntity)
        pEntity->Unk7F08461C(TFALSE);
    sName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "NPC Sandy", TNULL);
    pEntity = ANTEntityManager::ms_pSingleton->Unk7F081A3C(sName);
    if (pEntity)
        pEntity->Unk7F08461C(TFALSE);
    sName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "NToons Entity Instance31", TNULL);
    pEntity = ANTEntityManager::ms_pSingleton->Unk7F081A3C(sName);
    if (pEntity)
        pEntity->Unk7F08461C(TFALSE);
    if (!g_oTheApp.m_unkBC)
        (TUnk80195F00::ms_pSingleton->m_pFade)->Reset(TTRUE);
    sName.Release(TNULL);
}

void ASSeqState::OnRemoval()
{
    if (m_oUnk5C.CompareNoCase("L1_CS1", -1) == 0) {
        SetColourIndex(1);
        SetColour(1, 0xFF);
        TUnk80195958::ms_pSingleton->SetColourIndex(1);
        SetColour(1, 0xFF);
    }
    m_HUDParams.SetFlags(m_iUnk3A0);

    TPString8 sName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "Godray");
    ANTWorldEntity *pEntity = ANTEntityManager::ms_pSingleton->Unk7F081A3C(sName);
    if (pEntity)
        pEntity->Unk7F08461C(1);
    TPString8 sNext = TPString8::Create(TUnk80196050::GetTPString8Pool(), "NPC Sandy");
    sName = sNext;
    sNext.Release(TNULL);
    pEntity = ANTEntityManager::ms_pSingleton->Unk7F081A3C(sName);
    if (pEntity)
        pEntity->Unk7F08461C(1);
    sNext = TPString8::Create(TUnk80196050::GetTPString8Pool(), "NToons Entity Instance31");
    sName = sNext;
    sNext.Release(TNULL);
    pEntity = ANTEntityManager::ms_pSingleton->Unk7F081A3C(sName);
    if (pEntity)
        pEntity->Unk7F08461C(1);

    TUnk80195D14::ms_pSingleton->m_Unk2B0.Unk7F1DFD80(1);
    TUnk7F218C84 *pOverlay = &m_oUnkD0;
    pOverlay->Unk7F2AC218();
    pOverlay->m_pParent = TNULL;
    TUnk80195AE0::ms_pSingleton->Unk7F0C47C0(0);
    TUnk80195960::ms_pSingleton->m_pUnk164->m_fUnk98 = m_fUnkC8;
    TUnk7F0154C0::ms_pSingleton->RemoveMessageBox(&m_oLetterBox);
    TUnk80195710::ms_pSingleton->Unk7F03A324(0, 1.0f);
    Unk7F23EE44(0);
    AGameState::OnRemoval();
    sName.Release(TNULL);
}

void ASSeqState::OnActivate()
{
    AGameState::OnActivate();
    m_HUDParams.SetFlags(0x20);
    TUnk801956D8::ms_pSingleton->m_iUnkD0 = 8;
    Unk7F23EE44(1);
}

void ASSeqState::OnDeactivate()
{
    Unk7F23EE44(0);
    AGameState::OnDeactivate();
}

TBOOL ASSeqState::OnUpdate(TFLOAT a_fDeltaTime)
{
    TUnk80195D14::ms_pSingleton->m_Unk2B0.Unk7F1DFD80(0);
    if (!(m_fUnk39C < 0.0f))
        m_fUnk39C -= a_fDeltaTime;
    if (m_iUnk388 && !m_iUnk390) {
        m_iUnk390 = 1;
        const TINT aiIndices[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 0x13, 0x15, 0x17 };
        for (TINT i = 0; i < 20; i++)
            TUnk80195AE0::ms_pSingleton->Unk7F0C4894(aiIndices[i]);
    }
    if (!m_pUnkC4) {
        Unk7F0111E8();
        return TTRUE;
    }
    if (TUnk80195F10::ms_pSingleton->Unk7F23F120()) {
        m_iUnk3A4 = 1;
        return TFALSE;
    }
    if (TUnk80195710::ms_pSingleton && m_iUnk3A4 == 1 && TUnk80195710::ms_pSingleton->Unk7F03A3F4() == 0) {
        m_iUnk3A4 = 0;
        TUnk80195710::ms_pSingleton->Unk7F03A324(1, 1.0f);
    }
    if (m_iUnkC0 == 1) {
        ASSeqFade *pFade = TUnk80195F00::ms_pSingleton->m_pFade;
        TBOOL bSkip = TFALSE;
        if (!(pFade->m_fTime > pFade->m_fDuration))
            bSkip = !pFade->m_bFadingIn;
        if (bSkip || g_oTheApp.m_unkBC) {
            const TCHAR *szName = m_oUnk5C.m_pBuffer;
            if (m_oUnk5C.CompareNoCase("L1_CS1", -1) == 0) {
                TUnk80195958::ms_pSingleton->SetColourIndex(1);
                SetColour(1, 0xFF);
            }
            if (m_oUnk5C.CompareNoCase("L1_CS_TXT1", -1) == 0) {
                TUnk80195958::ms_pSingleton->SetColourIndex(0);
                SetColour(1, 0);
            }
            m_iUnkC0 = 0;
            m_HUDParams.SetFlags(0x20);
            TUnk7F0154C0::ms_pSingleton->AddMessageBox(&m_oLetterBox);
        }
    }
    ANTEntityManager::ms_pSingleton->Unk7F0809E4(a_fDeltaTime);
    TUnk80195C20::ms_pSingleton->Unk7F16D41C(a_fDeltaTime);
    TUnk80195D30::ms_pSingleton->Unk7F1D8C40(a_fDeltaTime);
    TUnk80195F00::ms_pSingleton->Unk7F23A4AC(a_fDeltaTime);
    TUnk80195960::ms_pSingleton->Unk7F2AC424(a_fDeltaTime);
    TUnk80195C50::ms_pSingleton->Unk7F1AC0D4(TUnk80195670::ms_pSingleton->GetUnk4());

    if (m_pUnkC4->m_bPlaying != 0) {
        TFLOAT fValue = 0.0f;
        ASSeqFade *pFade = TUnk80195F00::ms_pSingleton->m_pFade;
        if (pFade->Unk7F23CDAC() && !Unk7(TNULL))
            fValue = m_fUnk3A8 + a_fDeltaTime;
        m_fUnk3A8 = fValue;
        if (m_fUnk3A8 >= 5.0f)
            m_pUnkC4->Stop(m_iUnk388);
        m_fUnkCC += a_fDeltaTime;
        m_oUnkD0.Unk7F218E44(a_fDeltaTime);
        return AGameState::OnUpdate(a_fDeltaTime);
    }
    Unk7F0111E8();
    return TTRUE;
}

void ASSeqState::ShowMessage(const TWCHAR *a_wszText, TFLOAT a_fTime, TINT a_iPriority)
{
    TINT iMode = m_oUnkD0.m_iUnk5C;
    if (iMode == 0) {
        m_oUnkD0.Unk7F218E2C(0, a_fTime, a_wszText);
    } else if (iMode == 1) {
        m_pUnk38C->Unk7F218894(a_wszText, 1);
        m_pUnk38C->Unk7F218BB4(0);
        TUnk7F21863C *pOverlay = m_pUnk38C;
        m_iUnk398 = (a_fTime > 500.0f);
        pOverlay->m_uiFlags |= 1u;
        m_fMessageTime = a_fTime;
    }
}

void ASSeqState::HideMessage()
{
    ASSeqState *pState = this;
    if (pState->m_oUnkD0.m_iUnk5C == 0) {
        pState->m_oUnkD0.Unk7F218E98();
    } else if (pState->m_oUnkD0.m_iUnk5C == 1) {
        if (m_iUnk398 == 1) {
            pState->m_iUnk394 = 0;
            m_pUnk38C->m_uiFlags &= ~1u;
            pState->m_oUnkD0.m_pUnk60 = TNULL;
            pState->m_oUnkD0.m_pUnk64 = TNULL;
            for (TINT i = 0; i < 4; i++) {
                pState->m_aiUnk148[i] = 0;
                TUnk7F2AE5C0 *pIcon = &pState->m_aUnk158[i];
                pIcon->Unk7F2AC218();
                pIcon->m_pParent = TNULL;
                pIcon->m_uiFlags &= ~1u;
                pIcon->m_oTransform.m_aVectors[0].x = 1.0f;
                pIcon->m_oTransform.m_aVectors[0].y = 0.0f;
                pIcon->m_oTransform.m_aVectors[1].x = 0.0f;
                pIcon->m_oTransform.m_aVectors[1].y = 1.0f;
                pIcon->m_oTransform.m_aVectors[2].x = 0.0f;
                pIcon->m_oTransform.m_aVectors[2].y = 0.0f;
                if (pState->m_aiUnk138[i]) {
                    TUnk7F05A498::ms_pSingleton->Unk7F05A778(pState->m_aiUnk138[i]);
                    pState->m_aiUnk138[i] = 0;
                }
            }
            TUnk7F2AE5C0 *pName = &m_oUnk318;
            pName->m_uiFlags &= ~1u;
            pName->m_oTransform.m_aVectors[0].x = 1.0f;
            pName->m_oTransform.m_aVectors[0].y = 0.0f;
            pName->m_oTransform.m_aVectors[1].x = 0.0f;
            pName->m_oTransform.m_aVectors[1].y = 1.0f;
            pName->m_oTransform.m_aVectors[2].x = 0.0f;
            pName->m_oTransform.m_aVectors[2].y = 0.0f;
            Unk7F2AEFB4();
        } else if (!g_pfnIsVisible || g_pfnIsVisible(m_pUnk38C)) {
            TINT iFlags = m_oUnkD0.m_uiFlags;
            if (iFlags & 1) {
                pState->m_iUnk394 = 1;
                m_pUnk38C->Unk7F218BB4(1);
            }
        }
    }
}

TBOOL ASSeqState::IsMessageShown()
{
    if (m_oUnkD0.m_iUnk5C == 0)
        return m_oUnkD0.m_fUnk50 > 0.0f;
    if (m_oUnkD0.m_iUnk5C == 1) {
        TUnk7F21863C *pOverlay = m_pUnk38C;
        if (!g_pfnIsVisible || g_pfnIsVisible(pOverlay)) {
            TINT iFlags = pOverlay->m_uiFlags;
            return iFlags & 1;
        }
    }
    return TFALSE;
}

void ASSeqState::Unk7F23E46C(TINT a_iMode)
{
    m_oUnkD0.m_iUnk5C = a_iMode;
}

void ASSeqState::Unk7F23E474(TINT a_iCharacter, TINT a_iUnk)
{
    TUnk7F2AE5C0 *pIcon = TNULL;
    TINT iSlot = 0;
    if (m_aiUnk148[0] == 0) {
        m_aiUnk148[0] = 1;
        pIcon = &m_aUnk158[0];
    } else {
        for (iSlot = 1; iSlot <= 3; iSlot++) {
            if (m_aiUnk148[iSlot] == 0) {
                m_aiUnk148[iSlot] = 1;
                pIcon = &m_aUnk158[iSlot];
                break;
            }
        }
    }
    const TCHAR *szMatlib = Unk7F23EC34(a_iCharacter);
    if (szMatlib) {
        m_aiUnk138[iSlot] = TUnk7F05A498::ms_pSingleton->Unk7F05A5E4(szMatlib);
        Unk7F2AEFB4();
    }
    TUnk7F2AECAC *pEntry = Unk7F23E918(a_iCharacter);
    pIcon->Unk7F2AE640((TFLOAT)(TINT)(pEntry->m_iUnk10 - pEntry->m_iUnk08),
                (TFLOAT)(TINT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    TFLOAT af0[2], af1[2], af2[2], af3[2];
    if (a_iUnk == 0) {
        af0[0] = (TFLOAT)pEntry->m_fUnk1C; af0[1] = (TFLOAT)pEntry->m_fUnk20;
        af1[0] = (TFLOAT)pEntry->m_fUnk24; af1[1] = (TFLOAT)pEntry->m_fUnk28;
        af2[0] = (TFLOAT)pEntry->m_fUnk2C; af2[1] = (TFLOAT)pEntry->m_fUnk30;
        af3[0] = (TFLOAT)pEntry->m_fUnk34; af3[1] = (TFLOAT)pEntry->m_fUnk38;
        pIcon->Unk7F2AE684( pEntry->m_pUnk18, af0, af1, af2, af3);
        if (m_oUnkD0.m_pUnk60 == TNULL) {
            pIcon->m_iUnk2C = a_iUnk;
            pIcon->m_iUnk30 = 6;
            m_pUnk38C->m_pUnk9C->AddChildTail(pIcon);
            pIcon->m_uiUnk44 = 9;
        } else {
            pIcon->m_iUnk2C = 5;
            pIcon->m_iUnk30 = 3;
            pIcon->m_oTransform.m_aVectors[0].y = -25.0f;
            pIcon->m_oTransform.m_aVectors[1].x = 0.0f;
            m_oUnkD0.m_pUnk60->AddChildTail(pIcon);
        }
        m_oUnkD0.m_pUnk60 = pIcon;
    } else {
        af0[0] = (TFLOAT)pEntry->m_fUnk24; af0[1] = (TFLOAT)pEntry->m_fUnk28;
        af1[0] = (TFLOAT)pEntry->m_fUnk1C; af1[1] = (TFLOAT)pEntry->m_fUnk20;
        af2[0] = (TFLOAT)pEntry->m_fUnk34; af2[1] = (TFLOAT)pEntry->m_fUnk38;
        af3[0] = (TFLOAT)pEntry->m_fUnk2C; af3[1] = (TFLOAT)pEntry->m_fUnk30;
        pIcon->Unk7F2AE684( pEntry->m_pUnk18, af0, af1, af2, af3);
        if (m_oUnkD0.m_pUnk64 == TNULL) {
            pIcon->m_iUnk2C = 2;
            pIcon->m_iUnk30 = 8;
            m_pUnk38C->m_pUnk9C->AddChildTail(pIcon);
            pIcon->m_uiUnk44 = 9;
        } else {
            pIcon->m_iUnk2C = 3;
            pIcon->m_iUnk30 = 5;
            pIcon->m_oTransform.m_aVectors[0].y = 25.0f;
            pIcon->m_oTransform.m_aVectors[1].x = 0.0f;
            m_oUnkD0.m_pUnk64->AddChildTail(pIcon);
        }
        m_oUnkD0.m_pUnk64 = pIcon;
    }
    pIcon->m_uiFlags |= 1u;
    if ((TUINT)(a_iCharacter - 5) <= 3U) {
        TUnk7F2AE5C0 *pName = &m_oUnk318;
        TUnk7F2AECAC *pTitle = Unk7F2AECAC("JimmyHair");
        pName->Unk7F2AE640((TFLOAT)(TINT)(pTitle->m_iUnk10 - pTitle->m_iUnk08),
                    (TFLOAT)(TINT)(pTitle->m_iUnk14 - pTitle->m_iUnk0C));
        pName->Unk7F2AE684( pTitle->m_pUnk18, af0, af1, af2, af3);
        pName->m_iUnk2C = 1;
        pName->m_iUnk30 = 7;
        pName->m_uiFlags |= 1u;
        if (a_iUnk == 0) {
            m_oUnk318.m_oTransform.m_aVectors[2].x = 9.0f;
            m_oUnk318.m_oTransform.m_aVectors[2].y = 1.0f;
        } else {
            m_oUnk318.m_oTransform.m_aVectors[2].x = -9.0f;
            m_oUnk318.m_oTransform.m_aVectors[2].y = 1.0f;
        }
        pIcon->AddChildTail(pName);
    }
}

TUnk7F2AECAC *ASSeqState::Unk7F23E918(TINT a_iCharacter)
{
    switch (a_iCharacter) {
    case 1: return Unk7F2AECAC("BobHappy");
    case 2: return Unk7F2AECAC("BobSad");
    case 3: return Unk7F2AECAC("BobAngry");
    case 4: return Unk7F2AECAC("BobNormal");
    case 5: return Unk7F2AECAC("JimmyHappy");
    case 6: return Unk7F2AECAC("JimmySad");
    case 7: return Unk7F2AECAC("JimmyAngry");
    case 8: return Unk7F2AECAC("JimmyNormal");
    case 9: return Unk7F2AECAC("TimmyHappy");
    case 10: return Unk7F2AECAC("TimmySad");
    case 11: return Unk7F2AECAC("TimmyAngry");
    case 12: return Unk7F2AECAC("TimmyNormal");
    case 13: return Unk7F2AECAC("DannyHappy");
    case 14: return Unk7F2AECAC("DannySad");
    case 15: return Unk7F2AECAC("DannyAngry");
    case 16: return Unk7F2AECAC("DannyNormal");
    case 17: return Unk7F2AECAC("CosmoSS");
    case 18: return Unk7F2AECAC("WandaSS");
    case 19: return Unk7F2AECAC("CalamitousSS");
    case 20: return Unk7F2AECAC("VladSS");
    case 21: return Unk7F2AECAC("PlanktonSS");
    case 22: return Unk7F2AECAC("CrockerSS");
    case 23: return Unk7F2AECAC("SandySS");
    case 25: return Unk7F2AECAC("KrabsSS");
    case 26: return Unk7F2AECAC("JorgenSS");
    case 28: return Unk7F2AECAC("SamSS");
    case 29: return Unk7F2AECAC("TuckerSS");
    case 30: return Unk7F2AECAC("BoxGhostSS");
    case 31: return Unk7F2AECAC("WalkerSS");
    case 32: return Unk7F2AECAC("DutchmanSS");
    case 33: return Unk7F2AECAC("PatrickSS");
    case 34: return Unk7F2AECAC("GoddardSS");
    default: return TNULL;
    }
}

const TCHAR *ASSeqState::Unk7F23EC34(TINT a_iCharacter)
{
    switch (a_iCharacter) {
    case 1: return "data/matlibs/gui_BobHappySS.ttl";
    case 2: return "data/matlibs/gui_BobWorriedSS.ttl";
    case 3: return "data/matlibs/gui_BobAngrySS.ttl";
    case 4: return "data/matlibs/gui_BobNormalSS.ttl";
    case 5: return "data/matlibs/gui_JimmyHappySS.ttl";
    case 6: return "data/matlibs/gui_JimmyWorriedSS.ttl";
    case 7: return "data/matlibs/gui_JimmyAngrySS.ttl";
    case 8: return "data/matlibs/gui_JimmyNormalSS.ttl";
    case 9: return "data/matlibs/gui_TimmyHappySS.ttl";
    case 10: return "data/matlibs/gui_TimmyWorriedSS.ttl";
    case 11: return "data/matlibs/gui_TimmyAngrySS.ttl";
    case 12: return "data/matlibs/gui_TimmyNormalSS.ttl";
    case 13: return "data/matlibs/gui_DannyHappySS.ttl";
    case 14: return "data/matlibs/gui_DannyWorriedSS.ttl";
    case 15: return "data/matlibs/gui_DannyAngrySS.ttl";
    case 16: return "data/matlibs/gui_DannyNormalSS.ttl";
    case 18: return "data/matlibs/gui_WandaSS.ttl";
    case 19: return "data/matlibs/gui_CalamitousSS.ttl";
    case 20: return "data/matlibs/gui_VladSS.ttl";
    case 21: return "data/matlibs/gui_PlanktonSS.ttl";
    case 22: return "data/matlibs/gui_CrockerSS.ttl";
    case 25: return "data/matlibs/gui_KrabsSS.ttl";
    case 31: return "data/matlibs/gui_WalkerSS.ttl";
    default: return TNULL;
    }
}

void ASSeqState::Unk7F23EE44(TINT a_iValue)
{
    if (TUnk801956B8::IsSingletonCreated() == TTRUE)
        TUnk801956B8::ms_pSingleton->m_iUnk408 = a_iValue;
}

TBOOL ASSeqState::Unk7(void *a_pUnk)
{
    return TTRUE;
}
