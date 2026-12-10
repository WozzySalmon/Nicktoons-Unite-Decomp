// Unit 0x7F00C614-0x7F00D43C: TUnk7F00C614, the main menu's level picker
// (include/game/TUnk7F00B270.h), and the cheat that opens every level.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TInputDeviceController.h"
#include "toshi/TInputDeviceKeyboard.h"
#include "game/TUnk7F00B270.h"
#include "game/TUnk7F20E260.h"
#include "game/AApplication.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AGoddardSlotSelect.h"
#include "game/ASoundManager.h"
#include "game/TUnk7F2AF1E8.h"
#include "game/TUnk80195698.h"
#include "game/TUnk8019565C.h"
#include "toshi/T2Locale.h"

TUnk7F00C614::TUnk7F00C614(AFrontEndMainMenuState *a_pState, TUnk7F240314 *a_pMemory)
    : TUnk7F00B270(a_pState, 4)
{
    m_iSelected = 0;
    m_iFirst = 0;
    m_iLevel = -1;
    m_iUnk44 = 0;
    m_iNumShown = 0;
    m_pMemory = a_pMemory;
    m_iUnk08 = 3;
    for (TINT i = 0; i < 2; i++)
        m_apArrows[i] = TNULL;
}

TUnk7F00C614::~TUnk7F00C614()
{
    Unk7F00D33C();
}

void TUnk7F00C614::Unk01()
{
    Unk7F00CB30();
    TUnk80195698::ms_pSingleton->Unk7F026EB8(1, 0);
}

void TUnk7F00C614::Unk02()
{
    TUnk80195698::ms_pSingleton->Unk7F026EB8(0, 1);
}

void TUnk7F00C614::Unk08()
{
    if (m_pMenu)
        m_pMenu->Unk7F210220(TFALSE);
}

void TUnk7F00C614::Unk07()
{
    if (m_pMenu)
        m_pMenu->Unk7F210220(TTRUE);
}

void TUnk7F00C614::Unk06(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Unk7F20FE48(a_fDeltaTime) == 2)
        m_iUnk08 = 1;

    switch (m_iUnk08) {
    case 1:
        SwitchTo(new TUnk7F00AFB8(m_pState, m_pMemory));
        m_iUnk08 = 0;
        break;
    case 2:
        if (m_pMemory)
            delete m_pMemory;
        if (m_iLevel == 0)
            m_iLevel = 0xE;
        m_pState->Unk7F0076A0(m_iLevel);
        SwitchTo(TNULL);
        break;
    case 0:
    case 3:
        // Waiting for a choice.
        break;
    }
}

// While the left shoulder button or the ` key is held, the commands and
// buttons go to the cheat-code reader (TUnk80195698) instead of the menu.
TBOOL TUnk7F00C614::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (a_pEvent->m_pSource->IsDown(TInputDeviceController::BUTTON_SHOULDER_LEFT_1) == TTRUE ||
        a_pEvent->m_pSource->IsDown(TInputDeviceKeyboard::KEY_GRAVE))
        return TTRUE;
    if (Unk7F00CAAC(a_iCommand, a_pEvent) == TTRUE)
        return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
    return TFALSE;
}

void TUnk7F00C614::Unk05(const TInputInterface::InputEvent *a_pEvent)
{
    if (a_pEvent->m_pSource->IsDown(TInputDeviceController::BUTTON_SHOULDER_LEFT_1) == TTRUE ||
        a_pEvent->m_pSource->IsDown(TInputDeviceKeyboard::KEY_GRAVE)) {
        if (a_pEvent->m_eEventType == TInputInterface::EVENT_TYPE_GONE_DOWN)
            TUnk80195698::ms_pSingleton->Unk7F026F08(*a_pEvent);
    }
}

TBOOL TUnk7F00C614::ProcessInput(const TInputInterface::InputEvent *a_pEvent)
{
    if (a_pEvent->m_pSource->IsDown(TInputDeviceController::BUTTON_SHOULDER_LEFT_1) == TTRUE ||
        a_pEvent->m_pSource->IsDown(TInputDeviceKeyboard::KEY_GRAVE))
        return TTRUE;

    TINT iCommand = TUnk7F20EFA4::Unk7F2100B8(a_pEvent);
    TBOOL bPass = TFALSE;
    if (a_pEvent->m_eEventType == TInputInterface::EVENT_TYPE_REPEAT)
        bPass = Unk7F00CAAC(iCommand, a_pEvent);
    if (bPass == TTRUE)
        return TUnk7F00B270::ProcessInput(a_pEvent);
    return TFALSE;
}

TBOOL TUnk7F00C614::Unk7F00CAAC(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    TBOOL bResult = TTRUE;

    if (a_pEvent->m_eEventType == TInputInterface::EVENT_TYPE_GONE_DOWN ||
        a_pEvent->m_eEventType == TInputInterface::EVENT_TYPE_REPEAT) {
        m_iSelected = m_pMenu->m_pUnkC->Unk7F038B4C();
        switch (a_iCommand) {
        case 0x10:
            bResult = Unk7F00CE64();
            break;
        case 0x11:
            bResult = Unk7F00CCF0();
            break;
        }
    }

    return bResult;
}

void Unk7F00CCD4(void *a_pData);

void TUnk7F00C614::Unk7F00CB30()
{
    m_pMenu->Unk7F2102EC(T2Locale::ms_pSingleton->GetString(0x11A));

    TUnk7F2402AC *pSave = g_oTheApp.m_pUnk6C;
    for (TINT i = 0; i <= 3; i++) {
        Entry *pEntry = &m_aEntries[i];
        TINT iLevel = m_iFirst + i;
        if (iLevel > 12)
            continue;
        if (iLevel < 0)
            continue;

        pEntry->m_iIndex = iLevel;
        pEntry->m_pScreen = this;
        TUnk7F038B90 *pItem = m_pMenu->Unk7F20F5DC(T2Locale::ms_pSingleton->GetString(Unk7F00F0B8(iLevel)),
                                                   Unk7F00CCD4, pEntry, TUnk801956C0::ms_pUnk801956C4,
                                                   TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk68, -1.0f);
        if (pSave->GetLevel() >= pEntry->m_iIndex) {
            pItem->SetEnabled(TTRUE);
            m_iNumShown++;
        } else {
            pItem->m_uiFlags &= ~1;
        }
    }

    TUnk8019565C2C *pColours = TUnk8019565C::ms_pSingleton->m_pUnk2C;
    m_pMenu->Unk7F20F970(m_iSelected, pColours->m_fUnk60, pColours->m_fUnk64, pColours->m_fUnk70, 50.0f);
    m_pMenu->m_pUnkC->Unk7F21B3A4(TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk74);
    m_pMenu->m_pUnkC->Unk7F21B3D0(TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk74);
    m_pMenu->m_pUnkC->m_iUnkB0 = 1;
    Unk7F00CF20();
    TUnk7F00B270::Unk01();
}

// The entries' callback: a_pData is the entry's Entry (screen, level).
void Unk7F00CCD4(void *a_pData)
{
    TUnk7F00B270::Entry *pEntry = static_cast<TUnk7F00B270::Entry *>(a_pData);
    static_cast<TUnk7F00C614 *>(pEntry->m_pScreen)->m_iLevel = pEntry->m_iIndex;
    pEntry->m_pScreen->m_iUnk08 = 2;
}

TBOOL TUnk7F00C614::Unk7F00CCF0()
{
    TUnk7F2402AC *pSave = g_oTheApp.m_pUnk6C;
    TINT iLevel = m_iSelected + m_iFirst + 1;
    while (iLevel < Unk7F06D4DC() && iLevel > pSave->GetLevel())
        iLevel++;

    TBOOL bOnPage;
    if (iLevel >= m_iFirst && iLevel < m_iFirst + m_iNumShown) {
        bOnPage = TTRUE;
    } else if (iLevel == 13 || iLevel > pSave->GetLevel()) {
        bOnPage = TFALSE;
        ASoundManager::ms_pSingleton->Unk7F03CBE8(1);
    } else {
        Unk7F00CDE4(iLevel - m_iNumShown + 1, TFALSE);
        bOnPage = TFALSE;
    }
    return bOnPage;
}

void TUnk7F00C614::Unk7F00CDE4(TINT a_iFirst, TBOOL a_bAtTop)
{
    m_iFirst = a_iFirst;
    m_iUnk44 = 0;
    if (!a_bAtTop)
        m_iSelected = m_iNumShown - 1;
    else
        m_iSelected = 0;
    m_iNumShown = 0;

    Unk7F00D33C();
    ASoundManager::ms_pSingleton->Unk7F03CBE8(7);
    Unk7F00B460(4);
    Unk7F00CB30();
}

TBOOL TUnk7F00C614::Unk7F00CE64()
{
    TUnk7F2402AC *pSave = g_oTheApp.m_pUnk6C;
    TINT iLevel = m_iSelected + m_iFirst - 1;
    while (iLevel >= 0 && iLevel > pSave->GetLevel())
        iLevel--;

    TBOOL bOnPage;
    if (iLevel >= m_iFirst && iLevel < m_iFirst + m_iNumShown) {
        bOnPage = TTRUE;
    } else if (iLevel == -1) {
        bOnPage = TFALSE;
        ASoundManager::ms_pSingleton->Unk7F03CBE8(1);
    } else {
        Unk7F00CDE4(iLevel, TTRUE);
        bOnPage = TFALSE;
    }
    return bOnPage;
}

void TUnk7F00C614::Unk7F00CF20()
{
    const TFLOAT fWidthScale = 1.0f;
    TFLOAT fWidth, fHeight;
    TFLOAT afTransform[6];
    TVector2 oUV0, oUV1, oUV2, oUV3;

    TUnk8019565C2C *pColours = TUnk8019565C::ms_pSingleton->m_pUnk2C;
    TUINT32 uiColour = (TINT)(pColours->m_afUnk48[0] * 255.0f) << 24 |
                       (TINT)(pColours->m_afUnk48[1] * 255.0f) << 16 |
                       (TINT)(pColours->m_afUnk48[2] * 255.0f) << 8 | 0xFF;

    TUnk7F2AECAC *pMaterial = Unk7F2AECAC("LocationIcon");

    // The up arrow: the picture upside down.
    m_apArrows[0] = new TUnk7F20E260();
    m_apArrows[0]->Unk7F20E338((TFLOAT)(pMaterial->m_iUnk10 - pMaterial->m_iUnk08),
                               (TFLOAT)(pMaterial->m_iUnk14 - pMaterial->m_iUnk0C));
    m_apArrows[0]->Unk7F20E35C(pMaterial);
    m_apArrows[0]->SetAttachment(4, 4);
    m_apArrows[0]->m_oPicture.m_iUnk3C = uiColour;
    m_pMenu->m_pUnkC->AddChildTail(m_apArrows[0]);

    m_apArrows[0]->m_oPicture.Unk7F2AE748(&oUV0, &oUV1, &oUV2, &oUV3);
    m_apArrows[0]->m_oPicture.Unk7F2AE6CC(&oUV2, &oUV3, &oUV0, &oUV1);

    // The down arrow.
    m_apArrows[1] = new TUnk7F20E260();
    m_apArrows[1]->Unk7F20E338((TFLOAT)(pMaterial->m_iUnk10 - pMaterial->m_iUnk08),
                               (TFLOAT)(pMaterial->m_iUnk14 - pMaterial->m_iUnk0C));
    m_apArrows[1]->Unk7F20E35C(pMaterial);
    m_apArrows[1]->SetAttachment(4, 4);
    m_apArrows[1]->m_oPicture.m_iUnk3C = uiColour;
    m_pMenu->m_pUnkC->AddChildTail(m_apArrows[1]);

    m_pMenu->m_pUnkC->GetDimensions(fWidth, fHeight);

    // Up while earlier levels are hidden, down while later ones the save has
    // reached are.
    TINT iLast = g_oTheApp.m_pUnk6C->GetLevel();
    if (iLast > 12)
        iLast = 12;
    if (m_iNumShown > 3 && iLast >= m_iNumShown) {
        if (m_iFirst == 0) {
            m_apArrows[0]->m_uiFlags &= ~1;
            m_apArrows[1]->m_uiFlags |= 1;
        } else if (m_iFirst + m_iNumShown - 1 < iLast) {
            m_apArrows[0]->m_uiFlags |= 1;
            m_apArrows[1]->m_uiFlags |= 1;
        } else {
            m_apArrows[0]->m_uiFlags |= 1;
            m_apArrows[1]->m_uiFlags &= ~1;
        }
    } else {
        m_apArrows[0]->m_uiFlags &= ~1;
        m_apArrows[1]->m_uiFlags &= ~1;
    }

    m_apArrows[0]->Unk7F2AC944(0.0f, -fHeight * TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk5C, 0.0f);
    m_apArrows[1]->Unk7F2AC944(0.0f, fHeight * TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk5C, 0.0f);

    // Both arrows scaled in height.
    TFLOAT *pTransform = (TFLOAT *)&m_apArrows[0]->m_oTransform;
    TFLOAT fScale = TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk6C;
    Unk7F2AF1E8((TVector4 *)afTransform);
    afTransform[0] = fWidthScale;
    afTransform[1] = 0.0f;
    afTransform[2] = 0.0f;
    afTransform[3] = fScale;
    afTransform[4] = 0.0f;
    afTransform[5] = 0.0f;
    Unk7F2AF228(pTransform, afTransform);

    pTransform = (TFLOAT *)&m_apArrows[1]->GetTransform();
    fScale = TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk6C;
    Unk7F2AF1E8((TVector4 *)afTransform);
    afTransform[0] = fWidthScale;
    afTransform[1] = 0.0f;
    afTransform[2] = 0.0f;
    afTransform[3] = fScale;
    afTransform[4] = 0.0f;
    afTransform[5] = 0.0f;
    Unk7F2AF228(pTransform, afTransform);
}


void TUnk7F00C614::Unk7F00D33C()
{
    for (TINT i = 0; i < 2; i++) {
        if (m_apArrows[i]) {
            m_apArrows[i]->RemoveFromParent();
            delete m_apArrows[i];
            m_apArrows[i] = TNULL;
        }
    }
}

// A cheat: opens every level and, when the level picker is showing, shows
// its first page again.
void Unk7F00D3BC()
{
    g_oTheApp.m_pUnk6C->m_aUnk00[2] = 0xF;
    AGameState *pState = TUnk7F0115C4::ms_pSingleton->GetCurrentState();
    if (pState->IsA(&AFrontEndMainMenuState::ms_oClass) == TTRUE)
        static_cast<TUnk7F00C614 *>(static_cast<AFrontEndMainMenuState *>(pState)->m_pUnk58)->Unk7F00CDE4(0, TTRUE);
}
