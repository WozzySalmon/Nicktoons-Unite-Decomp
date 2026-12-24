// Unit 0x7F204E20-0x7F205A24: TUnk7F204E20.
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

// ---- TUnk7F204E20: the HUD of a character ----

TUnk7F204E20::TUnk7F204E20(APlayerEntity *a_pOwner, TVector2 a_vNameOffset, TFLOAT a_fWidth,
                           TFLOAT a_fHeight, TFLOAT a_fAngle, TINT a_iNameAnchor,
                           TINT a_iNamePivot, TINT a_iIndex)
{
    m_pUnk50 = TNULL;
    m_pUnk54 = TNULL;
    m_pUnk58 = TNULL;
    m_pUnk5C = TNULL;
    m_pUnk60 = TNULL;
    m_pUnk64 = TNULL;
    m_pUnk68 = TNULL;
    m_pName = TNULL;
    m_pFont = TNULL;
    m_fUnk74 = 0.0f;
    m_iUnk78 = 0;
    m_fUnk7C = 0.0f;
    m_pOwner = a_pOwner;
    TUnk8019565C00 *pBlock = TUnk8019565C::ms_pSingleton->m_pUnk00;
    Unk7F2AC9D8(a_fWidth, a_fHeight);

    const TCHAR *szArrow = "SelectArrow";
    m_pUnk54 = new TUnk7F20B2E8(a_pOwner, szArrow);
    m_pUnk54->SetAttachment(4, 4);
    TFLOAT fW, fH;
    m_pUnk54->GetDimensions(fW, fH);

    m_pUnk50 = new T2GUIRectangle();
    m_pUnk50->Create(fW, fH);
    m_pUnk50->SetAttachment(4, 4);
    m_pUnk50->Show();
    m_pUnk50->SetColour(Unk7F211480Colour(0.0f, 0.0f, 0.0f, 0.0f));

    const TCHAR *szBar = "Bar";
    m_pUnk60 = new T2GUIRectangle();
    m_pUnk60->Create(fW * pBlock->m_fUnk70, fH);
    m_pUnk60->SetColour(Unk7F211480Colour(0.0f, 0.0f, 0.0f, 0.0f));
    m_pUnk60->SetAttachment(5, 5);
    m_pUnk60->Show();

    m_pUnk58 = new TUnk7F204C60(a_pOwner, szBar, a_iIndex);
    m_pUnk58->SetAttachment(3, 3);
    m_pUnk58->SetFrontColour(Unk7F211480Colour(pBlock->m_fUnk40, pBlock->m_fUnk44, pBlock->m_fUnk48, 1.0f));
    m_pUnk58->SetBackColour(Unk7F211480Colour(pBlock->m_fUnk58, pBlock->m_fUnk5C, pBlock->m_fUnk60, 1.0f));

    m_pUnk5C = new TUnk7F20B0CC(a_pOwner, szBar, a_iIndex);
    m_pUnk5C->SetAttachment(5, 5);
    m_pUnk5C->SetFrontColour(Unk7F211480Colour(pBlock->m_fUnk4C, pBlock->m_fUnk50, pBlock->m_fUnk54, 1.0f));
    m_pUnk5C->SetBackColour(Unk7F211480Colour(pBlock->m_fUnk58, pBlock->m_fUnk5C, pBlock->m_fUnk60, 1.0f));
    m_pUnk60->AddChildTail(m_pUnk58);
    m_pUnk60->AddChildTail(m_pUnk5C);

    m_pUnk68 = new T2GUIRectangle();
    m_pUnk68->Create(fW * pBlock->m_fUnk78, fH);
    m_pUnk68->SetAttachment(3, 3);
    m_pUnk68->SetColour(Unk7F211480Colour(0.0f, 0.0f, 0.0f, 0.0f));
    m_pUnk68->Show();
    m_pUnk64 = new TUnk7F20CD9C(m_pOwner, -a_fAngle);
    m_pUnk64->SetAttachment(4, 4);
    m_pUnk68->AddChildTail(m_pUnk64);

    m_pUnk50->AddChildTail(m_pUnk54);
    m_pUnk50->AddChildTail(m_pUnk60);
    m_pUnk50->AddChildTail(m_pUnk68);
    m_pUnk50->m_oTransform.Rotate(a_fAngle);
    AddChildTail(m_pUnk50);

    TINT iPlayer = a_pOwner->m_iUnk314;
    const TWCHAR *wszName = GetCharacterName(iPlayer);
    m_pFont = TUnk801956C0::ms_pSingleton;
    m_pName = new TUnk7F20E4B0();
    m_pName->SetUpText((TINT)m_pFont, wszName, m_pFont->GetWidth(wszName, 1.0f));
    m_pName->SetAttachment(a_iNameAnchor, a_iNamePivot);
    m_pName->Show();
    m_pName->m_fUnk84 = pBlock->m_fUnk228;
    m_pName->m_fUnk80 = pBlock->m_fUnk22C;
    TBOOL bCreated = TUnk80195D14::IsSingletonCreated();
    if (bCreated == TTRUE && iPlayer != 4)
        m_pName->SetBaseColour(TUnk80195D14::ms_pSingleton->GetColour(iPlayer));
    AddChildTail(m_pName);
    T2GUITransform &rTrans = m_pName->m_oTransform;
    rTrans.SetTranslation(rTrans.m_aVectors[2].x + a_vNameOffset.x, rTrans.m_aVectors[2].y + a_vNameOffset.y);
    m_oTransform.Scale(pBlock->m_fUnk3C, pBlock->m_fUnk3C);
    m_pUnk64->ScaleWeaponPicture(pBlock->m_fUnkF4);
    Show();
}

TUnk7F204E20::~TUnk7F204E20()
{
    if (m_pUnk5C) {
        m_pUnk5C->RemoveFromParent();
        if (m_pUnk5C)
            delete m_pUnk5C;
        m_pUnk5C = TNULL;
    }
    if (m_pUnk58) {
        m_pUnk58->RemoveFromParent();
        if (m_pUnk58)
            delete m_pUnk58;
        m_pUnk58 = TNULL;
    }
    if (m_pUnk60) {
        m_pUnk60->RemoveFromParent();
        if (m_pUnk60)
            delete m_pUnk60;
        m_pUnk60 = TNULL;
    }
    if (m_pUnk64) {
        m_pUnk64->RemoveFromParent();
        if (m_pUnk64)
            delete m_pUnk64;
        m_pUnk64 = TNULL;
    }
    if (m_pUnk68) {
        m_pUnk68->RemoveFromParent();
        if (m_pUnk68)
            delete m_pUnk68;
        m_pUnk68 = TNULL;
    }
    if (m_pUnk54) {
        m_pUnk54->RemoveFromParent();
        if (m_pUnk54)
            delete m_pUnk54;
        m_pUnk54 = TNULL;
    }
    if (m_pUnk50) {
        m_pUnk50->RemoveFromParent();
        if (m_pUnk50)
            delete m_pUnk50;
        m_pUnk50 = TNULL;
    }
    if (m_pName) {
        m_pName->RemoveFromParent();
        if (m_pName)
            delete m_pName;
        m_pName = TNULL;
    }
}

void TUnk7F204E20::Tick(TFLOAT a_fDeltaTime)
{
    T2GUIElement::Tick(a_fDeltaTime);
}

void TUnk7F204E20::ShowWeapon()
{
    m_pUnk64->ShowWeapon();
}

void TUnk7F204E20::ShowWeaponHeld()
{
    m_pUnk64->ShowWeaponHeld();
}

void TUnk7F204E20::ReleaseWeapon()
{
    m_pUnk64->ReleaseWeapon();
}

void TUnk7F204E20::ShowCharacter()
{
    m_pUnk64->ShowCharacter();
}

void TUnk7F204E20::StartFades()
{
    m_pUnk54->StartFades();
    m_pUnk58->StartIconFades();
    m_pUnk5C->StartIconFades();
    m_pUnk64->StartFades();
}

void TUnk7F204E20::SetFadesRunning(TINT a_iRunning)
{
    m_pUnk54->SetFadesRunning(a_iRunning);
    m_pUnk58->SetIconFadesRunning(a_iRunning);
    m_pUnk5C->SetIconFadesRunning(a_iRunning);
    m_pUnk64->SetFadesRunning(a_iRunning);
}

void TUnk7F204E20::SetFadeSpeeds(TFLOAT a_fUnk)
{
    TUnk8019565C00 *pBlock = TUnk8019565C::ms_pSingleton->m_pUnk00;
    m_pUnk54->SetFaceFadeSpeed(pBlock->m_fUnk118);
    m_pUnk54->SetTokenFadeSpeed(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk11C);
    m_pUnk54->SetCountFadeSpeed(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk120);
    m_pUnk54->SetBackFadeSpeed(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk168);
    m_pUnk58->SetFrontFadeSpeed(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnkB8);
    m_pUnk58->SetBackFadeSpeed(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnkBC);
    m_pUnk5C->SetFrontFadeSpeed(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnkB8);
    m_pUnk5C->SetBackFadeSpeed(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnkBC);
    m_pUnk64->SetFadeSpeed(a_fUnk);
}

void TUnk7F204E20::SetWeaponAttachment(TINT a_iAnchor, TINT a_iPivot)
{
    m_pUnk64->SetCharacterAttachment(a_iAnchor, a_iPivot);
}

void TUnk7F204E20::SetWeaponScale(TFLOAT a_fScale)
{
    m_pUnk64->ScaleCharacterPicture(a_fScale);
}

void TUnk7F204E20::UpdateName()
{
    if (m_pOwner) {
        TBOOL bCreated = TUnk80195D14::IsSingletonCreated();
        if (bCreated == TTRUE) {
            TINT iPlayer = m_pOwner->m_iUnk314;
            const TWCHAR *wszName = GetCharacterName(iPlayer);
            m_pName->GetText()->SetText(wszName);
            m_pName->GetText()->SetLayoutWidth(m_pFont->GetWidth(wszName, 1.0f));
            if (iPlayer != 4)
                m_pName->GetText()->m_iUnk3C = TUnk80195D14::ms_pSingleton->GetColour(iPlayer);
            m_pName->GetText()->SetAlpha(1.0f);
            m_pName->SetAlphaAnimation(TTRUE, 0, TTRUE);
        }
    }
}
