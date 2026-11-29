// Unit 0x7F0091A0-0x7F009F24 (was game/Unk7F0091A0.cpp): ALoadingScreenState
// (include/game/ALoadingScreenState.h).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AApplication.h"
#include "game/ALoadingScreenState.h"

TDEFINE_CLASS(ALoadingScreenState, ANTGameState, 0x10000, 4);

// The four loading screens' element names and material library, one row
// per character group.
const TCHAR *const s_apszLoadingScreens[] = {
    "GaryLoading", "GaryTrailLoading", "GaryFoodLoading", "data/matlibs/gui_GaryLoading.ttl",
    "LoadIconDP", "LoadTrailDP", "LoadGoalDP", "data/matlibs/gui_LoadDP.ttl",
    "LoadIconTT", "LoadTrailTT", "LoadGoalTT", "data/matlibs/gui_LoadTT.ttl",
    "LoadIconJN", "LoadTrailJN", "LoadGoalJN", "data/matlibs/gui_LoadJN.ttl",
};



ALoadingScreenState::~ALoadingScreenState()
{
}

ALoadingScreenState::ALoadingScreenState(void *a_pUnk, TINT a_iUnkAC, TClass *a_pClass)
{
    m_pUnk58 = TNULL;
    m_oUnk5C = *(TUnk5C *)a_pUnk;
    m_iUnkAC = a_iUnkAC;
    m_pClassB0 = a_pClass;
    m_pPictureB4 = TNULL;
    m_pIconB8 = TNULL;
    m_pIconBC = TNULL;
    m_pIconC0 = TNULL;
    m_iUnkC4 = 0;
    m_pEntryC8 = TNULL;
    m_pParentCC = TNULL;
    m_pTextD0 = TNULL;
    m_pTextD4 = TNULL;
    m_iUnkD8 = 0;
    m_iUnkDC = 2;
}

TBOOL ALoadingScreenState::Unk5(const TInputInterface::InputEvent *a_pEvent)
{
    return AGameState::Unk5(a_pEvent);
}

void ALoadingScreenState::OnInsertion()
{
    AGameState::OnInsertion();

    TINT iZero = 0;
    TUnkGUIElement *pRoot;
    TFLOAT fHeight, fWidth;
    TINT iGroup;
    TINT iSeven, iOne;
    TINT iColour;
    m_iUnkD8 = g_oTheApp.GetUnkD0Flag();
    g_oTheApp.SetUnkD0Flag(iZero);

    m_pUnk58 = (TUnk7F06A114 *)Unk7F06A114(TMalloc(0x568), &m_oUnk5C, m_iUnkAC);
    TUnk80195F10::ms_pSingleton->m_iUnk414 = iZero;

    pRoot = lbl_80196140->m_pRootElement;

    if (m_pPictureB4) {
        m_pPictureB4->Unk7F2AC218();
        m_pPictureB4->m_pParent = (TUnkGUIElement *)iZero;
        delete m_pPictureB4;
    }

    m_pPictureB4 = new TUnk7F03800C();
    pRoot->AddChildHead(m_pPictureB4);

    TString8 oString((T2Allocator *)TNULL);
    const TCHAR *szName;
    iColour = 0;

    switch (*((TINT *)&m_oUnk5C)) {
    case 0:
    case 1:
    case 2:
    case 3:
        szName = "bkg_Load_DP_";
        iColour = 0xFC7D7FFF;
        iGroup = 1;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        szName = "bkg_Load_SB_";
        iColour = 0x8A80C5FF;
        break;
    case 8:
    case 9:
    case 10:
        szName = "bkg_Load_TT_";
        iColour = 0xFCBB7DFF;
        iGroup = 2;
        break;
    default:
        szName = "bkg_Load_JN_";
        iColour = 0x6FCB74FF;
        iGroup = 3;
        break;
    }

    oString = szName;
    oString += "NTSC";
    iGroup <<= 4;
    m_pPictureB4->SetTexture(oString.m_pBuffer);

    pRoot->GetDimensions(fWidth, fHeight);
    m_pPictureB4->SetDimensions(fWidth, fHeight);

    const TCHAR *const *pGroup = (const TCHAR *const *)(s_apszLoadingScreens + iGroup);
    m_iUnkC4 = TUnk7F05A498::ms_pSingleton->Unk7F05A5E4(pGroup[3]);
    Unk7F2AEFB4();

    m_pParentCC = (TUnkGUIElement *)Unk7F2AECAC(pGroup[0]);
    m_pEntryC8 = Unk7F2AECAC(pGroup[0]);
    m_pIconB8 = new TUnk7F2AE5C0();
    Unk7F2AE640(m_pIconB8, (TFLOAT)(TINT)(m_pEntryC8->m_iUnk10 - m_pEntryC8->m_iUnk08),
                 (TFLOAT)(TINT)(m_pEntryC8->m_iUnk14 - m_pEntryC8->m_iUnk0C));
    Unk7F2AE710(m_pIconB8, m_pEntryC8);
    m_pIconB8->m_iUnk30 = m_pIconB8->m_iUnk2C = (iSeven = 7);

    m_pEntryC8 = Unk7F2AECAC(pGroup[1]);
    m_pIconBC = new TUnk7F2AE5C0();
    Unk7F2AE640(m_pIconBC, (TFLOAT)(TINT)(m_pEntryC8->m_iUnk10 - m_pEntryC8->m_iUnk08),
                 (TFLOAT)(TINT)(m_pEntryC8->m_iUnk14 - m_pEntryC8->m_iUnk0C));
    Unk7F2AE710(m_pIconBC, m_pEntryC8);
    m_pIconBC->m_iUnk30 = m_pIconBC->m_iUnk2C = iSeven;

    m_pEntryC8 = Unk7F2AECAC(pGroup[2]);
    m_pIconC0 = new TUnk7F2AE5C0();
    Unk7F2AE640(m_pIconC0, (TFLOAT)(TINT)(m_pEntryC8->m_iUnk10 - m_pEntryC8->m_iUnk08),
                 (TFLOAT)(TINT)(m_pEntryC8->m_iUnk14 - m_pEntryC8->m_iUnk0C));
    Unk7F2AE710(m_pIconC0, m_pEntryC8);
    m_pIconC0->m_iUnk30 = m_pIconC0->m_iUnk2C = iSeven;

    m_pParentCC->AddChildTail(m_pIconBC);
    m_pParentCC->AddChildTail(m_pIconC0);
    m_pParentCC->AddChildTail(m_pIconB8);

    TUnk801956CC *pFontCC = TUnk801956CC::ms_pSingleton;
    void *pName = Unk7F06D544(*((TINT *)&m_oUnk5C));
    m_pTextD0 = new TUnk7F2AE940();
    Unk7F2AD250(pFontCC, pName, 1.0f);
    Unk7F2AE9D0(m_pTextD0, pFontCC, 1.0f);
    m_pTextD0->m_pUnk4C = pName;
    m_pTextD0->m_iUnk5C = (iOne = 1);
    m_pTextD0->m_iUnk58 = iOne;
    m_pParentCC->AddChildTail(m_pTextD0);
    pRoot->GetDimensions(fWidth, fHeight);
    m_pTextD0->m_iUnk3C = iColour;

    TFLOAT fScale = Unk7F2AD1B8(pFontCC);
    void *pString = TUnk80196100::ms_pSingleton->GetString(0xF2);
    TUnk801956CC *pFontC0 = TUnk801956CC::ms_pSingleton;
    m_pTextD4 = new TUnk7F2AE940();
    Unk7F2AD250(pFontC0, pString, 1.0f);
    Unk7F2AE9D0(m_pTextD4, pFontC0, 1.0f);
    m_pTextD4->m_pUnk4C = pString;
    m_pTextD4->m_iUnk5C = iOne;
    Unk7F2AC944(m_pTextD4, 0.0f, fScale * 0.75f, 0.0f, 0.0f);
    m_pTextD4->m_iUnk58 = 1;
    m_pParentCC->AddChildTail(m_pTextD4);
    m_pTextD4->m_iUnk3C = iColour;

    m_iUnkDC = TUnk801956B4::ms_pSingleton->m_iUnkEC;
    TUnk801956B4::ms_pSingleton->m_iUnkEC = 1;
    oString.Reset();
}

void ALoadingScreenState::OnRemoval()
{
    g_oTheApp.SetUnkD0Flag(m_iUnkD8);
    AGameState::OnRemoval();

    if (m_pTextD0) {
        m_pTextD0->RemoveFromParent();
        delete m_pTextD0;
        m_pTextD0 = TNULL;
    }
    if (m_pTextD4) {
        m_pTextD4->RemoveFromParent();
        delete m_pTextD4;
        m_pTextD4 = TNULL;
    }
    if (m_pPictureB4) {
        m_pPictureB4->RemoveFromParent();
        delete m_pPictureB4;
        m_pPictureB4 = TNULL;
    }
    if (m_pIconB8) {
        m_pIconB8->RemoveFromParent();
        delete m_pIconB8;
        m_pIconB8 = TNULL;
    }
    if (m_pIconC0) {
        m_pIconC0->RemoveFromParent();
        delete m_pIconC0;
        m_pIconC0 = TNULL;
    }
    if (m_pIconBC) {
        m_pIconBC->RemoveFromParent();
        delete m_pIconBC;
        m_pIconBC = TNULL;
    }

    TUnk7F05A498::ms_pSingleton->Unk7F05A778(m_iUnkC4);
    m_iUnkC4 = 0;
    Unk7F2AEFB4();
    TUnk801956B4::ms_pSingleton->m_iUnkEC = m_iUnkDC;
}

void ALoadingScreenState::Unk7F009B24(TFLOAT a_fDeltaTime)
{
    TFLOAT fVar = a_fDeltaTime;
    Unk7F28FC74(fVar, 1.0f, 1.0f);
    fVar *= 0.9f;

    TUnk7F2AECAC *pEntry = m_pEntryC8;
    TFLOAT fWidth = (TFLOAT)(TINT)(pEntry->m_iUnk10 - pEntry->m_iUnk08);
    TFLOAT fHeight = (TFLOAT)(TINT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C);
    TFLOAT fNegWidth = -fWidth * 0.5f;

    Unk7F2AC944(m_pIconB8, 0.5f, fWidth * fVar + fNegWidth,
                1.0f, 1.0f);
    Unk7F2AC944(m_pIconC0, fWidth * 0.5f, 1.0f, 1.0f, 1.0f);

    TFLOAT fHeightScaled = fWidth * fVar;
    m_pIconBC->SetDimensions(fHeightScaled, fHeight);
    Unk7F2AC944(m_pIconBC, fHeightScaled * 0.5f + fNegWidth,
                1.0f, 1.0f, 1.0f);

    TFLOAT f0 = (TFLOAT)pEntry->m_iUnk0C;
    TFLOAT f1 = (TFLOAT)pEntry->m_iUnk10;
    TFLOAT f4 = pEntry->m_fUnk20;
    TFLOAT f10 = pEntry->m_fUnk34;
    TFLOAT fCorrection = (f1 - f0) * (1.0f - fVar);
    f1 -= fCorrection;
    f4 -= fCorrection;
    Unk7F2AE6CC(m_pIconBC, &f0, &f1, &f4, &f10);
}

TBOOL ALoadingScreenState::OnUpdate(TFLOAT a_fDeltaTime)
{
    TFLOAT fScale = 0.0f;
    TINT iDivisor = 0x21;
    if (m_pUnk58->m_iUnkD4)
        fScale = (TFLOAT)m_pUnk58->m_iUnkD4 / (TFLOAT)iDivisor;

    Unk7F009B24(fScale);

    if (Unk7F06BFA4(m_pUnk58, a_fDeltaTime)) {
        Unk7F06C644(m_pUnk58);
        TUnk7F009CF8 *pNew = (TUnk7F009CF8 *)m_pClassB0->CreateObject();
        pNew->m_pUnk58 = m_pUnk58;
        m_pUnk58 = TNULL;
        TUnk7F0115C4::ms_pSingleton->Shutdown();
        TUnk7F0115C4::ms_pSingleton->Unk7F011918(pNew);
        return TFALSE;
    }

    return AGameState::OnUpdate(a_fDeltaTime);
}

void ALoadingScreenState::OnActivate()
{
    AGameState::OnActivate();
}

void ALoadingScreenState::OnDeactivate()
{
    AGameState::OnDeactivate();
}


