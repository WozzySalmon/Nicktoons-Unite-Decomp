// Unit 0x7F0091A0-0x7F009F24 (was game/Unk7F0091A0.cpp): ALoadingScreenState
// (include/game/ALoadingScreenState.h).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AApplication.h"
#include "game/ALoadingScreenState.h"
#include "game/TUnk7F06A114.h"

TDEFINE_CLASS(ALoadingScreenState, ANTGameState, 0x10000, 4);

// The four loading screens' element names and material library, one row
// per character group.
const TCHAR *const s_apszLoadingScreens[] = {
    "GaryLoading", "GaryTrailLoading", "GaryFoodLoading", "data/matlibs/gui_GaryLoading.ttl",
    "LoadIconDP", "LoadTrailDP", "LoadGoalDP", "data/matlibs/gui_LoadDP.ttl",
    "LoadIconTT", "LoadTrailTT", "LoadGoalTT", "data/matlibs/gui_LoadTT.ttl",
    "LoadIconJN", "LoadTrailJN", "LoadGoalJN", "data/matlibs/gui_LoadJN.ttl",
};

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

ALoadingScreenState::~ALoadingScreenState()
{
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

    m_pUnk58 = new TUnk7F06A114((const TUnk7F06A114Params *)&m_oUnk5C, m_iUnkAC);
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
    const TFLOAT fOne = 1.0f;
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
    Unk7F2AD250(pFontCC, pName, fOne);
    Unk7F2AE9D0(m_pTextD0, pFontCC, fOne);
    m_pTextD0->m_pUnk4C = pName;
    m_pTextD0->m_iUnk5C = (iOne = 1);
    m_pTextD0->m_iUnk58 = iOne;
    m_pParentCC->AddChildTail(m_pTextD0);
    pRoot->GetDimensions(fWidth, fHeight);
    m_pTextD0->m_iUnk3C = iColour;

    TFLOAT fScale = Unk7F2AD1B8(pFontCC);
    void *pString = T2Locale::ms_pSingleton->GetString(0xF2);
    TUnk801956CC *pFontC0 = TUnk801956CC::ms_pSingleton;
    m_pTextD4 = new TUnk7F2AE940();
    Unk7F2AD250(pFontC0, pString, fOne);
    Unk7F2AE9D0(m_pTextD4, pFontC0, fOne);
    m_pTextD4->m_pUnk4C = pString;
    m_pTextD4->m_iUnk5C = iOne;
    m_pTextD4->Unk7F2AC944(0.0f, fScale * 0.75f, 0.0f);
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
    Unk7F28FC74(fVar, 0.0f, 1.0f);
    fVar *= 0.9f;

    TFLOAT fWidth = m_pEntryC8->GetWidth();
    TFLOAT fHeight = m_pEntryC8->GetHeight();
    TFLOAT fNegHalfWidth = -fWidth * 0.5f;

    m_pIconB8->Unk7F2AC944(fWidth * fVar + fNegHalfWidth, 0.0f, 0.0f);
    m_pIconC0->Unk7F2AC944(fWidth * 0.5f, 0.0f, 0.0f);

    fWidth *= fVar;
    m_pIconBC->SetDimensions(fWidth, fHeight);
    m_pIconBC->Unk7F2AC944(fWidth * 0.5f + fNegHalfWidth, 0.0f, 0.0f);

    TVector2 aUV0(m_pEntryC8->m_fUnk1C, m_pEntryC8->m_fUnk20);
    TVector2 aUV1(m_pEntryC8->m_fUnk24, m_pEntryC8->m_fUnk28);
    TVector2 aUV2(m_pEntryC8->m_fUnk2C, m_pEntryC8->m_fUnk30);
    TVector2 aUV3(m_pEntryC8->m_fUnk34, m_pEntryC8->m_fUnk38);
    TFLOAT fCorrection = (aUV1.x - aUV0.x) * (1.0f - fVar);
    aUV1.x -= fCorrection;
    aUV2.x -= fCorrection;
    m_pIconBC->Unk7F2AE6CC(&aUV0, &aUV1, &aUV2, &aUV3);
}

TBOOL ALoadingScreenState::OnUpdate(TFLOAT a_fDeltaTime)
{
    TFLOAT fScale = 0.0f;
    if (m_pUnk58->m_iUnkD4) {
        TINT iDivisor = 0x21;
        fScale = (TFLOAT)m_pUnk58->m_iUnkD4 / (TFLOAT)iDivisor;
    }

    Unk7F009B24(fScale);

    if (m_pUnk58->Unk7F06BFA4(a_fDeltaTime)) {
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
