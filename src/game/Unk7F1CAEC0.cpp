// Unit 0x7F1CAEC0-0x7F1D0750: the in-game (pause) menu's screens and the
// weapon upgrade screen's info element. TUnk7F1CAEC0 is the screens' base
// (include/game/TUnk7F1CAEC0.h).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TInputGCDeviceController.h"
#include "toshi/TPString8.h"
#include "game/TUnk7F1CAEC0.h"
#include "game/TUnk7F1CBB30.h"
#include "game/TUnk7F1CEA3C.h"
#include "game/TUnk7F2029D8.h"
#include "game/TUnk7F1D08E0.h"
#include "game/AApplication.h"
#include "game/ASoundManager.h"
#include "game/TUnk80195710.h"
#include "game/TUnk7F1C84DC.h"
#include "game/AInGameMainMenuState.h"
#include "game/ANickToonsWorldState.h"
#include "game/TUnk80195D0C.h"
#include "game/TUnk7F20E4B0.h"
#include "game/TUnk7F20BF94.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk801956D8.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk80195958.h"
#include "game/TUnk80195698.h"
#include "toshi/TMath.h"
#include "game/AGoddardSaveState.h"
#include "game/AWeaponGhostFist.h"
#include "game/AWeaponUpgradeInfoState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/AInputMapManager.h"
#include "game/ASSeqState.h"
#include "game/TUnk7F2AECAC.h"
#include "game/TUnk801956C0.h"
#include "game/TUnk801956A0.h"
#include "game/TUnk7F02FA7C.h"
#include "game/TUnk7F02FA7C.h"
#include "game/AControllerRemovedState.h"

extern TCHAR lbl_800A5004[];

TUnk7F1CAEC0::TUnk7F1CAEC0(AInGameMainMenuState *a_pState, TINT a_iNumItems)
{
    m_pState = a_pState;
    m_iUnk08 = -1;
    m_pMenu = TNULL;
    m_pElement = TNULL;
    m_pDevice = TNULL;
    m_iUnk118 = 2;
    m_wszName = TS16_LITERAL("\000\000");

    if (a_iNumItems > 0) {
        TFLOAT fWidth, fHeight;
        TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
        pRoot->GetDimensions(fWidth, fHeight);

        TUnkGUIElement *pElement = new TUnkGUIElement();
        m_pElement = pElement;
        pElement->m_iUnk30 = pElement->m_iUnk2C = 4;
        const TFLOAT fScale = 0.75f;
        m_pElement->SetDimensions(fWidth * fScale, fHeight);
        pRoot->AddChildTail(m_pElement);

        m_pMenu = new TUnk7F20EFA4(a_iNumItems, m_pElement, 4, 4, 0xFF, -1, 10.0f, fWidth * fScale, fHeight);
    }
}

TUnk7F1CAEC0::~TUnk7F1CAEC0()
{
    if (m_pMenu) {
        delete m_pMenu;
        m_pMenu = TNULL;
    }
    TUnkGUIElement *pElement = m_pElement;
    if (pElement) {
        pElement->RemoveFromParent();
        delete m_pElement;
        m_pElement = TNULL;
    }
}

void TUnk7F1CAEC0::Unk01()
{
    if (m_pMenu->m_pUnk38 != TNULL) {
        TUnk8019565C2C *pColours = TUnk8019565C::ms_pSingleton->m_pUnk2C;
        m_pMenu->m_pUnk38->SetColourB((TINT)(pColours->m_afUnk2C[0] * 255.0f) << 24 |
                                     (TINT)(pColours->m_afUnk2C[1] * 255.0f) << 16 |
                                     (TINT)(pColours->m_afUnk2C[2] * 255.0f) << 8 | 0xFF);
    }

    TUnkGUIElement *pBar = m_pMenu->m_pUnk2C;
    if (pBar != TNULL) {
        TUnk8019565C2C *pColours = TUnk8019565C::ms_pSingleton->m_pUnk2C;
        pBar->m_iUnk3C = (TINT)(pColours->m_afUnk38[0] * 255.0f) << 24 |
                         (TINT)(pColours->m_afUnk38[1] * 255.0f) << 16 |
                         (TINT)(pColours->m_afUnk38[2] * 255.0f) << 8 | 0xFF;
    }

    if (Unk12())
        Unk7F1CB7D0();
}

void TUnk7F1CAEC0::SwitchTo(TUnk7F1CAEC0 *a_pNext)
{
    m_pState->SetMenu(a_pNext);
    Unk02();
    delete this;
}

void TUnk7F1CAEC0::SetDevice(TInputDevice *a_pDevice)
{
    if (m_pDevice != a_pDevice) {
        TINT iPlayer = 5;
        m_pDevice = a_pDevice;
        TBOOL bPlayers = TUnk80195D14::IsSingletonCreated();
        if (bPlayers == TTRUE && a_pDevice != TNULL) {
            TClass *pClass = &TInputDeviceController::ms_oClass;
            if (a_pDevice->GetClass()->IsA(pClass) == TTRUE) {
                iPlayer = TUnk80195D14::ms_pSingleton->Unk7F1C69C4(m_pDevice);
                TClass *pGCClass = &TInputGCDeviceController::ms_oClass;
                if (a_pDevice->GetClass()->IsA(pGCClass) == TTRUE) {
                    TInputDeviceController *pController = (TInputDeviceController *)a_pDevice;
                    Unk7F0124B0(m_wszUnk18, 0x40, 0x3E6, PPropertyValue(pController->GetPortIndex() + 1));
                    Unk7F0124B0(m_wszUnk98, 0x40, 0x3E7, PPropertyValue(m_wszUnk18, 0));
                }
            }
        }
        switch (iPlayer) {
        case 0:
            m_wszName = T2Locale::ms_pSingleton->GetString(0x62);
            break;
        case 1:
            m_wszName = T2Locale::ms_pSingleton->GetString(0x63);
            break;
        case 2:
            m_wszName = T2Locale::ms_pSingleton->GetString(0x64);
            break;
        case 3:
            m_wszName = T2Locale::ms_pSingleton->GetString(0x65);
            break;
        default:
            m_wszName = TS16_LITERAL("\000\000");
            break;
        }
    }
}

TBOOL TUnk7F1CAEC0::ProcessInput(const TInputInterface::InputEvent *a_pEvent)
{
    return m_pMenu == TNULL ? TFALSE : m_pMenu->ProcessInput(a_pEvent);
}

void TUnk7F1CAEC0::Unk7F1CB490(TINT a_iOn)
{
    if (a_iOn == 1) {
        TUnk80195710 *pMusic = TUnk80195710::ms_pSingleton;
        ASoundManager *pSound = ASoundManager::ms_pSingleton;
        pMusic->m_iUnk44 = 0;
        pSound->Unk7F03E060(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music"), 1);
    } else {
        ASoundManager *pSound = ASoundManager::ms_pSingleton;
        pSound->Unk7F03E060(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music"), 0);
        TUnk80195710::ms_pSingleton->m_iUnk44 = 1;
    }
}

void TUnk7F1CAEC0::Unk7F1CB594(TINT a_iOn)
{
    if (a_iOn == 1) {
        ASoundManager::ms_pSingleton->Unk7F03E060(TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame"), 1);
        ASoundManager::ms_pSingleton->Unk7F03E060(TPString8::Create(TUnk80196050::GetTPString8Pool(), "VO"), 1);
        ASoundManager::ms_pSingleton->Unk7F03E060(TPString8::Create(TUnk80196050::GetTPString8Pool(), "GUI"), 1);
    } else {
        ASoundManager::ms_pSingleton->Unk7F03E060(TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame"), 0);
        ASoundManager::ms_pSingleton->Unk7F03E060(TPString8::Create(TUnk80196050::GetTPString8Pool(), "VO"), 0);
        ASoundManager::ms_pSingleton->Unk7F03E060(TPString8::Create(TUnk80196050::GetTPString8Pool(), "GUI"), 0);
    }
}

void TUnk7F1CAEC0::Unk7F1CB7D0()
{
    if (m_pMenu != TNULL) {
        TUnk801956AC::ms_pSingleton->Unk7F02D464(m_pState->m_pInputMap);
        TUnk7F2103A4 oData;
        TUnk7F2103A4 *pData = &oData;
        Unk7F2039CC(m_iUnk118, pData);
        TUnk7F2103A4 oCopy = *pData;
        m_pMenu->Unk7F2103A4(&oCopy);
        TUnk801956AC::ms_pSingleton->Unk7F02D4A8();
    }
}

void TUnk7F1CAEC0::Unk7F1CB8A8(TINT a_iNumItems)
{
    if (m_pMenu)
        delete m_pMenu;
    m_pMenu = TNULL;
    TFLOAT fWidth, fHeight;
    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    pRoot->GetDimensions(fWidth, fHeight);
    if (m_pElement)
        delete m_pElement;
    const TFLOAT fScale = 1.0f;
    TUnkGUIElement *pElement = new TUnkGUIElement();
    m_pElement = pElement;
    pElement->m_iUnk30 = pElement->m_iUnk2C = 4;
    m_pElement->SetDimensions(fWidth * 0.75f, fHeight);
    pRoot->AddChildTail(m_pElement);
    m_pMenu = new TUnk7F20EFA4(a_iNumItems, m_pElement, 4, 4, 0xFF, -1, 10.0f, fWidth, fHeight);
    m_pMenu->Unk7F20F5D0(0.9f, fScale);
}

void TUnk7F1CAEC0::Unk05(const TInputInterface::InputEvent *a_pEvent)
{
}

TBOOL TUnk7F1CAEC0::Unk06(void *a_pUnk)
{
    return TFALSE;
}

TBOOL TUnk7F1CAEC0::Unk07(void *a_pUnk)
{
    return TFALSE;
}

TBOOL TUnk7F1CAEC0::Unk12()
{
    return TTRUE;
}

// --- TUnk7F1CBA30 and the options screen TUnk7F1CBB30 ---

TUnk7F1CBA30::TUnk7F1CBA30(TUnk7F1CBB30 *a_pScreen)
    : SaveLoadSKU(g_oTheApp.m_pUnk68, 1)
{
    m_pScreen = a_pScreen;
}

void TUnk7F1CBA30::OnRemoval()
{
    m_pScreen->Unk7F1CBAC8(m_iResult == 1);
    SaveLoadSKU::OnRemoval();
}

void TUnk7F1CBB30::Unk7F1CBAC8(TINT a_iFlag)
{
    Unk7F1CD124(1);
    if (a_iFlag == 1) {
        m_iUnk08 = 3;
    } else {
        if (m_pState->m_pUnk58)
            m_pState->m_pUnk58->m_uiFlags |= 1;
        m_iUnk08 = 5;
    }
}

TUnk7F1CBB30::TUnk7F1CBB30(AInGameMainMenuState *a_pState, TINT a_iFlag)
    : TUnk7F1CAEC0(a_pState, 5), m_pUnk124(TNULL), m_pUnk128(TNULL), m_pUnk12C(TNULL),
      m_pUnk130(TNULL), m_fUnk134(0.0f), m_fUnk138(0.0f), m_fUnk13C(0.0f), m_iUnk140(1), m_iUnk144(a_iFlag),
      m_iUnk148(0), m_iUnk14C(0)
{
    m_iUnk08 = 5;
    m_pSelf = this;
    if (a_iFlag == 0)
        Unk7F1CB8A8(4);
}

TUnk7F1CBB30::~TUnk7F1CBB30()
{
}

// The colour (red, green, blue and alpha, 0 to 1) as 0xRRGGBBAA.
inline TUINT32 UnkColour(TFLOAT a_fR, TFLOAT a_fG, TFLOAT a_fB, TFLOAT a_fA)
{
    return (TINT)(a_fR * 255.0f) << 24 | (TINT)(a_fG * 255.0f) << 16 | (TINT)(a_fB * 255.0f) << 8 |
           (TINT)(a_fA * 255.0f);
}

void TUnk7F1CBB30::Unk01()
{
    TUnk8019565C34 *pLook = TUnk8019565C::ms_pSingleton->m_pUnk34;
    TUINT32 uiColour30 = UnkColour(pLook->m_afUnk30[0], pLook->m_afUnk30[1], pLook->m_afUnk30[2], 1.0f);
    TUINT32 uiColour0C = UnkColour(pLook->m_afUnk0C[0], pLook->m_afUnk0C[1], pLook->m_afUnk0C[2], 1.0f);
    TUINT32 uiColour18 = UnkColour(pLook->m_afUnk18[0], pLook->m_afUnk18[1], pLook->m_afUnk18[2], 1.0f);
    TUINT32 uiColour24 = UnkColour(pLook->m_afUnk24[0], pLook->m_afUnk24[1], pLook->m_afUnk24[2], 1.0f);
    TUINT32 uiColour = UnkColour(pLook->m_afColour[0], pLook->m_afColour[1], pLook->m_afColour[2], 1.0f);

    m_pMenu->Unk7F2102EC(T2Locale::ms_pSingleton->GetString(0x163));

    if (m_iUnk144 == 1) {
        TUnk7F20F818 oEntry;
        oEntry.m_pFont = TUnk801956C0::ms_pUnk801956C4;
        oEntry.m_pMaterial = Unk7F2AECAC("HighlightBarMenu");
        oEntry.m_uiColour = uiColour;
        oEntry.m_wszTitle = T2Locale::ms_pSingleton->GetString(0x3BA);
        oEntry.m_wszOn = T2Locale::ms_pSingleton->GetString(0x16F);
        oEntry.m_wszOff = T2Locale::ms_pSingleton->GetString(0x170);
        oEntry.m_fUnk20 = pLook->m_fUnk3C;
        oEntry.m_fUnk24 = pLook->m_fUnk50;
        oEntry.m_fUnk28 = pLook->m_fUnk4C;
        oEntry.m_fUnk18 = pLook->m_fUnk44;
        oEntry.m_fUnk1C = pLook->m_fUnk48;
        m_pUnk130 = m_pMenu->Unk7F20F818(oEntry, TNULL, &m_pSelf);
    }

    {
        TUnk7F20F818 oEntry;
        oEntry.m_pFont = TUnk801956C0::ms_pUnk801956C4;
        oEntry.m_pMaterial = Unk7F2AECAC("HighlightBarMenu");
        oEntry.m_uiColour = uiColour;
        oEntry.m_wszTitle = T2Locale::ms_pSingleton->GetString(0x16C);
        oEntry.m_wszOn = T2Locale::ms_pSingleton->GetString(0x16E);
        oEntry.m_wszOff = T2Locale::ms_pSingleton->GetString(0x16D);
        oEntry.m_fUnk20 = pLook->m_fUnk3C;
        oEntry.m_fUnk24 = pLook->m_fUnk40;
        oEntry.m_fUnk28 = pLook->m_fUnk4C;
        oEntry.m_fUnk18 = pLook->m_fUnk44;
        oEntry.m_fUnk1C = pLook->m_fUnk48;
        m_pUnk12C = m_pMenu->Unk7F20F818(oEntry, TNULL, &m_pSelf);

        TUnk7F213EE8Record oRecord;
        oRecord.m_pSection00 = Unk7F2AECAC("HighlightBarMenu");
        oRecord.m_pSection04 = Unk7F2AECAC("scroll3");
        oRecord.m_pSection08 = Unk7F2AECAC("scroll1");
        oRecord.m_pSection0C = Unk7F2AECAC("scroll0");
        oRecord.m_pSection10 = Unk7F2AECAC("scroll2");
        oRecord.m_fUnk14 = pLook->m_fUnk4C;
        oRecord.m_oUnk18 = uiColour0C;
        oRecord.m_oUnk1C = uiColour18;
        oRecord.m_oUnk20 = uiColour24;
        oRecord.m_oUnk24 = uiColour30;
        oRecord.m_oUnk28 = uiColour;
        oRecord.m_fUnk2C = TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk00;
        oRecord.m_fUnk30 = TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk0C;
        oRecord.m_fUnk34 = TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk10;
        oRecord.m_fUnk38 = TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk08;
        oRecord.m_wszLabel = T2Locale::ms_pSingleton->GetString(0x164);
        oRecord.m_pFont = TUnk801956C0::ms_pUnk801956C4;
        oRecord.m_fUnk44 = pLook->m_fUnk44;
        oRecord.m_fScale = pLook->m_fUnk48;
        m_pUnk124 = m_pMenu->Unk7F20F76C(&oRecord, TNULL, &m_pSelf);
    }

    {
        TUnk7F213EE8Record oRecord;
        oRecord.m_pSection00 = Unk7F2AECAC("HighlightBarMenu");
        oRecord.m_pSection04 = Unk7F2AECAC("scroll3");
        oRecord.m_pSection08 = Unk7F2AECAC("scroll1");
        oRecord.m_pSection0C = Unk7F2AECAC("scroll0");
        oRecord.m_pSection10 = Unk7F2AECAC("scroll2");
        oRecord.m_fUnk14 = pLook->m_fUnk4C;
        oRecord.m_oUnk18 = uiColour0C;
        oRecord.m_oUnk1C = uiColour18;
        oRecord.m_oUnk20 = uiColour24;
        oRecord.m_oUnk24 = uiColour30;
        oRecord.m_oUnk28 = uiColour;
        oRecord.m_fUnk2C = TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk04;
        oRecord.m_fUnk30 = TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk0C;
        oRecord.m_fUnk34 = TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk10;
        oRecord.m_fUnk38 = TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk08;
        oRecord.m_wszLabel = T2Locale::ms_pSingleton->GetString(0x165);
        oRecord.m_pFont = TUnk801956C0::ms_pUnk801956C4;
        oRecord.m_fUnk44 = pLook->m_fUnk44;
        oRecord.m_fScale = pLook->m_fUnk48;
        m_pUnk128 = m_pMenu->Unk7F20F76C(&oRecord, TNULL, &m_pSelf);
    }

    m_pMenu->Unk7F20F5DC(T2Locale::ms_pSingleton->GetString(0x167), (void (*)(void *))Unk7F1CCFDC, &m_pSelf,
                         TNULL, -1.0f, -1.0f)
        ->SetAttachment(3, 3);

    m_pUnk124->Unk7F214EC4(
        ASoundManager::ms_pSingleton->Unk7F03D688(TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame")));
    m_pUnk128->Unk7F214EC4(
        ASoundManager::ms_pSingleton->Unk7F03D688(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music")));
    m_fUnk13C = m_pUnk124->m_fValue;
    m_fUnk138 = m_pUnk128->m_fValue;

    Unk7F1CD0C8();
    if (m_iUnk144 == 1)
        Unk7F1CD3A8();
    m_pMenu->Unk7F20F970(-1, 0.0f, 0.0f, -1.0f, 50.0f);
    m_iUnk148 = m_pUnk12C->m_iValue;
    if (m_iUnk144 == 1)
        m_iUnk14C = m_pUnk130->m_iValue;
    TUnk7F1CAEC0::Unk01();
}

void TUnk7F1CBB30::Unk02()
{
}

void TUnk7F1CBB30::Unk09()
{
}

void TUnk7F1CBB30::Unk10()
{
}

void TUnk7F1CBB30::Unk7F1CCFDC(TUnk7F1CBB30Entry *a_pEntry)
{
    a_pEntry->m_pScreen->m_iUnk08 = 2;
}

TFLOAT TUnk7F1CBB30::Unk7F1CCFEC()
{
    return m_pUnk124->m_fValue;
}

TFLOAT TUnk7F1CBB30::Unk7F1CCFF8()
{
    return m_pUnk128->m_fValue;
}

TBOOL TUnk7F1CBB30::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    TBOOL bResult = TFALSE;
    TInputDevice *pSource = a_pEvent->m_pSource;
    if (m_pDevice == pSource || m_iUnk144 == 0) {
        bResult = m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
        if (a_pEvent->m_eEventType == 0 || a_pEvent->m_eEventType == 2) {
            switch (a_iCommand) {
            case 0x12:
            case 0x13:
                Unk7F1CD004();
                break;
            }
        }
    }
    return bResult;
}

TBOOL TUnk7F1CBB30::ProcessInput(const TInputInterface::InputEvent *a_pEvent)
{
    TInputDevice *pSource = a_pEvent->m_pSource;
    if (m_pDevice == pSource || m_iUnk144 == 0) {
        if (a_pEvent->m_eEventType == 2) {
            switch (a_pEvent->m_iDoodad) {
            case 0x10002:
            case 0x10004:
            case 0x10012:
            case 0x10014:
                Unk7F1CD004();
                break;
            }
        }
        return TUnk7F1CAEC0::ProcessInput(a_pEvent);
    }
    return TFALSE;
}

void TUnk7F1CBB30::Unk08(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Unk7F20FE48(a_fDeltaTime) == 2)
        m_iUnk08 = 4;

    // The music plays only while its slider is not selected.
    if (m_iUnk144 == 1) {
        TUnk80195710 *pMusic = TUnk80195710::ms_pSingleton;
        if (m_pUnk128 == m_pMenu->m_pUnkC->m_pUnkB8) {
            if (m_iUnk140 == 1) {
                ASoundManager::ms_pSingleton->Unk7F03E060(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music"), 0);
                m_iUnk140 = 0;
                pMusic->m_iUnk44 = 1;
            }
        } else if (m_iUnk140 == 0) {
            pMusic->m_iUnk44 = 0;
            ASoundManager::ms_pSingleton->Unk7F03E060(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music"), 1);
            m_iUnk140 = 1;
        }
    }

    switch (m_iUnk08) {
    case 2:
        ASoundManager::ms_pSingleton->Unk7F03D4A4(TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame"),
                                                  Unk7F1CCFEC(), 0.0f);
        ASoundManager::ms_pSingleton->Unk7F03D4A4(TPString8::Create(TUnk80196050::GetTPString8Pool(), "GUI"),
                                                  Unk7F1CCFEC(), 0.0f);
        ASoundManager::ms_pSingleton->Unk7F03D4A4(TPString8::Create(TUnk80196050::GetTPString8Pool(), "VO"),
                                                  Unk7F1CCFEC(), 0.0f);
        ASoundManager::ms_pSingleton->Unk7F03D4A4(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music"),
                                                  Unk7F1CCFF8(), 0.0f);
        g_oTheApp.m_pUnk68->m_pUnkC->m_oUnkC0.Unk7F2408E0(Unk7F1CCFEC());
        g_oTheApp.m_pUnk68->m_pUnkC->m_oUnkC0.Unk7F2408E8(Unk7F1CCFF8());
        if (m_iUnk144 == 1) {
            TUnk7F1CDE44 *pScreen = new TUnk7F1CDE44(m_pState);
            pScreen->SetDevice(m_pDevice);
            SwitchTo(pScreen);
            return;
        }
        if (m_iUnk144 == 0) {
            Unk7F1CD124(0);
            TUnk7F1CBA30 *pSave = new TUnk7F1CBA30(this);
            pSave->Unk29();
            TUnk7F0115C4::ms_pSingleton->Unk7F011918(pSave);
            return;
        }
        break;
    case 4:
        m_pUnk124->Unk7F214EC4(m_fUnk13C);
        m_pUnk128->Unk7F214EC4(m_fUnk138);
        Unk7F1CD060(m_iUnk148);
        Unk7F1CD0C8();
        if (m_iUnk144 == 1) {
            Unk7F1CD1EC(m_iUnk14C, 0, 1);
            Unk7F1CD3A8();
        }
        ASoundManager::ms_pSingleton->Unk7F03D4A4(TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame"),
                                                  Unk7F1CCFEC(), 0.0f);
        ASoundManager::ms_pSingleton->Unk7F03D4A4(TPString8::Create(TUnk80196050::GetTPString8Pool(), "GUI"),
                                                  Unk7F1CCFEC(), 0.0f);
        ASoundManager::ms_pSingleton->Unk7F03D4A4(TPString8::Create(TUnk80196050::GetTPString8Pool(), "VO"),
                                                  Unk7F1CCFEC(), 0.0f);
        ASoundManager::ms_pSingleton->Unk7F03D4A4(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music"),
                                                  Unk7F1CCFF8(), 0.0f);
        if (m_iUnk144 == 1) {
            TUnk7F1CDE44 *pScreen = new TUnk7F1CDE44(m_pState);
            pScreen->SetDevice(m_pDevice);
            SwitchTo(pScreen);
            return;
        }
        if (m_iUnk144 == 0) {
            m_pState->Unk7F1CAAAC();
            SwitchTo(TNULL);
            return;
        }
        break;
    case 3:
        m_pState->Unk7F1CAAAC();
        SwitchTo(TNULL);
        return;
    }

    Unk7F1CD060(m_pUnk12C->m_iValue);
    if (m_iUnk144 == 1)
        Unk7F1CD1EC(m_pUnk130->m_iValue, 0, 0);

    // Every 0.1 seconds, the volumes follow the sliders.
    if (!(m_fUnk134 >= 0.1f)) {
        m_fUnk134 += a_fDeltaTime;
    } else {
        m_fUnk134 = 0.0f;
        TFLOAT fSound = Unk7F1CCFEC();
        TFLOAT fMusic = Unk7F1CCFF8();
        if (fSound != ASoundManager::ms_pSingleton->Unk7F03D688(TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame")))
            ASoundManager::ms_pSingleton->Unk7F03D4A4(TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame"),
                                                      fSound, 0.0f);
        if (fSound != ASoundManager::ms_pSingleton->Unk7F03D688(TPString8::Create(TUnk80196050::GetTPString8Pool(), "GUI")))
            ASoundManager::ms_pSingleton->Unk7F03D4A4(TPString8::Create(TUnk80196050::GetTPString8Pool(), "GUI"),
                                                      fSound, 0.0f);
        if (fSound != ASoundManager::ms_pSingleton->Unk7F03D688(TPString8::Create(TUnk80196050::GetTPString8Pool(), "VO")))
            ASoundManager::ms_pSingleton->Unk7F03D4A4(TPString8::Create(TUnk80196050::GetTPString8Pool(), "VO"),
                                                      fSound, 0.0f);
        if (fMusic != ASoundManager::ms_pSingleton->Unk7F03D688(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music")))
            ASoundManager::ms_pSingleton->Unk7F03D4A4(TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music"),
                                                      fMusic, 0.0f);
    }
}

void TUnk7F1CBB30::Unk7F1CD004()
{
    TUnk7F213EE8 *pSelected = (TUnk7F213EE8 *)m_pMenu->m_pUnkC->m_pUnkB8;
    if (pSelected == m_pUnk124) {
        ASoundManager::ms_pSingleton->Unk7F03CCBC(7, pSelected->m_fValue, 0, 0.0f, -1, -2, -1);
    }
}

void TUnk7F1CBB30::Unk7F1CD060(TINT a_iMode)
{
    if (a_iMode == 0) {
        if (ASoundManager::ms_pSingleton->GetMusicMode() != 4)
            ASoundManager::ms_pSingleton->Unk7F03FD24(4);
    } else if (a_iMode == 1) {
        if (ASoundManager::ms_pSingleton->GetMusicMode() != 2)
            ASoundManager::ms_pSingleton->Unk7F03FD24(2);
    }
}

void TUnk7F1CBB30::Unk7F1CD0C8()
{
    TINT iMode = ASoundManager::ms_pSingleton->GetMusicMode();
    if (iMode == 4)
        m_pUnk12C->Unk7F21130C(0, 0);
    else if (iMode == 2)
        m_pUnk12C->Unk7F21130C(1, 0);
}

void TUnk7F1CBB30::Unk7F1CD124(TINT a_bShow)
{
    m_pMenu->Unk7F210220(a_bShow);
    m_pUnk124->SetFlag(1, a_bShow);
    m_pUnk128->SetFlag(1, a_bShow);
    m_pUnk12C->SetFlag(1, a_bShow);
    if (m_iUnk144 == 1)
        m_pUnk130->SetFlag(1, a_bShow);
}

void TUnk7F1CBB30::Unk7F1CD1EC(TINT a_iValue, TINT a_iUnk, TINT a_bNoTest)
{
    if (a_iValue == 0) {
        if (m_iUnk144 == 0) {
            if (((TUnk7F02FA7C::ms_pSingleton->m_iFlags & 1) == 0 || a_iUnk == 1) && a_bNoTest == 0) {
                Unk7F013228();
                TUnk7F02FA7C::ms_pSingleton->Unk7F02FCFC(1);
            }
        } else {
            Unk7F1CD294(1);
        }
    } else if (a_iValue == 1) {
        if (m_iUnk144 == 0) {
            if (TUnk7F02FA7C::ms_pSingleton->m_iFlags & 1)
                TUnk7F02FA7C::ms_pSingleton->Unk7F02FCFC(0);
        } else {
            Unk7F1CD294(0);
        }
    }
}

void TUnk7F1CBB30::Unk7F1CD294(TINT a_bOff)
{
    if (m_pDevice && TUnk801956A0::IsSingletonCreated() == TTRUE) {
        TClass *pClass = &TInputDeviceController::ms_oClass;
        if (m_pDevice->GetClass()->IsA(pClass) == TTRUE) {
            TInputDevice *pDevice = m_pDevice;
            TUnkCommand oCommand = TUnk801956A0::ms_pSingleton->Unk7F027BF4(pDevice);
            TINT iIndex = TUnk801956A0::ms_pSingleton->Unk7F027D10(oCommand);
            if (a_bOff != TUnk801956A0::ms_pSingleton->Unk7F027F20(iIndex)) {
                if (pDevice == TUnk801956A0::ms_pSingleton->Unk7F0279E0())
                    g_oTheApp.m_pUnk68->m_pUnkC->m_oUnkC0.Unk7F2408F8(a_bOff);
                TUnk801956A0::ms_pSingleton->Unk7F027F50(a_bOff, iIndex);
                TINT iController = TUnk80195D14::ms_pSingleton->Unk7F1C69C4(pDevice);
                if (iController != 5 && a_bOff == 1)
                    Unk7F0132AC(iController);
            }
        }
    }
}

void TUnk7F1CBB30::Unk7F1CD3A8()
{
    if (m_iUnk144 == 0) {
        if (TUnk7F02FA7C::ms_pSingleton->m_iFlags & 1)
            m_pUnk130->Unk7F21130C(0, 0);
        else
            m_pUnk130->Unk7F21130C(1, 0);
    } else {
        TUnk7F2ABEBCEntry *pCommand = TUnk801956A0::ms_pSingleton->Unk7F027D18(m_pDevice);
        if (pCommand) {
            if (pCommand->m_uiFlags & 1)
                m_pUnk130->Unk7F21130C(0, 0);
            else
                m_pUnk130->Unk7F21130C(1, 0);
        }
    }
}

TUnk7F1CBA30::~TUnk7F1CBA30()
{
}

// --- TUnk7F1CD46C ---

TUnk7F1CD46C::TUnk7F1CD46C(AInGameMainMenuState *a_pState, TINT a_iFlag)
    : TUnk7F1CAEC0(a_pState, 0), m_iUnk124(0), m_pUnk128(TNULL), m_fUnk12C(0.0f),
      m_iUnk130(a_iFlag)
{
    m_iUnk1B4 = 5;
    m_iUnk1B8 = 0;
    m_iUnk08 = 2;
    m_pSelf = this;
    if (TUnk80195958::IsSingletonCreated() == TTRUE)
        m_iUnk1B4 = TUnk80195958::ms_pSingleton->m_iUnk124;
}

TUnk7F1CD46C::~TUnk7F1CD46C()
{
    TUnkGUIElement *pElement = m_pUnk128;
    if (pElement) {
        pElement->RemoveFromParent();
        delete m_pUnk128;
        m_pUnk128 = TNULL;
    }
}

// Two float registers differ (f13 for the original's f12, in the two
// transform moves).
void TUnk7F1CD46C::Unk01()
{
    TUnk8019565C2C *pColours = TUnk8019565C::ms_pSingleton->m_pUnk2C;
    TINT iSound = -1;
    TUnk80195710::ms_pSingleton->Unk7F03A2AC(1.0f);

    const TWCHAR *wszName = TS16_LITERAL("\000\000");
    switch (m_iUnk1B4) {
    case 0:
        wszName = T2Locale::ms_pSingleton->GetString(0x62);
        iSound = 0x24;
        break;
    case 1:
        wszName = T2Locale::ms_pSingleton->GetString(0x63);
        iSound = 0x27;
        break;
    case 2:
        wszName = T2Locale::ms_pSingleton->GetString(0x64);
        iSound = 0x26;
        break;
    case 3:
        wszName = T2Locale::ms_pSingleton->GetString(0x65);
        iSound = 0x23;
        break;
    }
    Unk7F0124B0(m_wszUnk134, 0x40, 0x15E, PPropertyValue((TWCHAR *)wszName, 0));

    TUINT32 uiColour = UnkColour(pColours->m_afUnkCC[0], pColours->m_afUnkCC[1], pColours->m_afUnkCC[2], 1.0f);
    TUnk801956C0 *pFont = TUnk801956C0::ms_pSingleton;
    if (m_iUnk130 == 0) {
        Unk7F1CB8A8(4);
        m_pMenu->Unk7F20F5DC(T2Locale::ms_pSingleton->GetString(0x15D), TNULL, &m_pSelf, pFont, 5.0f,
                             pColours->m_fUnkB4);
        m_pMenu->Unk7F210164(0, uiColour, 1);
        m_pMenu->Unk7F20F5DC(m_wszUnk134, TNULL, &m_pSelf, pFont, pColours->m_fUnkC8, pColours->m_fUnkB4);
        m_pMenu->Unk7F210164(1, uiColour, 1);
        if (iSound != -1)
            TUnk80195710::ms_pSingleton->Unk7F03A21C(iSound, 1.0f, -1.0f);
    } else if (m_iUnk130 == 2) {
        Unk7F1CB8A8(3);
        m_pMenu->Unk7F20F5DC(T2Locale::ms_pSingleton->GetString(0x160), TNULL, &m_pSelf, pFont, -1.0f,
                             pColours->m_fUnkB8);
        m_pMenu->Unk7F210164(0, uiColour, 1);
        TUnk80195710::ms_pSingleton->Unk7F03A21C(0x25, 1.0f, -1.0f);
    } else {
        Unk7F1CB8A8(3);
        m_pMenu->Unk7F20F5DC(T2Locale::ms_pSingleton->GetString(0x15F), TNULL, &m_pSelf, pFont, -1.0f,
                             pColours->m_fUnkBC);
        m_pMenu->Unk7F210164(0, uiColour, 1);
        if (iSound != -1)
            TUnk80195710::ms_pSingleton->Unk7F03A21C(iSound, 1.0f, -1.0f);
    }

    m_pMenu->Unk7F20F5DC(T2Locale::ms_pSingleton->GetString(0x15A), (void (*)(void *))Unk7F1CDE2C, &m_pSelf,
                         TUnk801956C0::ms_pUnk801956C4, 10.0f, -1.0f)
        ->SetEnabled(TTRUE);
    m_pMenu->Unk7F20F5DC(T2Locale::ms_pSingleton->GetString(0x11F), (void (*)(void *))Unk7F1CDE1C, &m_pSelf,
                         TUnk801956C0::ms_pUnk801956C4, -1.0f, -1.0f);
    if (m_iUnk130 == 0)
        m_pMenu->Unk7F20F970(2, pColours->m_fUnkD8, 0.0f, pColours->m_fUnkB4, 50.0f);
    else if (m_iUnk130 == 2)
        m_pMenu->Unk7F20F970(1, pColours->m_fUnkD8, 0.0f, pColours->m_fUnkB8, 50.0f);
    else
        m_pMenu->Unk7F20F970(1, pColours->m_fUnkD8, 0.0f, pColours->m_fUnkBC, 50.0f);
    m_pMenu->Unk7F210220(0);
    {
        T2GUITransform &rTransform = m_pMenu->m_pUnkC->m_oTransform;
        rTransform.SetTranslation(rTransform.m_aVectors[2].x, rTransform.m_aVectors[2].y + pColours->m_fUnkA4);
    }
    m_iUnk118 = 3;

    const TWCHAR *wszText = T2Locale::ms_pSingleton->GetString(0x15B);
    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    TUnk801956C0 *pTextFont = TUnk801956C0::ms_pUnk801956CC;
    m_pUnk128 = new TUnk7F20E4B0();
    m_pUnk128->Unk7F20E544((TINT)pTextFont, wszText, pTextFont->GetWidth(wszText, 1.0f));
    m_pUnk128->Unk11(UnkColour(pColours->m_afUnk84[0], pColours->m_afUnk84[1], pColours->m_afUnk84[2], 1.0f));
    m_pUnk128->m_fUnk80 = pColours->m_fUnkAC;
    m_pUnk128->m_fUnk84 = pColours->m_fUnkB0;
    m_pUnk128->m_fUnk74 = 1.0f;
    m_pUnk128->m_iUnk98 = 1;
    m_pUnk128->m_uiFlags &= ~1;
    {
        T2GUITransform &rTransform = m_pUnk128->m_oTransform;
        rTransform.SetTranslation(rTransform.m_aVectors[2].x, rTransform.m_aVectors[2].y - pColours->m_fUnkA8);
    }
    pRoot->AddChildTail(m_pUnk128);
    Unk7F1CB594(1);
    TUnk7F1CAEC0::Unk01();
}

void TUnk7F1CD46C::Unk02()
{
}

TBOOL TUnk7F1CD46C::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (m_iUnk124 != 4 || m_fUnk12C <= 1.0f || a_iCommand == 2)
        return TTRUE;
    return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
}

void TUnk7F1CD46C::Unk08(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Unk7F20FE48(a_fDeltaTime) == 2)
        m_iUnk08 = 0;

    switch (m_iUnk08) {
    case 0:
        TUnk80195710::ms_pSingleton->Unk7F03A2AC(1.0f);
        TUnk80195D0C::ms_pSingleton->Unk7F1C551C();
        m_pState->Unk7F1CAAB8();
        SwitchTo(TNULL);
        g_oTheApp.SetUnk78(0);
        g_oTheApp.SetUnk74(0);
        break;
    case 1:
        TUnk80195710::ms_pSingleton->Unk7F03A2AC(1.0f);
        ANickToonsWorldState::ms_pSingleton->m_iUnk8C = 1;
        TUnk80195D0C::ms_pSingleton->Unk7F1C551C();
        m_pState->Unk7F1CAAAC();
        SwitchTo(TNULL);
        g_oTheApp.SetUnk78(0);
        g_oTheApp.SetUnk74(0);
        break;
    default:
        switch (m_iUnk124) {
        case 0:
            if (m_pState->m_iUnk8C == 0) {
                m_iUnk124 = 1;
                m_pUnk128->m_uiFlags |= 1;
                m_pUnk128->m_oText.SetAlpha(0.0f);
                m_pUnk128->Unk14(1, 0, 0);
                m_pUnk128->Unk7F20E14C(TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnkA0);
            }
            break;
        case 1:
            if (m_pUnk128->m_iUnk78 == 0)
                m_iUnk124 = 3;
            break;
        case 3:
            m_pMenu->Unk7F2102B8(1);
            Unk7F1CB7D0();
            {
                T2GUITransform &rTransform = m_pMenu->m_pUnk68->m_oTransform;
                rTransform.SetTranslation(rTransform.m_aVectors[2].x, rTransform.m_aVectors[2].y - TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnkA4);
            }
            m_iUnk124 = 4;
            break;
        case 4:
            m_fUnk12C += a_fDeltaTime;
            break;
        }
        break;
    }
}

TBOOL TUnk7F1CD46C::Unk12()
{
    return TFALSE;
}

void TUnk7F1CD46C::Unk09()
{
    TUnk80195958 *pObject = TUnk80195958::ms_pSingleton;
    m_iUnk1B8 = pObject->m_HUDParams.m_uiFlags;
    pObject->m_HUDParams.SetFlags(0);
    g_oTheApp.SetUnk78(1);
}

void TUnk7F1CD46C::Unk10()
{
    TUnk80195958::ms_pSingleton->m_HUDParams.SetFlags(m_iUnk1B8);
}

void TUnk7F1CD46C::Unk7F1CDE1C(TUnk7F1CBB30Entry *a_pEntry)
{
    a_pEntry->m_pScreen->m_iUnk08 = 0;
}

void TUnk7F1CD46C::Unk7F1CDE2C(TUnk7F1CBB30Entry *a_pEntry)
{
    a_pEntry->m_pScreen->m_iUnk08 = 1;
}

// --- TUnk7F1CDE44 ---

TUnk7F1CDE44::TUnk7F1CDE44(AInGameMainMenuState *a_pState)
    : TUnk7F1CAEC0(a_pState, 5), m_pUnk124(TNULL)
{
    m_iUnk08 = 3;
    m_pSelf = this;
}

TUnk7F1CDE44::~TUnk7F1CDE44()
{
    TUnkGUIElement *pElement = m_pUnk124;
    if (pElement) {
        pElement->RemoveFromParent();
        delete m_pUnk124;
        m_pUnk124 = TNULL;
    }
}

void TUnk7F1CDE44::Unk01()
{
    m_pMenu->Unk7F2102EC(T2Locale::ms_pSingleton->GetString(0x168));
    m_pMenu->Unk7F20F5DC(T2Locale::ms_pSingleton->GetString(0x169), (void (*)(void *))Unk7F1CE474, &m_pSelf, TNULL,
                         -1.0f, -1.0f);
    m_pMenu->Unk7F20F5DC(T2Locale::ms_pSingleton->GetString(0x163), (void (*)(void *))Unk7F1CE484, &m_pSelf, TNULL,
                         -1.0f, -1.0f);
    m_pMenu->Unk7F20F5DC(T2Locale::ms_pSingleton->GetString(0x16A), (void (*)(void *))Unk7F1CE494, &m_pSelf, TNULL,
                         -1.0f, -1.0f);
    m_pMenu->Unk7F20F5DC(m_wszName, TNULL, &m_pSelf, TUnk801956C0::ms_pSingleton, 0.0f, -1.0f);
    m_pMenu->Unk7F20F5DC(m_wszUnk98, TNULL, &m_pSelf, TUnk801956C0::ms_pSingleton, 0.0f, -1.0f);
    m_pMenu->Unk7F210164(3, -1, 1);
    m_pMenu->Unk7F210164(4, -1, 1);
    TUnk8019565C38 *pLayout = TUnk8019565C::ms_pSingleton->m_pUnk38;
    m_pMenu->Unk7F20F970(-1, pLayout->m_fUnk2C, pLayout->m_fUnk30, pLayout->m_fUnk34, 50.0f);

    m_pUnk124 = new TUnk7F20BF94(TUnk8019565C::ms_pSingleton->m_pUnk38->m_fSpacing);
    m_pUnk124->m_iUnk30 = m_pUnk124->m_iUnk2C = 4;
    m_pMenu->m_pUnkC->AddChildTail(m_pUnk124);
    TFLOAT fWidth, fHeight;
    m_pMenu->m_pUnkC->GetDimensions(fWidth, fHeight);
    m_pUnk124->Unk7F2AC944(0.0f, fHeight * TUnk8019565C::ms_pSingleton->m_pUnk38->m_fUnk28, 0.0f);

    Unk7F1CB490(1);
    Unk7F1CB594(1);
    TUnk80195698::ms_pSingleton->Unk7F026EB8(1, 1);
    TUnk7F1CAEC0::Unk01();
}

void TUnk7F1CDE44::Unk02()
{
    TUnk80195698::ms_pSingleton->Unk7F026EB8(0, 1);
}

TBOOL TUnk7F1CDE44::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (a_pEvent->m_pSource->IsDown(0x1000D) == TTRUE || a_pEvent->m_pSource->IsDown(0x2002D))
        return TTRUE;
    TInputDevice *pSource = a_pEvent->m_pSource;
    if (m_pDevice == pSource) {
        if (a_iCommand == 7)
            m_iUnk08 = 0;
        return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
    }
    return TFALSE;
}

void TUnk7F1CDE44::Unk08(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Unk7F20FE48(a_fDeltaTime) == 2)
        m_iUnk08 = 0;

    switch (m_iUnk08) {
    case 0:
        Unk7F1CB490(0);
        Unk7F1CB594(0);
        TUnk80195710::ms_pSingleton->Unk7F03A5C8();
        m_pState->Unk7F1CAAAC();
        SwitchTo(TNULL);
        g_oTheApp.SetUnk78(0);
        break;
    case 1: {
        TUnk7F1CBB30 *pScreen = new TUnk7F1CBB30(m_pState, 1);
        pScreen->SetDevice(m_pDevice);
        SwitchTo(pScreen);
        break;
    }
    case 2: {
        TUnk7F1C86F0 *pScreen = new TUnk7F1C86F0(m_pState);
        pScreen->SetDevice(m_pDevice);
        SwitchTo(pScreen);
        break;
    }
    }
}

void TUnk7F1CDE44::Unk05(const TInputInterface::InputEvent *a_pEvent)
{
    if (a_pEvent->m_pSource->IsDown(0x1000D) == TTRUE || a_pEvent->m_pSource->IsDown(0x2002D)) {
        if (a_pEvent->m_eEventType == 0)
            TUnk80195698::ms_pSingleton->Unk7F026F08(*a_pEvent);
    }
}

void TUnk7F1CDE44::Unk09()
{
    g_oTheApp.SetUnk78(1);
}

void TUnk7F1CDE44::Unk10()
{
}

void TUnk7F1CDE44::Unk7F1CE474(TUnk7F1CBB30Entry *a_pEntry)
{
    a_pEntry->m_pScreen->m_iUnk08 = 0;
}

void TUnk7F1CDE44::Unk7F1CE484(TUnk7F1CBB30Entry *a_pEntry)
{
    a_pEntry->m_pScreen->m_iUnk08 = 1;
}

void TUnk7F1CDE44::Unk7F1CE494(TUnk7F1CBB30Entry *a_pEntry)
{
    a_pEntry->m_pScreen->m_iUnk08 = 2;
}

// --- The start-up screens TUnk7F1CE4A4 and TUnk7F1CEA3C ---

TUnk7F1CE4A4::TUnk7F1CE4A4(AInGameMainMenuState *a_pState)
    : TUnk7F1CEA3C(a_pState)
{
    m_pUnk138 = TNULL;
    m_pUnk13C = TNULL;
    m_pUnk140 = TNULL;
    m_iUnk120 = 0;
    TUnk7F214FF0 *pBack = new TUnk7F214FF0();
    m_pUnk138 = pBack;
    pBack->m_iUnk30 = pBack->m_iUnk2C = 4;
    m_pUnk12C->AddChildTail(m_pUnk138);
    m_pUnk13C = new TUnk7F21A4EC(-1, 0xFF, 1, 0, (const TCHAR **)lbl_800A5004);
    m_pUnk13C->m_fUnkA8 = 0.1f;
    m_pUnk140 = new TUnk7F2AE5C0();
    m_pUnk140->m_uiFlags |= 1;
    m_pUnk140->m_iUnk3C = 0;
    m_pUnk140->SetAttachment(1, 7);
    m_pUnk140->AddChildTail(m_pUnk138);
    m_pUnk12C->AddChildTail(m_pUnk140);
}

TUnk7F1CE4A4::~TUnk7F1CE4A4()
{
    Unk10();
    m_pUnk138->RemoveFromParent();
    m_pUnk140->RemoveFromParent();
    m_pUnk13C->RemoveFromParent();
    delete m_pUnk138;
    m_pUnk138 = TNULL;
    delete m_pUnk140;
    m_pUnk140 = TNULL;
    delete m_pUnk13C;
    m_pUnk13C = TNULL;
}

void TUnk7F1CE4A4::Unk7F1CE6C4(const TWCHAR *a_wszText, const TWCHAR *a_wszHint)
{
    if (m_pUnk138 && m_pUnk13C && m_pUnk140 && a_wszHint) {
        TUnk801956C0 *pFont = TUnk801956C0::ms_pUnk801956CC;
        m_pUnk138->SetText(pFont, a_wszHint, pFont->GetWidth(a_wszHint, 1.0f), 0.0f, 1.0f, 1.25f);
        TFLOAT fWidth, fHeight;
        m_pUnk138->GetDimensions(fWidth, fHeight);
        m_pUnk138->AddChildTail(m_pUnk13C);
        m_pUnk138->m_iUnkCC = 1;
        m_pUnk13C->SetDimensions(fWidth * 1.25f, fHeight + fHeight);
        m_pUnk13C->GetDimensions(fWidth, fHeight);
        m_pUnk140->Unk7F2AE640(fWidth, fHeight);
    }
    Unk7F1CEDF4(a_wszText);
}

TUnk7F1CE810::TUnk7F1CE810(AInGameMainMenuState *a_pState)
    : TUnk7F1CEA3C(a_pState)
{
    m_pUnk138 = TNULL;
    m_pUnk138 = new TUnk7F2AE5C0();
    m_pUnk138->SetAttachment(0, 6);
    m_pUnk138->m_uiFlags &= ~1;
    m_pUnk12C->AddChildTail(m_pUnk138);
}

TUnk7F1CE810::~TUnk7F1CE810()
{
    Unk10();
    if (m_pUnk138) {
        m_pUnk138->RemoveFromParent();
        delete m_pUnk138;
        m_pUnk138 = TNULL;
    }
}

void TUnk7F1CE810::Unk7F1CE928(const TWCHAR *a_wszText, TINT a_iCharacter)
{
    Unk7F1CEDF4(a_wszText);
    if (a_iCharacter) {
        TUnk7F2AECAC *pSection = ASSeqState::Unk7F23E918(a_iCharacter);
        m_pUnk138->Unk7F2AE640(pSection->GetWidth(), pSection->GetHeight());
        TVector2 v0(pSection->m_fUnk1C, pSection->m_fUnk20);
        TVector2 v1(pSection->m_fUnk24, pSection->m_fUnk28);
        TVector2 v2(pSection->m_fUnk2C, pSection->m_fUnk30);
        TVector2 v3(pSection->m_fUnk34, pSection->m_fUnk38);
        m_pUnk138->Unk7F2AE684(pSection->GetMaterial(), &v0.x, &v1.x, &v2.x, &v3.x);
        m_pUnk138->m_uiFlags |= 1;
    }
}

TUnk7F1CEA3C::TUnk7F1CEA3C(AInGameMainMenuState *a_pState)
    : TUnk7F1CAEC0(a_pState, 0)
{
    m_iUnk120 = -1;
    m_fUnk130 = 0.0f;
    m_pUnk124 = TNULL;
    m_iUnk128 = 0;
    m_pUnk12C = TNULL;
    m_iUnk134 = 0;
    Unk7F1CEB78();
    Unk7F1CEC30();
}

TUnk7F1CEA3C::~TUnk7F1CEA3C()
{
    Unk10();
    m_pUnk12C->RemoveFromParent();
    m_pUnk124->RemoveFromParent();
    delete m_pUnk12C;
    m_pUnk12C = TNULL;
    delete m_pUnk124;
    m_pUnk124 = TNULL;
}

void TUnk7F1CEA3C::Unk7F1CEB78()
{
    TFLOAT fWidth, fHeight;
    lbl_80196140->m_pRootElement->GetDimensions(fWidth, fHeight);
    m_pUnk124 = new TUnk7F2AE5C0();
    m_pUnk124->Unk7F2AE640(fWidth, fHeight);
    m_pUnk124->m_iUnk30 = m_pUnk124->m_iUnk2C = 4;
    m_pUnk124->m_iUnk3C = 0x3F;
    m_pUnk124->m_uiFlags |= 1;
    TUnk801956D8::ms_pSingleton->GetRootElement()->AddChildTail(m_pUnk124);
}

void TUnk7F1CEA3C::Unk7F1CEC30()
{
    m_pUnk12C = new TUnk7F21863C();
    m_pUnk12C->m_iUnk30 = m_pUnk12C->m_iUnk2C = 4;
    m_pUnk12C->m_uiFlags |= 1;
    m_pUnk124->AddChildTail(m_pUnk12C);
}

void TUnk7F1CEA3C::Unk09()
{
    if (m_iUnk128 != 0) {
        Unk7F1CEF7C(1);
        m_pUnk124->m_uiFlags |= 1;
    }
    if (g_oTheApp.m_unk78 == 0)
        g_oTheApp.SetUnk78(1);
}

void TUnk7F1CEA3C::Unk10()
{
    Unk7F1CEF7C(0);
    g_oTheApp.SetUnk78(0);
}

TBOOL TUnk7F1CEA3C::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (a_iCommand == 1 && m_iUnk134 == 1) {
        m_iUnk128 = 0;
        m_pState->Unk7F1CAAAC();
        SwitchTo(TNULL);
    }
    return TTRUE;
}

void TUnk7F1CEA3C::Unk08(TFLOAT a_fDeltaTime)
{
    if (m_iUnk134 == 0) {
        m_fUnk130 += a_fDeltaTime;
        if (!(m_fUnk130 <= 1.0f)) {
            m_iUnk134 = 1;
            m_pUnk12C->Unk7F218BB4(1);
        }
    }
}

void TUnk7F1CEA3C::Unk7F1CEDF4(const TWCHAR *a_wszText)
{
    AInputMap *pMap = AInputMapManager::ms_pSingleton->FindMap(
        TPString8::Create(TUnk80196050::GetTPString8Pool(), "FrontEndInputMap"));
    AInputMapManager::ms_pSingleton->PushInputMap(pMap);
    if (m_pUnk12C) {
        m_fUnk130 = 0.0f;
        m_iUnk134 = 0;
        m_pUnk12C->Unk7F218894(a_wszText, TTRUE);
        m_pUnk12C->SetFlag(1, TTRUE);
        m_pUnk12C->Unk7F218BB4(0);
        m_iUnk128 = TTRUE;
        TUnk8019565C30 *pColours = TUnk8019565C::ms_pSingleton->m_pUnk30;
        TUINT32 uiColour;
        if (m_iUnk120 == 0)
            uiColour = (TINT)(pColours->m_fUnk48 * 255.0f) << 24 | (TINT)(pColours->m_fUnk4C * 255.0f) << 16 |
                       (TINT)(pColours->m_fUnk50 * 255.0f) << 8 | 0xFF;
        else
            uiColour = (TINT)(pColours->m_fUnk3C * 255.0f) << 24 | (TINT)(pColours->m_fUnk40 * 255.0f) << 16 |
                       (TINT)(pColours->m_fUnk44 * 255.0f) << 8 | 0xFF;
        m_pUnk12C->SetColourB(uiColour);
    }
    AInputMapManager::ms_pSingleton->PopInputMap();
}

void TUnk7F1CEA3C::Unk7F1CEF7C(TINT a_bShow)
{
    if (m_pUnk12C)
        m_pUnk12C->SetFlag(1, a_bShow == 1);
    if (m_pUnk124)
        m_pUnk124->SetFlag(1, a_bShow == 1);
}

void TUnk7F1CEA3C::Unk01()
{
}

void TUnk7F1CEA3C::Unk02()
{
}

// --- TUnk7F1CEFE4 and TUnk7F1CF054, the upgrade screen's info element ---

TUnk7F1CEFE4::TUnk7F1CEFE4(void *a_pUnk)
{
    m_pUnk4C = (AWeaponUpgradeState *)a_pUnk;
    m_uiUnk44 = 2;
}

TUnk7F1CF054::TUnk7F1CF054(AWeaponUpgradeState *a_pState)
    : TUnk7F1CEFE4(a_pState), m_iUnk64(13), m_pUnk8C(TNULL), m_fUnkE8(0.0f), m_pUnk50(TNULL),
      m_ppUnk54(TNULL), m_iUnk5C(0), m_iUnk60(0), m_pUnk68(TNULL), m_pUnk6C(TNULL), m_pUnk70(TNULL),
      m_iUnk88(0), m_fUnkE4(0.0f)
{
    Unk7F1CF844();
    Unk7F1CFB28();
}

TUnk7F1CF054::~TUnk7F1CF054()
{
    m_pUnk8C->RemoveFromParent();
    delete m_pUnk8C;
    m_pUnk6C->RemoveFromParent();
    delete m_pUnk6C;
    m_pUnk70->RemoveFromParent();
    delete m_pUnk70;
    m_pUnk68->RemoveFromParent();
    delete m_pUnk68;
    m_pUnk74->RemoveFromParent();
    delete m_pUnk74;
    for (TINT i = 0; i < m_iUnk5C; i++) {
        m_ppUnk58[i]->RemoveFromParent();
        m_ppUnk54[i]->RemoveFromParent();
        delete m_ppUnk54[i];
        delete m_ppUnk58[i];
    }
    delete[] m_ppUnk54;
    delete[] m_ppUnk58;
    m_pUnk50->RemoveFromParent();
    delete m_pUnk50;
}

void TUnk7F1D0668::Push(TUnkGUIElement *const *a_ppElement)
{
    TINT iIndex = ++m_iLast;
    if (iIndex > 19)
        return;
    m_apElements[iIndex] = *a_ppElement;
}

TINT TUnk7F1D0668::GetCount()
{
    return m_iLast + 1;
}

TUnkGUIElement **TUnk7F1D0668::At(TINT a_iIndex)
{
    return &m_apElements[a_iIndex];
}

// 6 instructions differ: the original sets up the update's constant before
// the loop counter in each case (lis, then li).
TBOOL TUnk7F1CF054::Unk11(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    const TFLOAT fDt = 0.01f;
    if (a_pEvent->m_eEventType == 0 && m_iUnk88 == 2) {
        switch (a_iCommand) {
        case 0x10:
        case 0x22: {
            ASoundManager::ms_pSingleton->Unk7F03CBE8(7);
            TINT iCount = 1;
            do {
                ASoundManager::ms_pSingleton->Update(fDt);
            } while (--iCount);
            m_iUnk60--;
            if (m_iUnk60 < 0)
                m_iUnk60 = m_iUnk5C - 1;
            return TTRUE;
        }
        case 0x11:
        case 0x23: {
            ASoundManager::ms_pSingleton->Unk7F03CBE8(7);
            TINT iCount = 1;
            do {
                ASoundManager::ms_pSingleton->Update(fDt);
            } while (--iCount);
            m_iUnk60++;
            if (m_iUnk60 >= m_iUnk5C)
                m_iUnk60 = 0;
            return TTRUE;
        }
        case 0xA: {
            ASoundManager::ms_pSingleton->Unk7F03CBE8(5);
            TINT iCount = 1;
            m_iUnk64 = Unk14(m_iUnk60);
            do {
                ASoundManager::ms_pSingleton->Update(fDt);
            } while (--iCount);
            return TTRUE;
        }
        }
    }
    return TFALSE;
}

// The angle where the element is fully open (pi - 0.9, set up when the game
// starts; defined at the end of the unit).
extern TFLOAT g_fUnk80197494 __asm__("lbl_80197494");
// The sine (main.dol's maths library).
TFLOAT Unk7F312518(TFLOAT a_fValue) __asm__("fn_7F312518");

// The element's size while it opens or closes: grows with the sine of the
// angle at 0xE4.

inline void TUnk7F1CF054::Unk7F1CF350Resize()
{
    TFLOAT fGrowX = (Unk7F312518(m_fUnkE4) - 0.9f) * m_fUnk80 * 0.9f;
    TFLOAT fGrowY = (Unk7F312518(m_fUnkE4) - 0.9f) * m_fUnk84 * 0.9f;
    m_pUnk68->SetDimensions(m_fUnk80 + fGrowX, m_fUnk84 + fGrowY);
    fGrowX = (Unk7F312518(m_fUnkE4) - 0.9f) * m_fUnk78 * 0.9f;
    fGrowY = (Unk7F312518(m_fUnkE4) - 0.9f) * m_fUnk7C * 0.9f;
    m_pUnk50->SetDimensions(m_fUnk78 + fGrowX, m_fUnk7C + fGrowY);
}

void TUnk7F1CF054::Tick(TFLOAT a_fDeltaTime)
{
    Unk7F1CFEBC();
    switch (m_iUnk88) {
    case 0:
        m_fUnkE4 += a_fDeltaTime * 8.0f;
        if (!(m_fUnkE4 <= g_fUnk80197494)) {
            m_fUnkE4 = g_fUnk80197494;
            m_iUnk88 = 1;
            m_fUnkE8 = 0.0f;
            m_pUnk68->SetDimensions(m_fUnk80, m_fUnk84);
            m_pUnk50->SetDimensions(m_fUnk78, m_fUnk7C);
        } else {
            Unk7F1CF350Resize();
            m_pUnk68->m_uiFlags |= 1;
            m_pUnk50->m_uiFlags |= 1;
        }
        break;
    case 1:
        m_fUnkE8 += a_fDeltaTime * 4.0f;
        if (!(m_fUnkE8 <= 1.0f)) {
            m_fUnkE8 = 1.0f;
            m_iUnk88 = 2;
            m_fUnkE4 = 0.0f;
        }
        Unk7F1CFF98(m_fUnkE8);
        break;
    case 2:
        break;
    case 3:
        m_fUnkE8 -= a_fDeltaTime * 4.0f;
        if (!(m_fUnkE8 >= 0.0f)) {
            m_fUnkE8 = 0.0f;
            m_iUnk88 = 4;
            m_fUnkE4 = g_fUnk80197494;
        }
        Unk7F1CFF98(m_fUnkE8);
        break;
    case 4:
        m_fUnkE4 -= a_fDeltaTime * 8.0f;
        if (!(m_fUnkE4 >= 0.0f)) {
            m_fUnkE4 = 0.0f;
            m_iUnk88 = 5;
            m_fUnkE8 = 1.0f;
        }
        Unk7F1CF350Resize();
        break;
    case 5:
        break;
    }
    TUnkGUIElement::Tick(a_fDeltaTime);
}

void TUnk7F1CF054::Unk7F1CF844()
{
    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    m_pUnk68 = new TUnk7F21A4EC(0x646464FF, 0x053C41FF, 1, 0, (const TCHAR **)lbl_800A5004);
    pRoot->AddChildTail(m_pUnk68);
    m_pUnk68->m_iUnk30 = m_pUnk68->m_iUnk2C = 4;

    TFLOAT fMaxWidth = 0.0f;
    const TWCHAR *wszText = T2Locale::ms_pSingleton->GetString(0x14B);
    TFLOAT fWidth = TUnk801956C0::ms_pUnk801956CC->GetWidth(wszText, 1.3f);
    fMaxWidth = TMath::Max(fMaxWidth, fWidth);
    m_pUnk6C = new TUnk7F2AE940();
    m_pUnk6C->SetFont(TUnk801956C0::ms_pUnk801956CC, fWidth);
    m_pUnk6C->SetText(wszText);
    m_pUnk6C->SetScale(1.3f);
    TFLOAT fTextWidth, fTextHeight;
    m_pUnk6C->GetDimensions(fTextWidth, fTextHeight);
    m_pUnk6C->SetColour(0x0BD87BFF);
    m_pUnk6C->m_iUnk30 = m_pUnk6C->m_iUnk2C = 1;
    m_pUnk68->m_pUnk9C->AddChildTail(m_pUnk6C);
    TFLOAT fHeight = TUnk801956C0::ms_pUnk801956CC->GetLineHeight() * 1.3f;
    m_oStack.Push((TUnkGUIElement *const *)&m_pUnk6C);

    wszText = T2Locale::ms_pSingleton->GetString(0x14C);
    fWidth = TUnk801956C0::ms_pUnk801956C4->GetWidth(wszText, 0.75f);
    fMaxWidth = TMath::Max(fMaxWidth, fWidth);
    m_pUnk70 = new TUnk7F2AE940();
    m_pUnk70->SetFont(TUnk801956C0::ms_pUnk801956C4, fWidth);
    m_pUnk70->SetText(wszText);
    m_pUnk70->SetScale(0.75f);
    m_pUnk70->GetDimensions(fTextWidth, fTextHeight);
    m_pUnk70->SetColour(0x0BD87BFF);
    m_pUnk70->m_iUnk30 = m_pUnk70->m_iUnk2C = 7;
    m_pUnk68->m_pUnk9C->AddChildTail(m_pUnk70);
    fHeight += TUnk801956C0::ms_pUnk801956C4->GetLineHeight() * 0.75f;
    m_oStack.Push((TUnkGUIElement *const *)&m_pUnk70);

    m_pUnk68->SetDimensions(fMaxWidth * 1.25f, fHeight * 2.3f);
}

void TUnk7F1CF054::Unk7F1CFB28()
{
    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    TFLOAT fX = 0.0f;
    m_pUnk50 = new TUnk7F21A4EC(0x646464FF, 0xFF, 1, 0, (const TCHAR **)lbl_800A5004);
    pRoot->AddChildTail(m_pUnk50);
    m_pUnk50->m_iUnk30 = m_pUnk50->m_iUnk2C = 4;
    TFLOAT fWidth, fHeight;
    m_pUnk68->GetDimensions(fWidth, fHeight);
    m_pUnk50->Unk7F2AC944(fX, fHeight + 25.0f, fX);
    pRoot->GetDimensions(fWidth, fHeight);
    m_pUnk50->SetDimensions(fWidth * 0.75f, 300.0f);

    TUnk7F2AECAC *pSection = T2GUITextureSectionManager::GetTextureSection("HighlightBar");
    m_pUnk74 = new TUnk7F2AE5C0();
    m_pUnk74->Unk7F2AE640(pSection->GetWidth(), pSection->GetHeight());
    m_pUnk74->Unk7F2AE710(pSection);
    m_pUnk74->m_iUnk30 = m_pUnk74->m_iUnk2C = 4;
    m_pUnk74->SetColour(0x1950557F);
}

void TUnk7F1CF054::Unk12()
{
    Unk7F1CFEBC();
    m_pUnk50->GetDimensions(m_fUnk78, m_fUnk7C);
    m_pUnk68->GetDimensions(m_fUnk80, m_fUnk84);
    TFLOAT fTotal = m_fUnk84 + m_fUnk7C;
    TFLOAT fBottom = 1.0f - m_fUnk84 / fTotal;
    TFLOAT fTop = 1.0f - m_fUnk7C / fTotal;
    TFLOAT fHalf = fTotal * 0.5f;
    m_pUnk68->Unk7F2AC944(0.0f, -fHalf * fBottom - 15.0f, 0.0f);
    m_pUnk50->Unk7F2AC944(0.0f, fHalf * fTop + 15.0f, 0.0f);
    m_pUnk68->m_uiFlags &= ~1;
    m_pUnk50->m_uiFlags &= ~1;
    TUnk7F203B2C *pPrompt = new TUnk7F203B2C(10, T2Locale::ms_pSingleton->GetString(0x60), 1.0f);
    m_pUnk8C = pPrompt;
    pPrompt->Unk7F203D2C();
    m_pUnk8C->m_iUnk30 = m_pUnk8C->m_iUnk2C = 7;
    m_pUnk8C->Unk7F2AC944(0.0f, 25.0f, 0.0f);
    m_pUnk50->AddChildTail(m_pUnk8C);
    m_oStack.Push(&m_pUnk8C);
    Unk7F1CFF98(0.0f);
}

void TUnk7F1CF054::Unk7F1CFEBC()
{
    if (m_iUnk88 == 2) {
        m_pUnk74->m_uiFlags |= 1;
        TFLOAT fWidth, fHeight;
        m_pUnk50->GetDimensions(fWidth, fHeight);
        m_pUnk74->RemoveFromParent();
        m_pUnk74->SetDimensions(fWidth * 0.8f, 40.0f);
        m_ppUnk58[m_iUnk60]->AddChildHead(m_pUnk74);
    } else {
        m_pUnk74->m_uiFlags &= ~1;
    }
}

void TUnk7F1CF054::Unk7F1CFF98(TFLOAT a_fAlpha)
{
    for (TINT i = 0; i < m_oStack.GetCount(); i++) {
        TUINT32 uiColour = (*m_oStack.At(i))->m_iUnk3C;
        TUINT32 uiR = uiColour >> 24;
        TUINT32 uiG = (uiColour >> 16) & 0xFF;
        TUINT32 uiB = (uiColour >> 8) & 0xFF;
        TINT iAlpha = TMath::Round(a_fAlpha * 255.0f);
        (*m_oStack.At(i))->m_iUnk3C = (uiR << 24) | (uiG << 16) | (uiB << 8) | iAlpha;
    }
}

// The rows of upgrade texts in the frame (the two variants have the same
// code, each with its own table). fWidth's dead 0.0f start value puts 0.0f
// first in the constants and keeps its address in r16 for the loop's
// 0.0f. 5 instructions differ: two li's swap and one add's operands.
void TUnk7F1D06E4::Unk12()
{
    static const TINT s_aiTexts[4] = { 0x14D, 0x150, 0x14E, 0x14F };

    m_iUnk5C = 4;
    m_ppUnk54 = new TUnk7F2AE940 *[4];
    m_ppUnk58 = new TUnkGUIElement *[4];
    TUnk801956C0 *pFont = TUnk801956C0::ms_pUnk801956C8;
    TFLOAT fWidth = 0.0f;
    TFLOAT fY = 2.0f;
    TFLOAT fHeight = 4.0f;
    TFLOAT fStep = 44.0f;
    for (TINT i = 0; i < m_iUnk5C; i++) {
        const TWCHAR *wszText = T2Locale::ms_pSingleton->GetString(s_aiTexts[i]);
        fWidth = pFont->GetWidth(wszText, 0.7f);
        m_ppUnk58[i] = new TUnkGUIElement();
        m_ppUnk58[i]->m_iUnk30 = m_ppUnk58[i]->m_iUnk2C = 1;
        m_ppUnk58[i]->Unk7F2AC944(0.0f, fY, 0.0f);
        m_ppUnk58[i]->SetDimensions(fWidth, fStep);
        m_pUnk50->m_pUnk9C->AddChildTail(m_ppUnk58[i]);
        m_ppUnk54[i] = new TUnk7F2AE940();
        m_ppUnk54[i]->SetFont(pFont, fWidth);
        m_ppUnk54[i]->SetText(wszText);
        m_ppUnk54[i]->SetScale(0.7f);
        m_ppUnk54[i]->SetColour(0x15E28FFF);
        m_ppUnk54[i]->m_iUnk30 = m_ppUnk54[i]->m_iUnk2C = 4;
        m_ppUnk58[i]->AddChildTail(m_ppUnk54[i]);
        m_oStack.Push((TUnkGUIElement *const *)&m_ppUnk54[i]);
        fY += fStep;
        fHeight += fStep;
    }
    TFLOAT fFrameWidth, fFrameHeight;
    m_pUnk50->Unk7F21AF44(fFrameWidth, fFrameHeight);
    TFLOAT fMenuWidth, fOldHeight;
    m_pUnk50->GetDimensions(fMenuWidth, fOldHeight);
    m_pUnk50->SetDimensions(fMenuWidth, fHeight + 2.0f + (fFrameHeight + fFrameHeight));
    TUnk7F1CF054::Unk12();
}

TINT TUnk7F1D06E4::Unk14(TINT a_iIndex)
{
    switch (a_iIndex) {
    case 0:
        return 2;
    case 1:
        return 5;
    case 2:
        return 3;
    case 3:
        return 4;
    default:
        return 13;
    }
}

void TUnk7F1D0704::Unk12()
{
    static const TINT s_aiTexts[4] = { 0x14D, 0x150, 0x14E, 0x14F };

    m_iUnk5C = 4;
    m_ppUnk54 = new TUnk7F2AE940 *[4];
    m_ppUnk58 = new TUnkGUIElement *[4];
    TUnk801956C0 *pFont = TUnk801956C0::ms_pUnk801956C8;
    TFLOAT fWidth = 0.0f;
    TFLOAT fY = 2.0f;
    TFLOAT fHeight = 4.0f;
    TFLOAT fStep = 44.0f;
    for (TINT i = 0; i < m_iUnk5C; i++) {
        const TWCHAR *wszText = T2Locale::ms_pSingleton->GetString(s_aiTexts[i]);
        fWidth = pFont->GetWidth(wszText, 0.7f);
        m_ppUnk58[i] = new TUnkGUIElement();
        m_ppUnk58[i]->m_iUnk30 = m_ppUnk58[i]->m_iUnk2C = 1;
        m_ppUnk58[i]->Unk7F2AC944(0.0f, fY, 0.0f);
        m_ppUnk58[i]->SetDimensions(fWidth, fStep);
        m_pUnk50->m_pUnk9C->AddChildTail(m_ppUnk58[i]);
        m_ppUnk54[i] = new TUnk7F2AE940();
        m_ppUnk54[i]->SetFont(pFont, fWidth);
        m_ppUnk54[i]->SetText(wszText);
        m_ppUnk54[i]->SetScale(0.7f);
        m_ppUnk54[i]->SetColour(0x15E28FFF);
        m_ppUnk54[i]->m_iUnk30 = m_ppUnk54[i]->m_iUnk2C = 4;
        m_ppUnk58[i]->AddChildTail(m_ppUnk54[i]);
        m_oStack.Push((TUnkGUIElement *const *)&m_ppUnk54[i]);
        fY += fStep;
        fHeight += fStep;
    }
    TFLOAT fFrameWidth, fFrameHeight;
    m_pUnk50->Unk7F21AF44(fFrameWidth, fFrameHeight);
    TFLOAT fMenuWidth, fOldHeight;
    m_pUnk50->GetDimensions(fMenuWidth, fOldHeight);
    m_pUnk50->SetDimensions(fMenuWidth, fHeight + 2.0f + (fFrameHeight + fFrameHeight));
    TUnk7F1CF054::Unk12();
}

TINT TUnk7F1D0704::Unk14(TINT a_iIndex)
{
    switch (a_iIndex) {
    case 0:
        return 2;
    case 1:
        return 5;
    case 2:
        return 3;
    case 3:
        return 4;
    default:
        return 13;
    }
}

TINT TUnk7F1CF054::Unk13()
{
    return m_iUnk64;
}

// Built when the game starts (fn_7F1D06AC).
TFLOAT g_fUnk80197494 __asm__("lbl_80197494") = lbl_801984C8 - 0.9f;
