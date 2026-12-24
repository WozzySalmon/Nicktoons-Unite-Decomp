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
#include "game/T2GUIPolygon.h"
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
#include "game/A2GUIRenderer.h"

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
    m_uiUnkD4 = Unk7F211480Colour(0.0f, 0.0f, 0.0f, 1.0f);
    TUnk8019565C00 *pBlock = TUnk8019565C::ms_pSingleton->m_pUnk00;
    T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection(a_szName);
    T2GUITextureSection *pBack = T2GUITextureSectionManager::GetTextureSection("SelectArrowBack");
    TFLOAT fW = pSection->GetWidth();
    TFLOAT fH = pSection->GetHeight();

    m_pUnkBC = new TUnk7F20E260();
    m_pUnkBC->SetSize(fW, fH);
    m_pUnkBC->SetAttachment(4, 4);
    m_pUnkBC->SetPicture(pSection);
    m_pUnkBC->Show();
    m_pUnkBC->m_fUnk84 = pBlock->m_fUnkD4;
    m_pUnkBC->m_fUnk80 = pBlock->m_fUnkD8;

    m_pUnkC0 = new T2GUIRectangle();
    m_pUnkC0->Create(fW * pBlock->m_fUnk150, fH);
    m_pUnkC0->SetAttachment(3, 3);
    m_pUnkC0->m_iUnk3C = 0;
    m_pUnkC0->Show();
    m_pUnkC0->AddChildTail(m_pUnkBC);

    TFLOAT fBackW = pBack->GetWidth();
    TFLOAT fBackH = pBack->GetHeight();
    m_pUnkC4 = new TUnk7F20E260();
    m_pUnkC4->SetSize(fBackW, fBackH);
    m_pUnkC4->SetAttachment(4, 4);
    m_pUnkC4->SetPicture(pBack);
    m_pUnkC4->Show();
    m_uiUnkD4 = Unk7F211480Colour(pBlock->m_fUnk124, pBlock->m_fUnk128, pBlock->m_fUnk12C, 1.0f);
    m_pUnkC4->m_oPicture.m_iUnk3C = m_uiUnkD4;
    m_pUnkC4->m_uiUnk60 = m_uiUnkD4;
    m_pUnkC4->m_fUnk54 = pBlock->m_fUnk130;
    m_pUnkC4->m_fUnk68 = pBlock->m_fUnk134;
    m_pUnkC4->m_pUnkB0 = this;
    m_pUnkC4->m_fUnk84 = pBlock->m_fUnkD4;
    m_pUnkC4->m_fUnk80 = pBlock->m_fUnkD8;

    T2GUITextureSection *pBar = T2GUITextureSectionManager::GetTextureSection("BarBack");
    fW = pBar->GetWidth();
    fH = pBar->GetHeight();
    m_pUnkC8 = new TUnk7F20E260();
    m_pUnkC8->SetSize(fW, fH);
    m_pUnkC8->SetAttachment(4, 4);
    m_pUnkC8->SetPicture(pBar);
    m_pUnkC8->Show();
    m_pUnkC8->SetBaseColour(Unk7F211480Colour(pBlock->m_fUnk64, pBlock->m_fUnk68, pBlock->m_fUnk6C, 1.0f));
    m_pUnkC8->m_fUnk84 = pBlock->m_fUnkD4;
    m_pUnkC8->m_fUnk80 = pBlock->m_fUnkD8;

    m_pUnkCC = new T2GUIRectangle();
    m_pUnkCC->Create(fW * pBlock->m_fUnk154, fH);
    m_pUnkCC->SetAttachment(5, 5);
    m_pUnkCC->m_iUnk3C = 0;
    m_pUnkCC->Show();
    m_pUnkCC->AddChildTail(m_pUnkC8);

    T2GUITextureSection *pCircle = T2GUITextureSectionManager::GetTextureSection("CircleBlob");
    fW = pCircle->GetWidth();
    fH = pCircle->GetHeight();
    m_pUnkD0 = new TUnk7F20E260();
    m_pUnkD0->SetSize(fW, fH);
    m_pUnkD0->SetAttachment(3, 3);
    m_pUnkD0->SetPicture(pCircle);
    m_pUnkD0->Show();
    m_pUnkD0->SetDimensions(fW * pBlock->m_fUnk14C, fH * pBlock->m_fUnk14C);
    m_pUnkD0->SetBaseColour(Unk7F211480Colour(pBlock->m_fUnk158, pBlock->m_fUnk15C, pBlock->m_fUnk160, 1.0f));
    m_pUnkD0->m_oTransform.Scale(pBlock->m_fUnk164, pBlock->m_fUnk164);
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

void TUnk7F20B2E8::SetPictureColour(TUINT32 a_uiColour)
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
                TUINT32 uiColour = TUnk80195D14::ms_pSingleton->GetColour(iCharacter);
                SetPictureColour(uiColour);
                if (m_pUnkC4->m_iUnk4C == 0)
                    m_pUnkC4->StartColourAnimationFrom(1, uiColour, 0);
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

void TUnk7F20B2E8::StartFades()
{
    if (m_pUnkB4->m_iUnk314 != 4)
        m_pUnkBC->StartFade();
    else
        m_pUnkBC->SetAnimatedAlpha(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk114);
    m_pUnkD0->StartFade();
    m_pUnkC4->StartFade();
    m_pUnkC8->StartFade();
}

void TUnk7F20B2E8::SetFadesRunning(TINT a_iRunning)
{
    m_pUnkBC->SetAlphaAnimation(a_iRunning, 0, 1);
    m_pUnkD0->SetAlphaAnimation(a_iRunning, 0, 1);
    m_pUnkC4->SetAlphaAnimation(a_iRunning, 0, 1);
    m_pUnkC8->SetAlphaAnimation(a_iRunning, 0, 1);
}

void TUnk7F20B2E8::SetFaceFadeSpeed(TFLOAT a_fUnk)
{
    m_pUnkBC->m_fUnk74 = a_fUnk;
}

void TUnk7F20B2E8::SetTokenFadeSpeed(TFLOAT a_fUnk)
{
    m_pUnkC4->m_fUnk74 = a_fUnk;
}

void TUnk7F20B2E8::SetCountFadeSpeed(TFLOAT a_fUnk)
{
    m_pUnkC8->m_fUnk74 = a_fUnk;
}

void TUnk7F20B2E8::SetBackFadeSpeed(TFLOAT a_fUnk)
{
    m_pUnkD0->m_fUnk74 = a_fUnk;
}

void TUnk7F20B2E8::OnColourAnimationEnd()
{
    if (m_pUnkC4) {
        m_pUnkC4->m_oPicture.m_iUnk3C = m_uiUnkD4;
        m_pUnkC4->SetAnimatedAlpha(m_pUnkBC->GetAnimatedAlpha());
    }
}
