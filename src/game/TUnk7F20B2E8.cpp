// Unit 0x7F20B2E8-0x7F20BF94: TUnk7F20B2E8.
#include <new>
#include "game/TUnk7F20EFA4.h"
#include "toshi/TSkeleton.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "toshi/TColor.h"
#include "game/ALoadingScreenState.h"
#include "game/TUnk7F202744.h"
#include "game/TUnk7F2029D8.h"
#include "game/TUnk7F219FDC.h"
#include "game/TUnk7F20E260.h"
#include "game/TUnk7F20E4B0.h"
#include "game/TUnk7F203F38.h"
#include "game/TUnk7F204B5C.h"
#include "game/TUnk7F204C60.h"
#include "game/TUnk7F20A894.h"
#include "game/TUnk7F20B2E8.h"
#include "game/TUnk7F20C4B8.h"
#include "game/TUnk7F20B0CC.h"
#include "game/TUnk7F20CD9C.h"
#include "game/TUnk7F204E20.h"
#include "game/TUnk7F20E668.h"
#include "game/TUnk7F203B2C.h"
#include "game/TUnk7F2034D0.h"
#include "game/TUnk7F20BF94.h"
#include "game/ARandom.h"
#include "game/TUnk7F21171C.h"
#include "game/TUnk7F2132F0.h"
#include "toshi/TStringManager.h"
#include "game/TUnk80195C40.h"
#include "game/AInputMapManager.h"
#include "game/AApplication.h"
#include "game/AGameState.h"
#include "game/ASoundManager.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk7F2AE338.h"
#include "game/TUnk7F215A70.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/AAINetworkCreationState.h"
#include "toshi/TMath.h"
#include "toshi/TVector2.h"
#include "game/TUnk801956C0.h"
#include "toshi/T2Locale.h"
#include "game/TUnk80195DE0.h"
#include "game/APlayerEntity.h"
#include "game/TUnk80195D1C.h"
#include "game/TUnk7F20D7D0.h"
#include "game/TUnk80195D0C.h"
#include "toshi/PPropertyReader.h"
#include "game/TUnk7F21A4EC.h"
#include "game/AGUISystem.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TInputDeviceMouse.h"
#include "toshi/TInputInterface.h"
#include "toshi/T2GUITransform.h"
#include "game/TUnk7F038FFC.h"

// ---- TUnk7F20B2E8: a character's HUD icon ----

TUnk7F20B2E8::TUnk7F20B2E8(APlayerEntity *a_pOwner, const TCHAR *a_szName)
{
    m_pUnkB4 = a_pOwner;
    m_iUnkB8 = 4;
    m_pUnkBC = TNULL;
    m_pUnkC0 = TNULL;
    m_pUnkC4 = TNULL;
    m_pUnkC8 = TNULL;
    m_pUnkCC = TNULL;
    m_pUnkD0 = TNULL;
    m_uiUnkD4 = 0xFF;
    TFLOAT fZero = 0.0f;
    TFLOAT fScale = 255.0f;
    TUnk8019565C00 *pBlock = TUnk8019565C::ms_pSingleton->m_pUnk00;
    TUnk7F2AECAC *pSection = T2GUITextureSectionManager::GetTextureSection(a_szName);
    TUnk7F2AECAC *pBack = T2GUITextureSectionManager::GetTextureSection("SelectArrowBack");
    TFLOAT fW = pSection->GetWidth();
    TFLOAT fH = pSection->GetHeight();

    m_pUnkBC = new TUnk7F20E260();
    m_pUnkBC->Unk7F20E338(fW, fH);
    m_pUnkBC->m_iUnk30 = m_pUnkBC->m_iUnk2C = 4;
    m_pUnkBC->Unk7F20E35C(pSection);
    m_pUnkBC->m_uiFlags |= 1;
    m_pUnkBC->m_fUnk84 = pBlock->m_fUnkD4;
    m_pUnkBC->m_fUnk80 = pBlock->m_fUnkD8;

    m_pUnkC0 = new TUnk7F2AE5C0();
    m_pUnkC0->Unk7F2AE640(fW * pBlock->m_fUnk150, fH);
    m_pUnkC0->m_iUnk30 = m_pUnkC0->m_iUnk2C = 3;
    m_pUnkC0->m_iUnk3C = 0;
    m_pUnkC0->m_uiFlags |= 1;
    m_pUnkC0->AddChildTail(m_pUnkBC);

    TFLOAT fBackW = pBack->GetWidth();
    TFLOAT fBackH = pBack->GetHeight();
    m_pUnkC4 = new TUnk7F20E260();
    m_pUnkC4->Unk7F20E338(fBackW, fBackH);
    m_pUnkC4->m_iUnk30 = m_pUnkC4->m_iUnk2C = 4;
    m_pUnkC4->Unk7F20E35C(pBack);
    m_pUnkC4->m_uiFlags |= 1;
    m_uiUnkD4 = (TINT)(pBlock->m_fUnk124 * fScale) << 24 | (TINT)(pBlock->m_fUnk128 * fScale) << 16 | (TINT)(pBlock->m_fUnk12C * fScale) << 8 | 0xFF;
    m_pUnkC4->m_oPicture.m_iUnk3C = m_uiUnkD4;
    m_pUnkC4->m_uiUnk60 = m_uiUnkD4;
    m_pUnkC4->m_fUnk54 = pBlock->m_fUnk130;
    m_pUnkC4->m_fUnk68 = pBlock->m_fUnk134;
    m_pUnkC4->m_pUnkB0 = this;
    m_pUnkC4->m_fUnk84 = pBlock->m_fUnkD4;
    m_pUnkC4->m_fUnk80 = pBlock->m_fUnkD8;

    TUnk7F2AECAC *pBar = T2GUITextureSectionManager::GetTextureSection("BarBack");
    fW = pBar->GetWidth();
    fH = pBar->GetHeight();
    m_pUnkC8 = new TUnk7F20E260();
    m_pUnkC8->Unk7F20E338(fW, fH);
    m_pUnkC8->m_iUnk30 = m_pUnkC8->m_iUnk2C = 4;
    m_pUnkC8->Unk7F20E35C(pBar);
    m_pUnkC8->m_uiFlags |= 1;
    m_pUnkC8->Unk11((TINT)(pBlock->m_fUnk64 * fScale) << 24 | (TINT)(pBlock->m_fUnk68 * fScale) << 16 | (TINT)(pBlock->m_fUnk6C * fScale) << 8 | 0xFF);
    m_pUnkC8->m_fUnk84 = pBlock->m_fUnkD4;
    m_pUnkC8->m_fUnk80 = pBlock->m_fUnkD8;

    m_pUnkCC = new TUnk7F2AE5C0();
    m_pUnkCC->Unk7F2AE640(fW * pBlock->m_fUnk154, fH);
    m_pUnkCC->m_iUnk30 = m_pUnkCC->m_iUnk2C = 5;
    m_pUnkCC->m_iUnk3C = 0;
    m_pUnkCC->m_uiFlags |= 1;
    m_pUnkCC->AddChildTail(m_pUnkC8);

    TUnk7F2AECAC *pCircle = T2GUITextureSectionManager::GetTextureSection("CircleBlob");
    fW = pCircle->GetWidth();
    fH = pCircle->GetHeight();
    m_pUnkD0 = new TUnk7F20E260();
    m_pUnkD0->Unk7F20E338(fW, fH);
    m_pUnkD0->m_iUnk30 = m_pUnkD0->m_iUnk2C = 3;
    m_pUnkD0->Unk7F20E35C(pCircle);
    m_pUnkD0->m_uiFlags |= 1;
    m_pUnkD0->SetDimensions(fW * pBlock->m_fUnk14C, fH * pBlock->m_fUnk14C);
    m_pUnkD0->Unk11((TINT)(pBlock->m_fUnk158 * fScale) << 24 | (TINT)(pBlock->m_fUnk15C * fScale) << 16 | (TINT)(pBlock->m_fUnk160 * fScale) << 8 | 0xFF);
    T2GUITransform *pTransform = &m_pUnkD0->m_oTransform;
    TFLOAT fIconScale = pBlock->m_fUnk164;
    T2GUITransform oScale;
    oScale.m_aVectors[0].x = fIconScale;
    oScale.m_aVectors[0].y = fZero;
    oScale.m_aVectors[1].x = fZero;
    oScale.m_aVectors[1].y = fIconScale;
    oScale.m_aVectors[2].x = fZero;
    oScale.m_aVectors[2].y = fZero;
    pTransform->PreMultiply(oScale);
    m_pUnkD0->m_fUnk84 = pBlock->m_fUnkD4;
    m_pUnkD0->m_fUnk80 = pBlock->m_fUnkD8;

    AddChildTail(m_pUnkC4);
    AddChildTail(m_pUnkC0);
    AddChildTail(m_pUnkCC);
    Unk7F2AC9D8(fBackW, fBackH);
    m_uiFlags |= 1;
}

TUnk7F20B2E8::~TUnk7F20B2E8()
{
    if (m_pUnkD0) {
        m_pUnkD0->RemoveFromParent();
        if (m_pUnkD0)
            delete m_pUnkD0;
        m_pUnkD0 = TNULL;
    }
    if (m_pUnkC4) {
        m_pUnkC4->RemoveFromParent();
        if (m_pUnkC4)
            delete m_pUnkC4;
        m_pUnkC4 = TNULL;
    }
    if (m_pUnkBC) {
        m_pUnkBC->RemoveFromParent();
        if (m_pUnkBC)
            delete m_pUnkBC;
        m_pUnkBC = TNULL;
    }
    if (m_pUnkC0) {
        m_pUnkC0->RemoveFromParent();
        if (m_pUnkC0)
            delete m_pUnkC0;
        m_pUnkC0 = TNULL;
    }
    if (m_pUnkC8) {
        m_pUnkC8->RemoveFromParent();
        if (m_pUnkC8)
            delete m_pUnkC8;
        m_pUnkC8 = TNULL;
    }
    if (m_pUnkCC) {
        m_pUnkCC->RemoveFromParent();
        if (m_pUnkCC)
            delete m_pUnkCC;
        m_pUnkCC = TNULL;
    }
}

void TUnk7F20B2E8::Unk7F20BBA8(TUINT32 a_uiColour)
{
    if (m_pUnkBC)
        m_pUnkBC->m_oPicture.m_iUnk3C = a_uiColour;
}

void TUnk7F20B2E8::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pUnkB4) {
        TINT iCharacter = m_pUnkB4->m_iUnk314;
        if (iCharacter != 4) {
            if (m_iUnkB8 != iCharacter) {
                TUINT32 uiColour = TUnk80195D14::ms_pSingleton->Unk7F1C7440(iCharacter);
                Unk7F20BBA8(uiColour);
                if (m_pUnkC4->m_iUnk4C == 0)
                    m_pUnkC4->Unk7F20DC74(1, uiColour, 0);
            }
            if (!m_pUnkD0->IsVisible())
                m_pUnkD0->Show();
            if (!m_pUnkC4->IsVisible())
                m_pUnkC4->Show();
            if (!m_pUnkC8->IsVisible())
                m_pUnkC8->Show();
        } else {
            TUnk8019565C00 *pBlock = TUnk8019565C::ms_pSingleton->m_pUnk00;
            m_pUnkBC->m_oPicture.SetRGB(pBlock->m_fUnk108, pBlock->m_fUnk10C, pBlock->m_fUnk110);
            if (m_pUnkD0->IsVisible() == TTRUE)
                m_pUnkD0->SetFlag(1, TFALSE);
        }
        m_iUnkB8 = iCharacter;
    }
    TUnk7F20DA24::Tick(a_fDeltaTime);
}

void TUnk7F20B2E8::Unk7F20BDA0()
{
    if (m_pUnkB4->m_iUnk314 != 4)
        m_pUnkBC->Unk7F20DE58();
    else
        m_pUnkBC->Unk15(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk114);
    m_pUnkD0->Unk7F20DE58();
    m_pUnkC4->Unk7F20DE58();
    m_pUnkC8->Unk7F20DE58();
}

void TUnk7F20B2E8::Unk7F20BE24(TINT a_iRunning)
{
    m_pUnkBC->Unk14(a_iRunning, 0, 1);
    m_pUnkD0->Unk14(a_iRunning, 0, 1);
    m_pUnkC4->Unk14(a_iRunning, 0, 1);
    m_pUnkC8->Unk14(a_iRunning, 0, 1);
}

void TUnk7F20B2E8::Unk7F20BEEC(TFLOAT a_fUnk)
{
    m_pUnkBC->m_fUnk74 = a_fUnk;
}

void TUnk7F20B2E8::Unk7F20BEF8(TFLOAT a_fUnk)
{
    m_pUnkC4->m_fUnk74 = a_fUnk;
}

void TUnk7F20B2E8::Unk7F20BF04(TFLOAT a_fUnk)
{
    m_pUnkC8->m_fUnk74 = a_fUnk;
}

void TUnk7F20B2E8::Unk7F20BF10(TFLOAT a_fUnk)
{
    m_pUnkD0->m_fUnk74 = a_fUnk;
}

void TUnk7F20B2E8::Unk13()
{
    if (m_pUnkC4) {
        m_pUnkC4->m_oPicture.m_iUnk3C = m_uiUnkD4;
        m_pUnkC4->Unk15(m_pUnkBC->Unk16());
    }
}
