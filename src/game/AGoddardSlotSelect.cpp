// Unit 0x7F1D78B4-0x7F1D8960: AGoddardSlotSelect, the state that draws the
// three save slots and lets the player pick one. See
// include/game/AGoddardSlotSelect.h.

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TUtil.h"
#include "game/AGoddardSlotSelect.h"
#include "game/T2GUIElement.h"
#include "game/TUnk7F2132F0.h"


TDEFINE_CLASS(AGoddardSlotSelect, ANTGameState, 0, 4);

AGoddardSlotSelect::AGoddardSlotSelect()
{
    m_iAnswer5C = 0;
    m_pUnk60 = TNULL;
    m_iSlot64 = 0;
    m_pState140 = TNULL;
    m_iStep144 = 0;
    m_pMenu148 = TNULL;
    m_pElement14C = TNULL;
    m_iUnk350 = 0;
    m_iUnk58 = 2;

    void *pMap = TUnk801956AC::ms_pSingleton->GetInputMap(
        TPString8::Create(TUnk80196050::GetTPString8Pool(), "FrontEndInputMap"));
    m_pInputMap = pMap;

    TFLOAT fWidth, fHeight;
    const TFLOAT fScale = 1.0f;
    T2GUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    pRoot->GetDimensions(fWidth, fHeight);

    T2GUIElement *pElement = new T2GUIElement();
    m_pElement14C = pElement;
    pElement->m_iUnk2C = 4;
    pElement->m_iUnk30 = 4;
    m_pElement14C->SetDimensions(fWidth, fHeight);
    pRoot->AddChildHead(m_pElement14C);

    m_pMenu148 = new TUnk7F20EFA4(3, m_pElement14C, 4, 4, 0xFF, -1, 10.0f, fWidth, fHeight);
    m_pMenu148->Unk7F20F5D0(0.9f, fScale);
}

AGoddardSlotSelect::~AGoddardSlotSelect()
{
    if (m_pMenu148)
        delete m_pMenu148;

    if (m_pElement14C) {
        m_pElement14C->RemoveFromParent();
        delete m_pElement14C;
    }

}

void AGoddardSlotSelect::Init(AGoddardSaveState *a_pState, TUnk7F240314 *a_pMemory)
{
    m_pState140 = a_pState;
    m_pUnk60 = a_pMemory;
}

void SlotChosenCallback(TUnk7F1D8838Data *a_pData);

TBOOL AGoddardSlotSelect::OnUpdate(TFLOAT a_fDeltaTime)
{
    AGameState::OnUpdate(a_fDeltaTime);

    if (m_pMenu148->Unk7F20FE48(a_fDeltaTime) == 2) {
        if (m_pUnk60)
            delete m_pUnk60;
        m_pUnk60 = TNULL;
        m_pState140->SetStep(5);
        RemoveSelf();
        return TTRUE;
    }

    switch (m_iStep144) {
    case 5:
        m_pMenu148->Unk7F210220(0);
        if (m_iUnk58 != 2)
            m_iStep144 = 3;
        break;
    case 1:
        m_pMenu148->Unk7F210220(0);
        AddChildState(new TUnk7F0147DC(0x3D8, &m_iUnk58, 2, 1));
        m_iStep144 = 5;
        break;
    case 2:
        m_pMenu148->Unk7F210220(0);
        AddChildState(new TUnk7F0147DC(0x3D9, &m_iUnk58, 2, 1));
        m_iStep144 = 5;
        break;
    case 3:
        if (m_iUnk58 == 1) {
            m_pMenu148->Unk7F210220(1);
            m_iStep144 = 0;
            m_iUnk58 = 2;
        } else {
            m_iUnk58 = 2;
            TUtil::MemCopy(&m_pUnk60->m_pUnkC->GetSlot(m_iSlot64)->m_oData, g_oTheApp.m_pUnk6C, 0x38);
            m_iUnk350 = m_pUnk60->m_pUnkC->GetSlot(m_iSlot64)->m_iState;
            m_pUnk60->m_pUnkC->GetSlot(m_iSlot64)->m_iState = 1;
            // Take the slots, but keep the options.
            TUnk7F240314_C0 oOptions = g_oTheApp.m_pUnk68->m_pUnkC->m_oUnkC0;
            g_oTheApp.m_pUnk68->Unk7F2405BC(m_pUnk60);
            g_oTheApp.m_pUnk68->m_pUnkC->m_oUnkC0 = oOptions;
            g_oTheApp.m_unk70 = m_iSlot64;
            TUnk7F00F70C *pMenu = new TUnk7F00F70C(&m_iAnswer5C, g_oTheApp.m_pUnk68);
            pMenu->Unk33();
            AGameStateController::ms_pSingleton->Unk7F011918(pMenu);
            m_iStep144 = 4;
        }
        break;
    case 4:
        switch (m_iAnswer5C) {
        case 0:
            m_pMenu148->Unk7F210220(1);
            m_iStep144 = 0;
            m_pUnk60->m_pUnkC->GetSlot(m_iSlot64)->m_iState = m_iUnk350;
            break;
        case 2:
            m_pState140->DeleteMemory();
            m_pState140->SetStep(0);
            RemoveSelf();
            return TTRUE;
        default:
            m_pState140->DeleteMemory();
            m_pState140->SetStep(4);
            RemoveSelf();
            return TTRUE;
        }
        break;
    }
    return TTRUE;
}

void AGoddardSlotSelect::OnInsertion()
{
    m_pMenu148->Unk7F2102EC(T2Locale::ms_pSingleton->GetString(0x151));

    TUnk8019565C3C *pColours = TUnk8019565C::ms_pSingleton->m_pUnk3C;
    TUnk7F1D7E78 oRecord;

    // The same code as the main menu's save-slot screens' (TUnk7F00E674::Unk01).
    TUINT32 uiColour0 = (TINT)(pColours->m_fUnk34 * 255.0f) << 24 |
                        (TINT)(pColours->m_fUnk38 * 255.0f) << 16 |
                        (TINT)(pColours->m_fUnk3C * 255.0f) << 8 | 0xFF;
    TUINT32 uiColour1 = (TINT)(pColours->m_fUnk10 * 255.0f) << 24 |
                        (TINT)(pColours->m_fUnk14 * 255.0f) << 16 |
                        (TINT)(pColours->m_fUnk18 * 255.0f) << 8 | 0xFF;
    TUINT32 uiColour2 = (TINT)(pColours->m_fUnk1C * 255.0f) << 24 |
                        (TINT)(pColours->m_fUnk20 * 255.0f) << 16 |
                        (TINT)(pColours->m_fUnk24 * 255.0f) << 8 | 0xFF;
    TINT iR = (TINT)(pColours->m_fUnk00 * 255.0f);
    TINT iG = (TINT)(pColours->m_fUnk04 * 255.0f);
    TINT iB = (TINT)(pColours->m_fUnk08 * 255.0f);
    TINT iA = (TINT)(pColours->m_fUnk0C * 255.0f);
    TUINT32 uiColour3 = iR << 24 | iG << 16 | iB << 8 | iA;

    TINT i;
    for (i = 0; i <= 2; i++) {
        m_aCallback[i].m_pOwner = this;
        m_aCallback[i].m_iIndex = i;

        TUnk7F2402AC oSlot = m_pUnk60->m_pUnkC->GetSlot(i)->m_oData;
        TINT16 iLevel = oSlot.GetLevel();
        if (iLevel > 13)
            iLevel = 12;

        oRecord = TUnk7F1D7E78();
        oRecord.m_p00 = TUnk801956C0::ms_pUnk801956CC;
        oRecord.m_p04 = TUnk801956C0::ms_pUnk801956C4;
        oRecord.m_p08 = TUnk801956C0::ms_pUnk801956C4;
        oRecord.m_p0C = TUnk801956C0::ms_pSingleton;
        oRecord.m_p10 = Unk7F2AECAC("HighlightBarMenu");
        oRecord.m_p14 = Unk7F2AECAC(Unk7F00F0F0(iLevel));
        oRecord.m_p18 = Unk7F2AECAC("LivesBg");
        oRecord.m_ui1C = uiColour2;
        oRecord.m_ui20 = uiColour1;
        oRecord.m_ui24 = uiColour0;
        oRecord.m_ui28 = uiColour1;
        oRecord.m_ui2C = uiColour3;

        Unk7F0124B0(m_oProp150.m_wszText, 0x40, 0x5D, PPropertyValue(i + 1));
        oRecord.m_wsz30 = m_oProp150.m_wszText;
        Unk7F012460(m_oProp1D0.m_wszText, 0x40, Unk7F00F0B8(iLevel));
        oRecord.m_wsz34 = m_oProp1D0.m_wszText;
        Unk7F0124B0(m_oProp250.m_wszText, 0x40, 0x5D, PPropertyValue(oSlot.m_aUnk00[1]));
        oRecord.m_wsz38 = m_oProp250.m_wszText;
        oRecord.m_wsz3C = TS16_LITERAL("\000X\000");

        TINT iTotal = Unk7F06D4DC();
        TINT iDone = Unk7F06D50C(iLevel);
        TFLOAT fTotal = (TFLOAT)iTotal;
        TFLOAT fPercent = (TFLOAT)iDone / fTotal * 100.0f;
        TINT iPercent = (TINT)fPercent;
        if (oSlot.m_aUnk00[3] & 1)
            iPercent = 100;
        Unk7F0124B0(m_oProp2D0.m_wszText, 0x40, 0x117, PPropertyValue(iPercent));
        oRecord.m_wsz40 = m_oProp2D0.m_wszText;
        oRecord.m_wsz44 = T2Locale::ms_pSingleton->GetString(0x11B);

        oRecord.m_f48 = pColours->m_fUnk40;
        oRecord.m_f4C = pColours->m_fUnk4C;
        oRecord.m_f50 = pColours->m_fUnk50;
        oRecord.m_f54 = pColours->m_fUnk54;
        oRecord.m_f58 = pColours->m_fUnk58;
        oRecord.m_f5C = pColours->m_fUnk44;
        oRecord.m_f60 = pColours->m_fUnk48;
        oRecord.m_f64 = pColours->m_fUnk80;
        Unk7F20F8C4(m_pMenu148, &oRecord, &SlotChosenCallback, &m_aCallback[i]);
    }

    m_pMenu148->m_pUnkC->m_iUnkBC = 1;
    UpdateEmptySlots();
    m_pMenu148->m_pUnkC->Unk7F21A84C(0);

    m_pMenu148->Unk7F2104F4(T2Locale::ms_pSingleton->GetString(0x118),
                            (TINT)(TUnk8019565C::ms_pSingleton->m_pUnk2C->m_afUnk20[0] * 255.0f) << 24 |
                            (TINT)(TUnk8019565C::ms_pSingleton->m_pUnk2C->m_afUnk20[1] * 255.0f) << 16 |
                            (TINT)(TUnk8019565C::ms_pSingleton->m_pUnk2C->m_afUnk20[2] * 255.0f) << 8 | 0xFF);

    TUnk7F2103A4 oData;
    Unk7F2039CC(4, &oData);

    TUnk7F2103A4 oCopy = oData;
    m_pMenu148->Unk7F2103A4(&oCopy);

    AGameState::OnInsertion();
}

void AGoddardSlotSelect::OnDeactivate()
{
    if (m_pMenu148)
        m_pMenu148->Unk7F210220(0);
}

void AGoddardSlotSelect::OnActivate()
{
    if (m_pMenu148)
        m_pMenu148->Unk7F210220(1);
}

TBOOL AGoddardSlotSelect::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    TBOOL bResult = TTRUE;
    return AGameState::ProcessCommand(a_iCommand, a_pEvent) ? bResult
        : m_pMenu148->ProcessCommand(a_iCommand, a_pEvent);
}

void AGoddardSlotSelect::ChooseSlot()
{
    if (m_pUnk60->m_pUnkC->GetSlot(m_iSlot64)->m_iState)
        m_iStep144 = 2;
    else
        m_iStep144 = 1;
}

void AGoddardSlotSelect::UpdateEmptySlots()
{
    for (TINT i = 0; i <= 2; i++) {
        if (m_pUnk60->m_pUnkC->GetSlot(i)->m_iState == 0) {
            TUnk7F211DF8 *pEntry = (TUnk7F211DF8 *)m_pMenu148->Unk7F2101F0(i);
            pEntry->Unk7F212F4C(T2Locale::ms_pSingleton->GetString(0x95));
            ((TUnk7F211DF8 *)m_pMenu148->Unk7F2101F0(i))->Unk7F212FF4(0);
        }
    }
    m_pMenu148->Unk7F20F970(0, TUnk8019565C::ms_pSingleton->m_pUnk3C->m_fUnk60, 0.0f, -1.0f, 50.0f);
}

void SlotChosenCallback(TUnk7F1D8838Data *a_pData)
{
    TINT iIndex = a_pData->m_iIndex;
    AGoddardSlotSelect *pOwner = a_pData->m_pOwner;
    pOwner->m_iSlot64 = iIndex;
    if (iIndex <= 2)
        a_pData->m_pOwner->ChooseSlot();
}
