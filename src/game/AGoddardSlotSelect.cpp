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
#include "game/TUnkGUIElement.h"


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
    TUnk801956D8::ms_pSingleton->GetRootElement()->GetDimensions(fWidth, fHeight);

    TUnkGUIElement *pElement = new TUnkGUIElement();
    m_pElement14C = pElement;
    pElement->m_iUnk2C = 4;
    pElement->m_iUnk30 = 4;
    pElement->SetDimensions(fWidth, fHeight);
    TUnk801956D8::ms_pSingleton->GetRootElement()->AddChildHead(m_pElement14C);

    m_pMenu148 = new TUnk7F20EFA4(3, pElement, 4, 4, 0xFF, -1, 10.0f, fWidth, fHeight);
    m_pMenu148->Unk7F20F5D0(0.9f, 1.0f);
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

void AGoddardSlotSelect::Unk7F1D7B78(AGoddardSaveState *a_pState, TUnk7F240314 *a_pMemory)
{
    m_pState140 = a_pState;
    m_pUnk60 = a_pMemory;
}

void AGoddardSlotSelect::Unk7F1D8740()
{
    TUnk7F240314_CSlot *pSlot = &m_pUnk60->m_pUnkC->m_aSlots[m_iSlot64];
    if (pSlot->m_iState)
        m_iStep144 = 2;
    else
        m_iStep144 = 1;
}

void Unk7F1D8838(TUnk7F1D8838Data *a_pData)
{
    TINT iIndex = a_pData->m_iIndex;
    AGoddardSlotSelect *pOwner = a_pData->m_pOwner;
    pOwner->m_iSlot64 = iIndex;
    if (iIndex <= 2)
        a_pData->m_pOwner->Unk7F1D8740();
}

TBOOL AGoddardSlotSelect::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    TBOOL bResult = TTRUE;
    return AGameState::ProcessCommand(a_iCommand, a_pEvent) ? bResult
        : m_pMenu148->ProcessCommand(a_iCommand, a_pEvent);
}

void AGoddardSlotSelect::OnActivate()
{
    if (m_pMenu148)
        m_pMenu148->Unk7F210220(1);
}

void AGoddardSlotSelect::OnDeactivate()
{
    if (m_pMenu148)
        m_pMenu148->Unk7F210220(0);
}

TBOOL AGoddardSlotSelect::OnUpdate(TFLOAT a_fDeltaTime)
{
    AGameState::OnUpdate(a_fDeltaTime);

    if (m_pMenu148->Unk7F20FE48(a_fDeltaTime) == 2) {
        if (m_pUnk60)
            delete m_pUnk60;
        m_pUnk60 = TNULL;
        m_pState140->Unk7F1D7474(5);
        Unk7F0111E8();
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
        AddChildState(new TUnk7F0147DC(0x3D8, &m_iAnswer5C, 2, 1));
        m_iStep144 = 5;
        break;
    case 2:
        m_pMenu148->Unk7F210220(0);
        AddChildState(new TUnk7F0147DC(0x3D9, &m_iAnswer5C, 2, 1));
        m_iStep144 = 5;
        break;
    case 3:
        if (m_iUnk58 == 1) {
            m_pMenu148->Unk7F210220(1);
            m_iStep144 = 0;
            m_iUnk58 = 2;
        } else {
            m_iUnk58 = 2;
            TUtil::MemCopy(&m_pUnk60->m_pUnkC->m_aSlots[m_iSlot64].m_oData, g_oTheApp.m_pUnk6C, 0x38);
            m_iUnk350 = m_pUnk60->m_pUnkC->m_aSlots[m_iSlot64].m_iState;
            m_pUnk60->m_pUnkC->m_aSlots[m_iSlot64].m_iState = 1;
            g_oTheApp.m_pUnk68->Unk7F2405BC(m_pUnk60);
            g_oTheApp.m_unk70 = m_iSlot64;
            TUnk7F00F70C *pMenu = new TUnk7F00F70C(&m_iAnswer5C, g_oTheApp.m_pUnk68);
            pMenu->Unk34();
            TUnk7F0115C4::ms_pSingleton->Unk7F011918(pMenu);
            m_iStep144 = 4;
        }
        break;
    case 4:
        switch (m_iAnswer5C) {
        case 0:
            m_pMenu148->Unk7F210220(1);
            m_iStep144 = m_iAnswer5C;
            m_pUnk60->m_pUnkC->m_aSlots[m_iSlot64].m_iState = m_iUnk350;
            break;
        case 2:
            m_pState140->Unk7F1D7494();
            m_pState140->Unk7F1D7474(0);
            Unk7F0111E8();
            break;
        default:
            m_pState140->Unk7F1D7494();
            m_pState140->Unk7F1D7474(4);
            Unk7F0111E8();
            break;
        }
        break;
    }
    return TTRUE;
}

void AGoddardSlotSelect::OnInsertion()
{
    TUnk80196100 *pStrings = TUnk80196100::ms_pSingleton;
    m_pMenu148->Unk7F2102EC(pStrings->GetString(0x151));

    TUnk8019565C3C *pColours = TUnk8019565C::ms_pSingleton->m_pUnk3C;

    TUnk7F1D7E78 oRecord;
    oRecord.m_p00 = TUnk801956C4::ms_pValue;
    oRecord.m_p04 = TUnk801956C4::ms_pValue;
    oRecord.m_p08 = TUnk801956C4::ms_pValue;
    oRecord.m_p0C = TUnk801956C0::ms_pSingleton;
    oRecord.m_p10 = TNULL;
    oRecord.m_p14 = TNULL;
    oRecord.m_p18 = TNULL;
    oRecord.m_ui1C = 0xFF0000FF;
    oRecord.m_ui20 = 0xFFFFFFFF;
    oRecord.m_ui24 = 0xFFFFFFFF;
    oRecord.m_ui28 = 0xFF00FF;
    oRecord.m_ui2C = 0xFF00FF;
    oRecord.m_p30 = TNULL;
    oRecord.m_p34 = TNULL;
    oRecord.m_p38 = TNULL;
    oRecord.m_sz3C = "";
    oRecord.m_p40 = TNULL;
    oRecord.m_wsz44 = TNULL;
    oRecord.m_f48 = 1.0f;
    oRecord.m_f4C = 1.0f;
    oRecord.m_f50 = 1.0f;
    oRecord.m_f58 = 0.5f;
    oRecord.m_f5C = 0.9f;
    oRecord.m_f60 = 1.0f;
    oRecord.m_f64 = 1.0f;

    TUINT32 auiColour[4];
    auiColour[0] = ((TINT)(pColours->m_fUnk34 * 255.0f) << 24)
        | ((TINT)(pColours->m_fUnk38 * 255.0f) << 16)
        | ((TINT)(pColours->m_fUnk3C * 255.0f) << 8) | 0xFF;
    auiColour[1] = ((TINT)(pColours->m_fUnk10 * 255.0f) << 24)
        | ((TINT)(pColours->m_fUnk14 * 255.0f) << 16)
        | ((TINT)(pColours->m_fUnk18 * 255.0f) << 8) | 0xFF;
    auiColour[2] = ((TINT)(pColours->m_fUnk00 * 255.0f) << 24)
        | ((TINT)(pColours->m_fUnk04 * 255.0f) << 16)
        | ((TINT)(pColours->m_fUnk08 * 255.0f) << 8)
        | (TINT)(pColours->m_fUnk0C * 255.0f);
    auiColour[3] = ((TINT)(pColours->m_fUnk1C * 255.0f) << 16)
        | ((TINT)(pColours->m_fUnk20 * 255.0f) << 8)
        | (TINT)(pColours->m_fUnk24 * 255.0f) | 0xFF;

    TINT i = 0;
    do {
        m_aCallback[i].m_pOwner = this;
        m_aCallback[i].m_iIndex = i;
        TINT iNext = i + 1;

        TUnk7F20F8C4Slot oSlot;
        TUtil::MemCopy(&oSlot, &m_pUnk60->m_pUnkC->m_aSlots[i].m_oData, sizeof(oSlot));
        TUINT16 uSlot = oSlot.m_uUnk04;
        TINT16 iSlot = (uSlot & 0x8000) ? 0 : (TINT16)uSlot;
        oSlot.m_uUnk04 = (TUINT16)iSlot;
        if (iSlot > 13)
            iSlot = 12;

        TUnk7F1D7E78 oBase;
        oBase.m_p00 = TUnk801956C4::ms_pValue;
        oBase.m_p04 = TUnk801956C4::ms_pValue;
        oBase.m_p08 = TUnk801956C4::ms_pValue;
        oBase.m_p0C = TUnk801956C0::ms_pSingleton;
        oBase.m_p10 = TNULL;
        oBase.m_p14 = TNULL;
        oBase.m_p18 = TNULL;
        oBase.m_ui1C = 0xFF0000FF;
        oBase.m_ui20 = 0xFFFFFFFF;
        oBase.m_ui24 = 0xFFFFFFFF;
        oBase.m_ui28 = 0xFF00FF;
        oBase.m_ui2C = 0xFF00FF;
        oBase.m_p30 = TNULL;
        oBase.m_p34 = TNULL;
        oBase.m_p38 = TNULL;
        oBase.m_sz3C = "";
        oBase.m_p40 = TNULL;
        oBase.m_wsz44 = TNULL;
        oBase.m_f48 = 1.0f;
        oBase.m_f4C = 1.0f;
        oBase.m_f50 = 1.0f;
        oBase.m_f58 = 0.5f;
        oBase.m_f5C = 0.9f;
        oBase.m_f60 = 1.0f;
        oBase.m_f64 = 1.0f;

        oRecord = oBase;
        oRecord.m_p00 = TUnk801956CC::ms_pSingleton;
        oRecord.m_p04 = TUnk801956C4::ms_pValue;
        oRecord.m_p08 = TUnk801956C4::ms_pValue;
        oRecord.m_p0C = TUnk801956C4::ms_pValue;
        oRecord.m_p10 = Unk7F2AECAC("HighlightBarMenu");
        oRecord.m_p14 = Unk7F2AECAC(Unk7F00F0F0(iSlot));
        oRecord.m_p18 = Unk7F2AECAC("LivesBg");
        oRecord.m_ui1C = auiColour[3];
        oRecord.m_ui20 = auiColour[1];
        oRecord.m_ui24 = auiColour[0];
        oRecord.m_ui28 = auiColour[1];
        oRecord.m_ui2C = auiColour[2];
        oRecord.m_p30 = &m_oProp150;
        oRecord.m_p34 = &m_oProp1D0;
        oRecord.m_p38 = &m_oProp250;
        oRecord.m_sz3C = "X";
        oRecord.m_p40 = &m_oProp2D0;
        oRecord.m_wsz44 = pStrings->GetString(0x11B);
        oRecord.m_f48 = pColours->m_fUnk40;
        oRecord.m_f4C = pColours->m_fUnk4C;
        oRecord.m_f50 = pColours->m_fUnk50;
        oRecord.m_f54 = pColours->m_fUnk54;
        oRecord.m_f58 = pColours->m_fUnk58;
        oRecord.m_f5C = pColours->m_fUnk44;
        oRecord.m_f60 = pColours->m_fUnk48;
        oRecord.m_f64 = pColours->m_fUnk80;

        PPropertyValue oValue(iNext);
        Unk7F0124B0(&m_oProp150, 0x40, 0x5D, &oValue);
        oValue.PPropertyValue::~PPropertyValue();

        Unk7F012460(&m_oProp1D0, 0x40, Unk7F00F0B8(iSlot));

        PPropertyValue oValue2(oSlot.m_uUnk06);
        Unk7F0124B0(&m_oProp250, 0x40, 0x5D, &oValue2);
        oValue2.PPropertyValue::~PPropertyValue();

        TINT iPercent = (TINT)(((TFLOAT)(double)Unk7F06D50C(iSlot) / (TFLOAT)(double)Unk7F06D4DC()) * 100.0f);
        if (oSlot.m_uUnk06 & 1)
            iPercent = 100;

        PPropertyValue oValue3(iPercent);
        Unk7F0124B0(&m_oProp2D0, 0x40, 0x117, &oValue3);
        oValue3.PPropertyValue::~PPropertyValue();

        Unk7F20F8C4(m_pMenu148, &oRecord, &Unk7F1D8838, &m_aCallback[i]);
        i = iNext;
    } while (i <= 2);

    m_pMenu148->m_pUnkC->m_iUnkBC = 1;
    Unk7F1D8778();
    m_pMenu148->m_pUnkC->Unk7F21A84C(0);

    TUnk8019565C30 *pUnk30 = TUnk8019565C::ms_pSingleton->m_pUnk30;
    TUINT32 uiTextColour = ((TINT)(pUnk30->m_fUnk20 * 255.0f) << 24)
        | ((TINT)(pUnk30->m_fUnk24 * 255.0f) << 16)
        | ((TINT)(pUnk30->m_fUnk28 * 255.0f) << 8) | 0xFF;
    m_pMenu148->Unk7F2104F4(pStrings->GetString(0x118), uiTextColour);

    TUnk7F2103A4 oData;
    oData.m_iUnk00 = i;
    Unk7F2039CC(4, &oData.m_iUnk00);

    TUnk7F2103A4 oCopy = oData;
    m_pMenu148->Unk7F2103A4(&oCopy);

    AGameState::OnInsertion();
}

void AGoddardSlotSelect::Unk7F1D8778()
{
    TUnk7F240314_CSlot *pSlot = m_pUnk60->m_pUnkC->m_aSlots;
    for (TINT i = 0; i <= 2; i++, pSlot++) {
        if (pSlot->m_iState == 0) {
            TUnk7F2101F0 *pEntry = m_pMenu148->Unk7F2101F0(i);
            pEntry->Unk7F212F4C(TUnk80196100::ms_pSingleton->GetString(0x95));
            m_pMenu148->Unk7F2101F0(i)->Unk7F212FF4(0);
        }
    }
    m_pMenu148->Unk7F20F970(0, TUnk8019565C::ms_pSingleton->m_pUnk3C->m_fUnk60, 0.0f, -1.0f, 50.0f);
}
