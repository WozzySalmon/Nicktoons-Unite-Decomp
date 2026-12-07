// Unit 0x7F202744-0x7F21863C: the HUD and menu GUI elements (credit lines,
// the plasma background, the lives and weapon icons, the front-end menu).

#include <new>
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
#include "game/TUnk7F20EFA4.h"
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

// T2Vector copies this file defines out of line (with TUnk7F2034D0 and
// TUnk7F20BF94).
template <>
TINT T2Vector<TUnk7F20C4B8 *, 4>::Size() const;
template <>
TUnk7F20C4B8 *&T2Vector<TUnk7F20C4B8 *, 4>::Back();
template <>
void T2Vector<TUnk7F20C4B8 *, 4>::PopBack();
template <>
void T2Vector<TUnk7F20C4B8 *, 4>::PushBack(TUnk7F20C4B8 *const &a_rItem);
template <>
T2Vector<TUnk7F20C4B8 *, 4>::Iterator T2Vector<TUnk7F20C4B8 *, 4>::Begin();
template <>
T2Vector<TUnk7F20C4B8 *, 4>::Iterator T2Vector<TUnk7F20C4B8 *, 4>::End();
template <>
TINT T2Vector<TUnk7F203B2C *, 5>::Size() const;
template <>
TUnk7F203B2C *&T2Vector<TUnk7F203B2C *, 5>::Back();
template <>
void T2Vector<TUnk7F203B2C *, 5>::PopBack();
template <>
T2Vector<TUnk7F2103A4Line, 5>::Iterator T2Vector<TUnk7F2103A4Line, 5>::Begin();
template <>
T2Vector<TUnk7F2103A4Line, 5>::Iterator T2Vector<TUnk7F2103A4Line, 5>::End();
template <>
void T2Vector<TUnk7F203B2C *, 5>::PushBack(TUnk7F203B2C *const &a_rItem);
template <>
T2Vector<TUnk7F203B2C *, 5>::Iterator T2Vector<TUnk7F203B2C *, 5>::Begin();
template <>
T2Vector<TUnk7F203B2C *, 5>::Iterator T2Vector<TUnk7F203B2C *, 5>::End();
template <>
void T2Vector<TUnk7F2103A4Line, 5>::PushBack(const TUnk7F2103A4Line &a_rItem);


// ---- TUnk7F202744: a line of the credits ----

TUnk7F202744::TUnk7F202744(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_fUnk64 = a_fHeight * 0.5f;
    Unk7F2AE9D0(this, TNULL, a_fWidth);
    m_iUnk30 = m_iUnk2C = 7;
    m_uiFlags &= ~1;
}

void TUnk7F202744::SetText(const TWCHAR *a_wszText, TUnk801956C0 *a_pFont, TFLOAT a_fSpacing)
{
    m_iUnk50 = (TINT)a_pFont;
    m_pUnk4C = (void *)a_wszText;
    m_iUnk5C = 1;
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    TUnk801956C0 *pFont = TUnk801956C0::ms_pSingleton;
    SetDimensions(fWidth, Unk7F2AD1B8(pFont));
    m_fUnk68 = Unk7F2AD1B8(pFont) + a_fSpacing;
    Unk7F2AC944(0.0f, m_fUnk68, 0.0f);
    m_uiFlags |= 1;
}

TUnk7F202744::~TUnk7F202744()
{
    RemoveFromParent();
}

void TUnk7F202744::Tick(TFLOAT a_fDeltaTime)
{
    if (IsVisible()) {
        m_fUnk68 -= a_fDeltaTime * 25.0f;
        if (!(-m_fUnk68 <= m_fUnk64))
            m_uiFlags &= ~1;
        Unk7F2AC944(0.0f, m_fUnk68, 0.0f);
        TUnkGUIElement::Tick(a_fDeltaTime);
    }
}

TBOOL TUnk7F202744::Unk7F2029B8()
{
    return m_fUnk68 <= 0.0f;
}

// ---- TUnk7F2029D8: the plasma background ----

extern TFLOAT lbl_80195DD8;
extern TFLOAT lbl_80195DDC;

TUnk7F2029D8::TUnk7F2029D8(const TCHAR *a_szMatLib, const TCHAR *a_szGradient, const TCHAR *a_szCloud, const TCHAR *a_szCloudAdditive)
{
    m_fUnk5C = m_fUnk58 = 0.0f;
    m_iUnk60 = TUnk7F05A498::ms_pSingleton->Unk7F05A5E4(a_szMatLib);
    Unk7F2AEFB4();
    TUtil::MemClear(m_apPicture, 0xC);
    Init(a_szGradient, a_szCloud, a_szCloudAdditive);
}

TUnk7F2029D8::~TUnk7F2029D8()
{
    Clear();
    TUnk7F05A498::ms_pSingleton->Unk7F05A778(m_iUnk60);
    Unk7F2AEFB4();
}

void TUnk7F2029D8::Tick(TFLOAT a_fDeltaTime)
{
    UpdatePicture(0, a_fDeltaTime);
    UpdatePicture(1, a_fDeltaTime);
    UpdatePicture(2, a_fDeltaTime);
}

void TUnk7F2029D8::Init(const TCHAR *a_szGradient, const TCHAR *a_szCloud, const TCHAR *a_szCloudAdditive)
{
    m_apPicture[0] = new TUnk7F2AE338();
    m_apPicture[0]->Unk7F2AE3F0(4);
    m_apPicture[0]->m_iUnk30 = m_apPicture[0]->m_iUnk2C = 0;
    m_apPicture[0]->m_iUnk3C = 0x911CBCFF;
    T2GUIMaterial *pElement = Unk7F2AECAC(a_szGradient)->m_pUnk18;
    pElement->Unk7(0);
    m_apPicture[0]->m_pUnk4C = pElement;
    AddChildTail(m_apPicture[0]);

    m_apPicture[1] = new TUnk7F2AE338();
    m_apPicture[1]->Unk7F2AE3F0(4);
    m_apPicture[1]->m_iUnk30 = m_apPicture[1]->m_iUnk2C = 0;
    pElement = Unk7F2AECAC(a_szCloud)->m_pUnk18;
    pElement->Unk7(0);
    m_apPicture[1]->m_pUnk4C = pElement;
    m_apPicture[1]->m_iUnk3C = 0x911CBCFF;
    AddChildTail(m_apPicture[1]);

    m_apPicture[2] = new TUnk7F2AE338();
    m_apPicture[2]->Unk7F2AE3F0(4);
    m_apPicture[2]->m_iUnk30 = m_apPicture[2]->m_iUnk2C = 0;
    pElement = Unk7F2AECAC(a_szCloudAdditive)->m_pUnk18;
    pElement->Unk7(3);
    m_apPicture[2]->m_pUnk4C = pElement;
    m_apPicture[2]->m_iUnk3C = 0x911CBCFF;
    AddChildTail(m_apPicture[2]);
}

void TUnk7F2029D8::Clear()
{
    TUnk7F2AE338 **ppPicture = m_apPicture;
    for (TINT i = 3; i != 0; i--) {
        if (*ppPicture) {
            (*ppPicture)->RemoveFromParent();
            if (*ppPicture)
                delete *ppPicture;
            *ppPicture = TNULL;
        }
        ppPicture++;
    }
}

void TUnk7F2029D8::UpdatePicture(TINT a_iIndex, TFLOAT a_fDeltaTime)
{
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    switch (a_iIndex) {
    case 0: {
        TFLOAT *pPos = m_apPicture[a_iIndex]->m_pFloats54;
        pPos[0] = 0.0f;
        pPos[1] = 0.0f;
        pPos[3] = 0.0f;
        pPos[2] = fWidth;
        pPos[4] = 0.0f;
        pPos[5] = fHeight;
        pPos[6] = fWidth;
        pPos[7] = fHeight;
        TFLOAT *pUV = m_apPicture[a_iIndex]->m_pFloats58;
        pUV[7] = 1.0f;
        pUV[4] = 0.0f;
        pUV[0] = 0.0f;
        pUV[1] = 0.0f;
        pUV[2] = 1.0f;
        pUV[3] = 0.0f;
        pUV[5] = 1.0f;
        pUV[6] = 1.0f;
        return;
    }
    case 1: {
        m_fUnk58 = a_fDeltaTime * lbl_80195DD8 + m_fUnk58;
        TMath::NormaliseAngle(m_fUnk58);
        TVector2 vOffset;
        vOffset.x = 0.0f;
        vOffset.y = 1.0f;
        vOffset.Rotate(m_fUnk58);
        TFLOAT *pPos = m_apPicture[a_iIndex]->m_pFloats54;
        pPos[0] = 0.0f;
        pPos[1] = 0.0f;
        pPos[3] = 0.0f;
        pPos[2] = fWidth;
        pPos[4] = 0.0f;
        pPos[5] = fHeight;
        pPos[6] = fWidth;
        pPos[7] = fHeight;
        TFLOAT *pUV = m_apPicture[a_iIndex]->m_pFloats58;
        pUV[0] = vOffset.x;
        pUV[1] = vOffset.y;
        pUV[2] = vOffset.x + 2.0f;
        pUV[3] = vOffset.y;
        pUV[4] = vOffset.x;
        pUV[5] = vOffset.y + 2.0f;
        pUV[6] = vOffset.x + 2.0f;
        pUV[7] = vOffset.y + 2.0f;
        return;
    }
    case 2: {
        TFLOAT fScroll = a_fDeltaTime * lbl_80195DDC + m_fUnk5C;
        m_fUnk5C = fScroll;
        if (!(fScroll < 1.0f))
            m_fUnk5C = 0.0f;
        TFLOAT *pPos = m_apPicture[a_iIndex]->m_pFloats54;
        pPos[0] = 0.0f;
        pPos[1] = 0.0f;
        pPos[3] = 0.0f;
        pPos[2] = fWidth;
        pPos[4] = 0.0f;
        pPos[5] = fHeight;
        pPos[6] = fWidth;
        pPos[7] = fHeight;
        TFLOAT *pUV = m_apPicture[a_iIndex]->m_pFloats58;
        pUV[1] = m_fUnk5C;
        pUV[0] = 0.0f;
        pUV[2] = 1.0f;
        pUV[3] = m_fUnk5C;
        pUV[4] = 0.0f;
        pUV[5] = m_fUnk5C + 1.0f;
        pUV[6] = 1.0f;
        pUV[7] = m_fUnk5C + 1.0f;
        return;
    }
    }
}

void TUnk7F2029D8::Unk7F202FE0(TFLOAT a_fAlpha)
{
    TUnk7F2AE338 **ppPicture = m_apPicture;
    for (TINT i = 3; i != 0; i--) {
        TUnk7F2AE338 *pPicture = *ppPicture++;
        if (pPicture)
            pPicture->SetAlpha(a_fAlpha);
    }
}

TFLOAT TUnk7F2029D8::Unk7F20303C(TINT a_iIndex)
{
    return m_apPicture[a_iIndex]->GetAlpha();
}

// ---- TUnk7F203068: the AI network editor's debug button ----

TUnk7F203068::TUnk7F203068(const void *a_pStyle, void *a_pFont)
    : TUnk7F21A4EC(-1, 0x77000000, 0, 0, (const TCHAR **)a_pStyle), m_pText(TNULL), m_pfnCallback(TNULL), m_pUserData(TNULL), m_pFont(a_pFont)
{
    m_bUnkD0 = 0;
    m_bPressed = 0;
    m_bUnkD4 = 1;
    m_pText = new TUnk7F2AE940();
    Unk7F2AE9D0(m_pText, m_pFont, 0.0f);
    m_pText->m_iUnk30 = m_pText->m_iUnk2C = 1;
    AddChildTail(m_pText);
}

TUnk7F203068::~TUnk7F203068()
{
    m_pText->RemoveFromParent();
    if (m_pText)
        delete m_pText;
}

void TUnk7F203068::SetText(const TWCHAR *a_wszText)
{
    m_strText = a_wszText;
    m_pText->m_pUnk4C = (void *)m_strText.GetString(0);
    m_pText->m_iUnk5C = 1;
    TFLOAT fScale = Unk7F2AD250(m_pFont, m_strText.GetString(0), 1.0f);
    m_pText->m_fUnk34 = fScale;
    m_pText->m_iUnk5C = 1;
    TFLOAT fWidth, fHeight;
    Unk7F21AF44(fWidth, fHeight);
    TFLOAT fTextWidth, fTextHeight;
    m_pText->GetDimensions(fTextWidth, fTextHeight);
    fTextWidth += fWidth;
    fTextHeight += fHeight;
    SetDimensions(fTextWidth, fTextHeight);
}

void TUnk7F203068::SetVisible(TBOOL a_bVisible)
{
    m_bUnkD4 = a_bVisible;
    if (a_bVisible != 0) {
        m_pText->m_iUnk3C = -1;
        return;
    }
    m_pText->m_iUnk3C = 0x7F7F7FFF;
}

// Follows the pointer: notes whether it is over the button, and while the
// button is enabled calls the callback once per press of the left mouse
// button over it.
void TUnk7F203068::Tick(TFLOAT a_fDeltaTime)
{
    TGUIScreen *pScreen = AGUISystem::GetSingleton()->m_pScreen;
    TFLOAT fX = (TFLOAT)pScreen->m_iPointerX;
    TFLOAT fY = (TFLOAT)pScreen->m_iPointerY;
    lbl_80196140->GetUnk00()->Unk7F0391F8(&fX, &fY);
    T2GUITransform oTransform;
    Unk7F2ACABC(oTransform);
    TVector2 vPoint;
    oTransform.GetTranslation(vPoint);
    fX -= vPoint.x;
    fY -= vPoint.y;
    vPoint.Set(fX, fY);
    m_bPressed = Unk10(&vPoint.x);
    if (m_bUnkD4) {
        switch (m_bUnkD0) {
        case 0:
            if (m_bPressed) {
                TInputDeviceMouse *pMouse = (TInputDeviceMouse *)TInputInterface::GetSingleton()->GetDeviceByIndex(
                    &TInputDeviceMouse::ms_oClass, 0);
                if (pMouse && pMouse->IsDown(TInputDeviceMouse::BUTTON_1)) {
                    m_bUnkD0 = 1;
                    if (m_pfnCallback)
                        m_pfnCallback(this, m_pUserData);
                }
            }
            break;
        case 1: {
            TInputDeviceMouse *pMouse = (TInputDeviceMouse *)TInputInterface::GetSingleton()->GetDeviceByIndex(
                &TInputDeviceMouse::ms_oClass, 0);
            if (pMouse && !pMouse->IsDown(TInputDeviceMouse::BUTTON_1))
                m_bUnkD0 = 0;
            break;
        }
        }
    }
    TUnkGUIElement::Tick(a_fDeltaTime);
}

// ---- TUnk7F20DA24: the base of the animated front-end elements ----

// Steps a colour towards a target by a_fStep (alpha too when a_iAlpha is 1);
// TTRUE when it is there. Compares two colours.
extern const TFLOAT g_fMaxFloat __asm__("lbl_801984EC");

// Moves a colour's parts towards a target's by a_fStep (alpha too when
// a_iAlpha is 1) into *a_puiOut; TTRUE once it is the target.
TINT Unk7F20A09C(TUINT32 a_uiColour, TUINT32 a_uiTarget, TUINT32 *a_puiOut, TINT a_iAlpha, TFLOAT a_fStep)
{
    TINT iMax = 0xFF;
    TFLOAT fR = (TFLOAT)(TINT)(a_uiColour >> 24) / (TFLOAT)iMax;
    TFLOAT fG = (TFLOAT)(TINT)((a_uiColour >> 16) & 0xFF) / (TFLOAT)iMax;
    TFLOAT fB = (TFLOAT)(TINT)((a_uiColour >> 8) & 0xFF) / (TFLOAT)iMax;
    TFLOAT fA = (TFLOAT)(TINT)(a_uiColour & 0xFF) / (TFLOAT)iMax;
    TFLOAT fTargetR = (TFLOAT)(TINT)(a_uiTarget >> 24) / (TFLOAT)iMax;
    TFLOAT fTargetG = (TFLOAT)(TINT)((a_uiTarget >> 16) & 0xFF) / (TFLOAT)iMax;
    TFLOAT fTargetB = (TFLOAT)(TINT)((a_uiTarget >> 8) & 0xFF) / (TFLOAT)iMax;
    TFLOAT fTargetA = (TFLOAT)(TINT)(a_uiTarget & 0xFF) / (TFLOAT)iMax;
    if (!(fR <= fTargetR)) {
        fR -= a_fStep;
        TMath::Clip(fR, fTargetR, g_fMaxFloat);
    } else {
        fR += a_fStep;
        TMath::Clip(fR, 0.0f, fTargetR);
    }
    if (!(fG <= fTargetG)) {
        fG -= a_fStep;
        TMath::Clip(fG, fTargetG, g_fMaxFloat);
    } else {
        fG += a_fStep;
        TMath::Clip(fG, 0.0f, fTargetG);
    }
    if (!(fB <= fTargetB)) {
        fB -= a_fStep;
        TMath::Clip(fB, fTargetB, g_fMaxFloat);
    } else {
        fB += a_fStep;
        TMath::Clip(fB, 0.0f, fTargetB);
    }
    if (a_iAlpha == 1) {
        if (!(fA <= fTargetA)) {
            fA -= a_fStep;
            TMath::Clip(fA, fTargetA, g_fMaxFloat);
        } else {
            fA += a_fStep;
            TMath::Clip(fA, 0.0f, fTargetA);
        }
    }
    TUINT32 uiColour = Unk7F211480Colour(fR, fG, fB, fA);
    *a_puiOut = uiColour;
    if (a_iAlpha == 1) {
        if (uiColour == a_uiTarget)
            return TTRUE;
    } else if (fR == fTargetR && fG == fTargetG && fB == fTargetB) {
        return TTRUE;
    }
    return TFALSE;
}
// TTRUE if the two colours are the same (with a_iAlpha 1, alpha too).
TINT Unk7F20A424(TUINT32 a_uiColour1, TUINT32 a_uiColour2, TINT a_iAlpha)
{
    if (a_iAlpha == 1)
        return a_uiColour1 == a_uiColour2;
    TUINT8 uiR1 = a_uiColour1 >> 24;
    TUINT8 uiG1 = a_uiColour1 >> 16;
    TUINT8 uiB1 = a_uiColour1 >> 8;
    TUINT8 uiR2 = a_uiColour2 >> 24;
    TUINT8 uiG2 = a_uiColour2 >> 16;
    TUINT8 uiB2 = a_uiColour2 >> 8;
    return uiR1 == uiR2 && uiG1 == uiG2 && uiB1 == uiB2;
}

// Player a_iPlayer's name (texts 0x178 to 0x17B; L"" for another number).
const TWCHAR *Unk7F20A47C(TINT a_iPlayer)
{
    const TWCHAR *wszName = (const TWCHAR *)L"";
    switch (a_iPlayer) {
    case 0:
        wszName = T2Locale::ms_pSingleton->GetString(0x178);
        break;
    case 1:
        wszName = T2Locale::ms_pSingleton->GetString(0x179);
        break;
    case 2:
        wszName = T2Locale::ms_pSingleton->GetString(0x17A);
        break;
    case 3:
        wszName = T2Locale::ms_pSingleton->GetString(0x17B);
        break;
    }
    return wszName;
}

// Another text of each player (texts 0x127 to 0x12A; L"" for another number).
const TWCHAR *Unk7F20A504(TINT a_iPlayer)
{
    const TWCHAR *wszText = (const TWCHAR *)L"";
    switch (a_iPlayer) {
    case 0:
        wszText = T2Locale::ms_pSingleton->GetString(0x127);
        break;
    case 1:
        wszText = T2Locale::ms_pSingleton->GetString(0x128);
        break;
    case 2:
        wszText = T2Locale::ms_pSingleton->GetString(0x129);
        break;
    case 3:
        wszText = T2Locale::ms_pSingleton->GetString(0x12A);
        break;
    }
    return wszText;
}

// The camera HUD element at a player's 0x310 (class in game/ACamera.h, which
// this unit cannot include): its energy and second bars.
TINT Unk7F01D5C8(TINT a_pHud) __asm__("Unk7F01D5C8__12TUnk7F01D234");
// The camera HUD element at the player's 0x310 (class in game/ACamera.h, which
// this unit cannot include): flashes it.
void Unk7F01D4EC(TINT a_pHud) __asm__("Unk7F01D4EC__12TUnk7F01D234");
void Unk7F01D518(TINT a_pHud, TINT a_iFlag) __asm__("Unk7F01D518__12TUnk7F01D234i");
TINT Unk7F01D5D4(TINT a_pHud) __asm__("Unk7F01D5D4__12TUnk7F01D234");

// Starts or stops each player's energy bar flashing (below huddata block 0's
// 0x218 share of the maximum, or dead), and every 0x224 seconds flashes the
// bars that are on.
void TUnk80195DE0::Update(TFLOAT a_fDeltaTime)
{
    TUnk7F20E260 *pPicture;
    if (TUnk80195D14::IsSingletonCreated()) {
        for (TINT i = 0; i <= 3; i++) {
            APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(i);
            if (pPlayer->m_iUnk310) {
                TUnk7F20CD9C *pBar = (TUnk7F20CD9C *)Unk7F01D5C8(pPlayer->m_iUnk310);
                pPicture = pBar->m_pUnkB4;
                if (!((TFLOAT)pPlayer->m_iUnk180 >= (TFLOAT)pPlayer->m_iUnk17C * TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk218)) {
                    if (pPicture->m_iUnk4C == 0) {
                        m_aiUnk30[i] = 1;
                        pBar->Unk7F20D6DC(1);
                    }
                } else {
                    m_aiUnk30[i] = 0;
                    pBar->Unk7F20D6DC(0);
                    pBar->Unk7F20D260(0);
                }
                if (pPlayer->Unk7F084688() == 1) {
                    pBar->Unk7F20D260(1);
                    m_aiUnk30[i] = 0;
                }
            }
        }
        if (!(m_fUnk2C <= 0.0f)) {
            m_fUnk2C -= a_fDeltaTime;
        } else {
            m_fUnk2C = TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk224;
            for (TINT i = 0; i <= 3; i++) {
                APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(i);
                if (pPlayer->m_iUnk310) {
                    pPicture = ((TUnk7F20CD9C *)Unk7F01D5C8(pPlayer->m_iUnk310))->m_pUnkB4;
                    TUnk7F20E260 *pPicture2 = ((TUnk7F20CD9C *)Unk7F01D5D4(pPlayer->m_iUnk310))->m_pUnkB8;
                    if (m_aiUnk30[i] == 1) {
                        pPicture->Unk7F20DC08(1, 0);
                        pPicture2->Unk7F20DC08(1, 0);
                    } else {
                        pPicture->Unk7F20DC08(0, 0);
                        pPicture2->Unk7F20DC08(0, 0);
                    }
                }
            }
        }
    }
}

// AFlyThroughState's class (its header defines classes this unit has too).
extern TClass g_oFlyThroughStateClass __asm__("_16AFlyThroughState.ms_oClass");

// TTRUE while a fly-through plays (the pushed state, else the current one).
TBOOL TUnk80195DE0::Unk7F20A7EC()
{
    TUnk7F0115C4 *pStates = TUnk7F0115C4::ms_pSingleton;
    if (pStates->m_pCurrentState) {
        if (pStates->m_pCurrentState->IsA(&g_oFlyThroughStateClass) == TTRUE)
            return TTRUE;
    } else if (pStates->GetCurrentState()->IsA(&g_oFlyThroughStateClass) == TTRUE) {
        return TTRUE;
    }
    return TFALSE;
}

// The three lookups are 7 instructions too long: the original copies the
// iterators differently (see docs/unit_notes.md).
TUnk7F2AECAC *TUnk80195DE0::Unk7F20992C(TINT a_iKey)
{
    TUnk80195DE0Icon oKey;
    oKey.m_iKey = a_iKey;
    TUnk80195DE0Table<TUnk80195DE0Icon>::Iterator itEnd = m_oUnk04.End();
    TUnk80195DE0Table<TUnk80195DE0Icon>::Iterator it = m_oUnk04.Find(oKey);
    if (it.Index() != itEnd.Index())
        return T2GUITextureSectionManager::GetTextureSection(it->m_szName);
    return TNULL;
}

TUnk7F2AECAC *TUnk80195DE0::Unk7F209A9C(TINT a_iKey)
{
    TUnk80195DE0Icon2 oKey;
    oKey.m_iKey = a_iKey;
    TUnk80195DE0Table<TUnk80195DE0Icon2>::Iterator itEnd = m_oUnk14.End();
    TUnk80195DE0Table<TUnk80195DE0Icon2>::Iterator it = m_oUnk14.Find(oKey);
    if (it.Index() != itEnd.Index())
        return T2GUITextureSectionManager::GetTextureSection(it->m_oNames.m_szName);
    return TNULL;
}

TUnk7F2AECAC *TUnk80195DE0::Unk7F209C0C(TINT a_iKey)
{
    TUnk80195DE0Icon2 oKey;
    oKey.m_iKey = a_iKey;
    TUnk80195DE0Table<TUnk80195DE0Icon2>::Iterator itEnd = m_oUnk14.End();
    TUnk80195DE0Table<TUnk80195DE0Icon2>::Iterator it = m_oUnk14.Find(oKey);
    if (it.Index() != itEnd.Index())
        return T2GUITextureSectionManager::GetTextureSection(it->m_oNames.m_szName2);
    return TNULL;
}

void TUnk80195DE0::Unk7F20A01C(TFLOAT a_fScale)
{
    m_pUnk24->m_oTransform.Scale(a_fScale, a_fScale);
}

void TUnk80195DE0::Unk7F20A088(TFLOAT a_fX, TFLOAT a_fY)
{
    m_pUnk24->m_oTransform.SetTranslation(a_fX, a_fY);
}

TUnk7F20DA24::TUnk7F20DA24()
{
    m_iUnk4C = 0;
    m_iUnk50 = 0;
    m_fUnk54 = 1.0f;
    m_uiUnk58 = 0xFF;
    m_uiUnk5C = 0xFF;
    m_uiUnk60 = -1;
    m_fUnk64 = 0.0f;
    m_fUnk68 = 0.0f;
    m_iUnk6C = 0;
    m_iUnk70 = 0;
    m_fUnk74 = 0.0f;
    m_iUnk78 = 0;
    m_fUnk7C = 0.0f;
    m_fUnk80 = 1.0f;
    m_fUnk84 = 0.0f;
    m_iUnk88 = 1;
    m_fUnk8C = 1.0f;
    m_iUnk90 = 1;
    m_iUnk94 = 0;
    m_iUnk98 = 0;
    m_fUnk9C = 1.0f;
    m_fUnkA0 = 1.0f;
    m_fUnkA4 = 1.0f;
    m_fUnkA8 = 0.0f;
    m_fUnkAC = 1.0f;
    m_pUnkB0 = TNULL;
}

TUnk7F20DA24::~TUnk7F20DA24()
{
}

void TUnk7F20DA24::Tick(TFLOAT a_fDeltaTime)
{
    TUnkGUIElement::Tick(a_fDeltaTime);
    if (m_iUnk4C == 1) {
        if (m_iUnk6C == 1) {
            if (!(m_fUnk64 >= m_fUnk68))
                m_fUnk64 += a_fDeltaTime;
            else
                m_iUnk6C = 0;
        } else {
            Unk7F20DCDC(a_fDeltaTime);
        }
    }
    if (m_fUnk7C < 0.0f || (m_fUnk7C -= a_fDeltaTime, !(m_fUnk7C >= 0.0f))) {
        if (m_iUnk78 == 1)
            Unk17(a_fDeltaTime);
    }
    if (m_iUnk94 == 1)
        Unk7F20E028(a_fDeltaTime);
}

void TUnk7F20DA24::Unk7F20DC08(TINT a_iActive, TINT a_iLoop)
{
    TINT iLoop = 0;
    m_iUnk4C = a_iActive;
    m_uiUnk58 = m_uiUnk5C;
    if (a_iLoop != 0 && a_iActive != 0)
        iLoop = 1;
    m_iUnk50 = iLoop;
    if (a_iActive == 0) {
        m_iUnk6C = a_iActive;
        Unk13();
    }
}

void TUnk7F20DA24::Unk7F20DC74(TINT a_iActive, TUINT32 a_uiColour, TINT a_iLoop)
{
    m_uiUnk58 = a_uiColour;
    TINT iLoop = 0;
    m_iUnk4C = a_iActive;
    if (a_iLoop != 0 && a_iActive != 0)
        iLoop = 1;
    m_iUnk50 = iLoop;
    if (a_iActive == 0) {
        m_iUnk6C = a_iActive;
        Unk13();
    }
}

void TUnk7F20DA24::Unk7F20DCDC(TFLOAT a_fDeltaTime)
{
    TUINT32 uiColour;
    TINT iDone = Unk7F20A09C(Unk12(), m_uiUnk58, &uiColour, m_iUnk70, a_fDeltaTime * m_fUnk54);
    Unk11(uiColour);
    if (iDone == 1) {
        if (Unk7F20A424(m_uiUnk60, m_uiUnk58, m_iUnk70) != 1) {
            TINT iSame = Unk7F20A424(uiColour, m_uiUnk58, m_iUnk70);
            if (iSame == 1) {
                m_iUnk6C = iSame;
                m_fUnk64 = 0.0f;
                m_uiUnk58 = m_uiUnk60;
                return;
            }
        }
        if (m_iUnk50 == 0) {
            m_iUnk4C = m_iUnk50;
            Unk13();
        }
        m_uiUnk58 = m_uiUnk5C;
    }
}

void TUnk7F20DA24::Unk11(TUINT32 a_uiColour)
{
    m_iUnk3C = a_uiColour;
}

TUINT32 TUnk7F20DA24::Unk12()
{
    return Unk12();
}

void TUnk7F20DA24::Unk13()
{
    if (m_pUnkB0)
        m_pUnkB0->Unk13();
}

void TUnk7F20DA24::Unk14(TINT a_iRunning, TINT a_iInstant, TINT a_iDown)
{
    m_iUnk78 = a_iRunning;
    m_iUnk88 = a_iDown;
    if (a_iInstant == 0) {
        m_fUnk7C = m_fUnk84;
        return;
    }
    m_fUnk7C = 0.0f;
}

void TUnk7F20DA24::Unk7F20DE58()
{
    Unk15(1.0f);
}

void TUnk7F20DA24::Unk17(TFLOAT a_fDeltaTime)
{
    TINT iRunning = 0;
    TFLOAT fAlpha = 0.0f;
    if (m_iUnk88 == 1)
        fAlpha = Unk16() - a_fDeltaTime * m_fUnk80;
    else
        fAlpha = a_fDeltaTime * m_fUnk80 + Unk16();
    TMath::Clip(fAlpha, 0.0f, 1.0f);
    if (m_iUnk88 == 1) {
        if (!(fAlpha < m_fUnk74)) {
            Unk15(fAlpha);
            if (!(fAlpha < m_fUnk74) && fAlpha != 0.0f)
                iRunning = 1;
        }
    } else if (!(fAlpha > m_fUnk74)) {
        Unk15(fAlpha);
        if (!(fAlpha > m_fUnk74) && fAlpha != 1.0f)
            iRunning = 1;
    }
    m_iUnk78 = iRunning;
}

void TUnk7F20DA24::Unk15(TFLOAT a_fAlpha)
{
    SetAlpha(a_fAlpha);
}

TFLOAT TUnk7F20DA24::Unk16()
{
    return GetAlpha();
}

void TUnk7F20DA24::Unk7F20E028(TFLOAT a_fDeltaTime)
{
    if (m_iUnk90 == 1)
        m_fUnk8C = a_fDeltaTime * m_fUnkA0 + m_fUnk8C;
    else
        m_fUnk8C = m_fUnk8C - a_fDeltaTime * m_fUnkA0;
    if (m_iUnk98 == 1 && m_iUnk90 == 0 && !(m_fUnk8C > m_fUnk9C)) {
        Unk7F20E10C();
        return;
    }
    if (!(m_fUnk8C <= m_fUnkA4))
        m_iUnk90 = 0;
    if (!(m_fUnk8C >= m_fUnkA8))
        m_iUnk90 = 1;
    TMath::Clip(m_fUnk8C, m_fUnkA8, m_fUnkA4);
    Unk7F20E14C(m_fUnk8C);
}

void TUnk7F20DA24::Unk7F20E1F0(TFLOAT a_fA, TFLOAT a_fB, TFLOAT a_fC)
{
    m_fUnk9C = a_fA;
    m_fUnkA8 = a_fB;
    m_fUnkA4 = a_fC;
}

void TUnk7F20DA24::Unk7F20E200(TINT a_iUnk)
{
    m_iUnk94 = a_iUnk;
    if (a_iUnk == 0)
        Unk7F20E10C();
}

void TUnk7F20DA24::Unk7F20E10C()
{
    m_iUnk94 = 0;
    m_iUnk90 = 1;
    m_fUnk8C = m_fUnkAC;
    Unk7F20E14C(m_fUnkAC);
}

void TUnk7F20DA24::Unk7F20E14C(TFLOAT a_fScale)
{
    TFLOAT *pfTransform = &m_oTransform.m_aVectors[0].x;
    TFLOAT fX = pfTransform[4];
    TFLOAT fY = pfTransform[5];
    m_oTransform.m_aVectors[0].x = 1.0f;
    pfTransform[1] = 0.0f;
    m_oTransform.m_aVectors[1].y = 1.0f;
    m_oTransform.m_aVectors[1].x = 0.0f;
    m_oTransform.m_aVectors[2].x = 0.0f;
    m_oTransform.m_aVectors[2].y = 0.0f;
    pfTransform[4] = fX;
    pfTransform[5] = fY;
    T2GUITransform oScale;
    oScale.m_aVectors[0].x = a_fScale;
    oScale.m_aVectors[0].y = 0.0f;
    oScale.m_aVectors[1].x = 0.0f;
    oScale.m_aVectors[1].y = a_fScale;
    oScale.m_aVectors[2].x = 0.0f;
    oScale.m_aVectors[2].y = 0.0f;
    ((T2GUITransform *)pfTransform)->PreMultiply(oScale);
}

// ---- TUnk7F20E260: an animated picture ----

TUnk7F20E260::TUnk7F20E260()
{
}

TUnk7F20E260::~TUnk7F20E260()
{
}

void TUnk7F20E260::Tick(TFLOAT a_fDeltaTime)
{
    TUnk7F20DA24::Tick(a_fDeltaTime);
    m_oPicture.TUnkGUIElement::Tick(a_fDeltaTime);
}

void TUnk7F20E260::Unk7F20E338(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_oPicture.Unk7F2AE640(a_fWidth, a_fHeight);
}

void TUnk7F20E260::Unk7F20E35C(TUnk7F2AECAC *a_pMaterial)
{
    m_oPicture.Unk7F2AE710(a_pMaterial);
}

void TUnk7F20E260::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_oPicture.Unk7F2AC9C4(a_rfWidth, a_rfHeight);
}

void TUnk7F20E260::SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_oPicture.Unk7F2AC9D8(a_fWidth, a_fHeight);
    Unk7F2AC9D8(a_fWidth, a_fHeight);
}

void TUnk7F20E260::Render()
{
    m_oPicture.Render();
    TUnkGUIElement::Render();
}

void TUnk7F20E260::Unk11(TUINT32 a_uiColour)
{
    m_oPicture.m_iUnk3C = a_uiColour;
    TUnk7F20DA24::Unk11(a_uiColour);
}

TUINT32 TUnk7F20E260::Unk12()
{
    return m_oPicture.m_iUnk3C;
}

void TUnk7F20E260::Unk15(TFLOAT a_fAlpha)
{
    m_oPicture.SetAlpha(a_fAlpha);
}

TFLOAT TUnk7F20E260::Unk16()
{
    return m_oPicture.GetAlpha();
}

// ---- TUnk7F20E4B0: an animated text ----

TUnk7F20E4B0::TUnk7F20E4B0()
{
}

TUnk7F20E4B0::~TUnk7F20E4B0()
{
}

void TUnk7F20E4B0::Unk7F20E544(TINT a_iFont, const TWCHAR *a_wszText, TFLOAT a_fScale)
{
    m_iFont = a_iFont;
    TUnk7F2AE940 *pText = &m_oText;
    Unk7F2AE9D0(pText, (void *)m_iFont, a_fScale);
    pText->m_pUnk4C = (void *)a_wszText;
    pText->m_iUnk5C = 1;
}

void TUnk7F20E4B0::Render()
{
    m_oText.Unk7F2AEAB8(TNULL);
    TUnkGUIElement::Render();
}

void TUnk7F20E4B0::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_oText.TUnk7F2AE940::GetDimensions(a_rfWidth, a_rfHeight);
}

void TUnk7F20E4B0::Unk11(TUINT32 a_uiColour)
{
    m_oText.m_iUnk3C = a_uiColour;
    TUnk7F20DA24::Unk11(a_uiColour);
}

TUINT32 TUnk7F20E4B0::Unk12()
{
    return m_oText.m_iUnk3C;
}

void TUnk7F20E4B0::Unk15(TFLOAT a_fAlpha)
{
    m_oText.SetAlpha(a_fAlpha);
}

TFLOAT TUnk7F20E4B0::Unk16()
{
    return m_oText.GetAlpha();
}

// ---- TUnk7F203F38: a HUD icon made of two animated pictures ----

// ---- TUnk7F203F38: the constructor ----

TUnk7F203F38::TUnk7F203F38(TINT a_iUnk, const TCHAR *a_szName)
{
    TFLOAT fScale = 255.0f;
    m_iUnkB4 = a_iUnk;
    m_pUnkB8 = TNULL;
    m_pUnkBC = TNULL;
    m_uiUnkC0 = 0xFF;
    m_pUnkC4 = TNULL;
    m_pUnkC8 = TNULL;
    TUnk8019565C00 *pBlock = TUnk8019565C::ms_pSingleton->m_pUnk00;
    TUnk7F2AECAC *pEntry = Unk7F2AECAC(a_szName);

    m_pUnkB8 = new TUnk7F20E260();
    m_pUnkB8->Unk7F20E338((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkB8->m_iUnk30 = m_pUnkB8->m_iUnk2C = 0;
    m_pUnkB8->Unk7F20E35C(pEntry);
    m_pUnkB8->m_uiFlags |= 1;
    m_pUnkB8->m_fUnk84 = pBlock->m_fUnkB0;
    m_pUnkB8->m_fUnk80 = pBlock->m_fUnkB4;
    TUINT32 uiColour = (TINT)(pBlock->m_fUnkC0 * fScale) << 24 | (TINT)(pBlock->m_fUnkC4 * fScale) << 16 | (TINT)(pBlock->m_fUnkC8 * fScale) << 8 | 0xFF;
    m_pUnkB8->m_uiUnk5C = uiColour;
    m_pUnkB8->m_uiUnk58 = uiColour;
    m_pUnkB8->m_uiUnk60 = 0xFF;
    m_pUnkB8->m_fUnk54 = pBlock->m_fUnkD0;
    m_pUnkB8->m_fUnk68 = pBlock->m_fUnkCC;
    m_pUnkB8->m_pUnkB0 = this;

    m_pUnkBC = new TUnk7F20E260();
    m_pUnkBC->Unk7F20E338((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkBC->m_iUnk30 = m_pUnkBC->m_iUnk2C = 0;
    m_pUnkBC->Unk7F20E35C(pEntry);
    m_pUnkBC->m_uiFlags |= 1;
    m_pUnkBC->m_fUnk84 = pBlock->m_fUnkB0;
    m_pUnkBC->m_fUnk80 = pBlock->m_fUnkB4;
    uiColour = (TINT)(pBlock->m_fUnkC0 * fScale) << 24 | (TINT)(pBlock->m_fUnkC4 * fScale) << 16 | (TINT)(pBlock->m_fUnkC8 * fScale) << 8 | 0xFF;
    m_pUnkBC->m_uiUnk5C = uiColour;
    m_pUnkBC->m_uiUnk58 = uiColour;
    m_pUnkBC->m_fUnk54 = pBlock->m_fUnkD0;
    m_pUnkBC->m_fUnk68 = pBlock->m_fUnkCC;

    m_pUnkC4 = new TUnk7F2AE5C0();
    m_pUnkC4->Unk7F2AE640((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkC4->m_iUnk30 = m_pUnkC4->m_iUnk2C = 0;
    m_pUnkC4->Unk7F2AE710(pEntry);
    m_pUnkC4->m_uiFlags &= ~1;
    TFLOAT fW, fH;
    m_pUnkBC->GetDimensions(fW, fH);

    m_pUnkC8 = new TUnk7F2AE5C0();
    m_pUnkC8->Unk7F2AE640(fW, fH);
    m_pUnkC8->m_iUnk3C = 0;
    m_pUnkC8->m_iUnk30 = m_pUnkC8->m_iUnk2C = 4;
    m_pUnkC8->m_uiFlags |= 1;
    m_pUnkC8->AddChildTail(m_pUnkC4);
    m_pUnkC8->AddChildTail(m_pUnkB8);
    AddChildTail(m_pUnkC8);
    m_pUnkC8->GetDimensions(fW, fH);
    Unk7F2AC9D8(fW * pBlock->m_fUnk74, fH);
    m_uiFlags |= 1;
}


TUnk7F203F38::~TUnk7F203F38()
{
    if (m_pUnkB8) {
        m_pUnkB8->RemoveFromParent();
        if (m_pUnkB8)
            delete m_pUnkB8;
        m_pUnkB8 = TNULL;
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
    if (m_pUnkC8) {
        m_pUnkC8->RemoveFromParent();
        if (m_pUnkC8)
            delete m_pUnkC8;
        m_pUnkC8 = TNULL;
    }
}

void TUnk7F203F38::Unk7F204528(TUINT32 a_uiColour)
{
    if (m_pUnkB8) {
        m_uiUnkC0 = a_uiColour;
        m_pUnkB8->m_oPicture.m_iUnk3C = a_uiColour;
        m_pUnkB8->m_uiUnk60 = a_uiColour;
    }
}

void TUnk7F203F38::Unk7F204548(TUINT32 a_uiColour)
{
    if (m_pUnkBC) {
        m_pUnkBC->m_oPicture.m_iUnk3C = a_uiColour;
        m_pUnkBC->m_uiUnk60 = a_uiColour;
    }
}

void TUnk7F203F38::Unk7F204564(TINT a_iUnk, TFLOAT a_fUnk)
{
    TVector2 vA0, vA1, vA2, vA3;
    TVector2 vB0, vB1, vB2, vB3;
    TVector2 vC0, vC1, vC2, vC3;
    m_pUnkB8->m_oPicture.Unk7F2AE748(&vA0, &vA1, &vA2, &vA3);
    m_pUnkBC->m_oPicture.Unk7F2AE748(&vB0, &vB1, &vB2, &vB3);
    m_pUnkC4->Unk7F2AE748(&vC0, &vC1, &vC2, &vC3);
    TVector2 vStep1 = (vC2 - vC1) * a_fUnk;
    TVector2 vStep2 = (vC2 - vC1) * (1.0f - a_fUnk);
    TFLOAT fW, fH;
    m_pUnkC4->GetDimensions(fW, fH);
    T2GUITransform *pTrans = &m_pUnkC4->m_oTransform;
    TFLOAT fX = pTrans->m_aVectors[2].x;
    TFLOAT fY = pTrans->m_aVectors[2].y;
    if (a_iUnk == 1) {
        vA0 = vA3 - vStep1;
        vA1 = vA2 - vStep1;
        vB3 = vB0 + vStep2;
        vB2 = vB1 + vStep2;
    } else {
        vA3 = vA0 + vStep1;
        vA2 = vA1 + vStep1;
        vB0 = vB3 - vStep2;
        vB1 = vB2 - vStep2;
    }
    m_pUnkB8->m_oPicture.Unk7F2AE6CC(&vA0, &vA1, &vA2, &vA3);
    m_pUnkBC->m_oPicture.Unk7F2AE6CC(&vB0, &vB1, &vB2, &vB3);
    TFLOAT fB = fH * a_fUnk;
    TFLOAT fA = fH * (1.0f - a_fUnk);
    if (a_iUnk == 1) {
        TFLOAT fW1, fH1;
        m_pUnkB8->GetDimensions(fW1, fH1);
        m_pUnkB8->m_oTransform.SetTranslation(fX, fY + fH - fB);
    } else {
        TFLOAT fW1, fH1;
        m_pUnkBC->GetDimensions(fW1, fH1);
        m_pUnkBC->m_oTransform.SetTranslation(fX, fY + fH - fA);
    }
    TUnkGUIElement *pA = &m_pUnkB8->m_oPicture;
    pA->SetDimensions(fW, fB);
    TUnkGUIElement *pB = &m_pUnkBC->m_oPicture;
    pB->SetDimensions(fW, fA);
}

void TUnk7F203F38::Unk7F2049D8(TINT a_iRunning)
{
    m_pUnkB8->Unk14(a_iRunning, 0, 1);
    m_pUnkBC->Unk14(a_iRunning, 0, 1);
}

void TUnk7F203F38::Unk7F204A50(TFLOAT a_fUnk)
{
    if (m_pUnkB8)
        m_pUnkB8->m_fUnk74 = a_fUnk;
}

void TUnk7F203F38::Unk7F204A64(TFLOAT a_fUnk)
{
    if (m_pUnkBC)
        m_pUnkBC->m_fUnk74 = a_fUnk;
}

void TUnk7F203F38::Unk7F204A78()
{
    if (m_pUnkB8 && m_pUnkBC) {
        m_pUnkB8->Unk7F20DE58();
        m_pUnkBC->Unk7F20DE58();
    }
}

void TUnk7F203F38::Tick(TFLOAT a_fDeltaTime)
{
    TUnk7F20DA24::Tick(a_fDeltaTime);
}

void TUnk7F203F38::Unk13()
{
    if (m_pUnkB8) {
        m_pUnkB8->m_oPicture.m_iUnk3C = m_uiUnkC0;
        m_pUnkB8->Unk15(m_pUnkBC->Unk16());
    }
}

void TUnk7F203F38::Unk18(TINT a_iActive)
{
    if (m_pUnkB8->m_iUnk4C == 0)
        m_pUnkB8->Unk7F20DC08(a_iActive, 1);
    if (m_pUnkBC->m_iUnk4C == 0)
        m_pUnkBC->Unk7F20DC08(a_iActive, 1);
    if (a_iActive == 0) {
        m_pUnkB8->Unk7F20DC08(0, 0);
        m_pUnkBC->Unk7F20DC08(0, 0);
    }
}

// ---- TUnk7F204B5C: an animated picture from a material ----

TUnk7F204B5C::TUnk7F204B5C(const TCHAR *a_szName)
{
    TUnk7F2AECAC *pEntry = Unk7F2AECAC(a_szName);
    Unk7F20E338((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_iUnk2C = 0;
    m_iUnk30 = 4;
    Unk7F20E35C(pEntry);
    m_uiFlags &= ~1;
}

TUnk7F204B5C::~TUnk7F204B5C()
{
}

// ---- TUnk7F204C60: a character's health icon ----

TUnk7F204C60::TUnk7F204C60(ANTCharEntity *a_pOwner, const TCHAR *a_szName, TINT a_iIndex)
    : TUnk7F203F38((TINT)a_pOwner, a_szName)
{
    m_pOwner = a_pOwner;
    m_iIndex = a_iIndex;
}

TUnk7F204C60::~TUnk7F204C60()
{
}

// Sets the icon from the owner's health, and when the health drops below
// half shows the player's HUD warning once (again after it has risen).
void TUnk7F204C60::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pOwner) {
        Unk7F204564(m_iIndex, (TFLOAT)m_pOwner->m_iUnk180 / (TFLOAT)m_pOwner->m_iUnk17C);
        TBOOL bLow = (TFLOAT)m_pOwner->m_iUnk180 < (TFLOAT)m_pOwner->m_iUnk17C * 0.5f;
        if (m_iUnkD4 == 1) {
            if (bLow == 1) {
                Unk7F01D4EC(((APlayerEntity *)m_pOwner)->m_iUnk310);
                Unk7F01D518(((APlayerEntity *)m_pOwner)->m_iUnk310, 1);
                m_iUnkD4 = 0;
            }
        } else if (bLow == 0) {
            m_iUnkD4 = 1;
        }
        TUnk7F203F38::Tick(a_fDeltaTime);
    }
}

// ---- TUnk7F20A894: a HUD counter ----

// ---- TUnk7F20A894: the constructor ----

TUnk7F20A894::TUnk7F20A894()
{
    TFLOAT fZero = 0.0f;
    TFLOAT fScale = 255.0f;
    m_iUnk108 = -1;
    m_iUnkB4 = 0;
    m_pUnkB8 = TNULL;
    m_pUnkBC = TNULL;
    m_pUnkC0 = TNULL;
    m_fUnk104 = fZero;
    m_uiUnk10C = 0xFF;
    m_iUnk110 = 0;
    m_fUnk114 = fZero;
    TUnk8019565C00 *pBlock = TUnk8019565C::ms_pSingleton->m_pUnk00;
    m_iUnk108 = TUnk80195D0C::ms_pSingleton->Unk7F1C555C();
    Unk7F0124B0(m_awszUnkC4, 0x20, 0x5D, PPropertyValue(m_iUnk108));

    m_pUnkB8 = new TUnk7F20E4B0();
    TUnk801956C0 *pFont = TUnk801956C0::ms_pUnk801956C4;
    m_iUnkB4 = (TINT)pFont;
    m_pUnkB8->Unk7F20E544((TINT)pFont, TS16_LITERAL("\000\000\000"), pFont->GetWidth(m_awszUnkC4, 1.0f));
    m_pUnkB8->m_iUnk30 = m_pUnkB8->m_iUnk2C = 4;
    m_pUnkB8->m_uiFlags |= 1;
    TFLOAT fHudScale = pBlock->m_fUnk18C;
    T2GUITransform oTransform;
    oTransform.m_aVectors[0].Set(fHudScale, fZero);
    oTransform.m_aVectors[1].Set(fZero, fHudScale);
    oTransform.m_aVectors[2].Set(fZero, fZero);
    m_pUnkB8->m_oTransform.PreMultiply(oTransform);
    m_pUnkB8->m_fUnk84 = pBlock->m_fUnk174;
    m_pUnkB8->m_fUnk80 = pBlock->m_fUnk16C;
    m_pUnkB8->m_uiUnk58 = m_pUnkB8->m_uiUnk5C = (TINT)(pBlock->m_fUnk1A4 * fScale) << 24 | (TINT)(pBlock->m_fUnk1A8 * fScale) << 16 | (TINT)(pBlock->m_fUnk1AC * fScale) << 8 | 0xFF;
    m_pUnkB8->m_fUnk54 = pBlock->m_fUnk1B0;
    TFLOAT fUnusedW, fUnusedH;
    m_pUnkB8->GetDimensions(fUnusedW, fUnusedH);
    m_pUnkB8->Unk7F20E1F0(pBlock->m_fUnk1C0, pBlock->m_fUnk1BC, pBlock->m_fUnk1B8);
    m_pUnkB8->m_fUnkA0 = pBlock->m_fUnk1B4;
    m_pUnkB8->m_fUnkAC = pBlock->m_fUnk18C;
    m_pUnkB8->m_iUnk98 = 1;

    TUnk7F2AECAC *pEntry = Unk7F2AECAC("LivesBit");
    m_pUnkBC = new TUnk7F20E260();
    m_pUnkBC->Unk7F20E338((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkBC->m_iUnk30 = m_pUnkBC->m_iUnk2C = 4;
    m_pUnkBC->Unk7F20E35C(pEntry);
    m_pUnkBC->m_uiFlags |= 1;
    m_pUnkBC->m_fUnk84 = TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk174;
    m_pUnkBC->m_fUnk80 = TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk16C;
    TFLOAT fW, fH;
    m_pUnkBC->GetDimensions(fW, fH);
    Unk7F2AC9D8(fW, fH);

    m_pUnkC0 = new TUnk7F2AE5C0();
    m_pUnkC0->Unk7F2AE640(fW * pBlock->m_fUnk194, fH);
    m_pUnkC0->m_iUnk30 = m_pUnkC0->m_iUnk2C = 3;
    m_pUnkC0->m_iUnk3C = 0;
    m_pUnkC0->m_uiFlags |= 1;
    m_pUnkC0->AddChildTail(m_pUnkB8);
    AddChildTail(m_pUnkBC);
    AddChildTail(m_pUnkC0);
    m_pUnkB8->m_pUnkB0 = this;
}

TUnk7F20A894::~TUnk7F20A894()
{
    if (m_pUnkB8) {
        m_pUnkB8->RemoveFromParent();
        if (m_pUnkB8)
            delete m_pUnkB8;
        m_pUnkB8 = TNULL;
    }
    if (m_pUnkC0) {
        m_pUnkC0->RemoveFromParent();
        if (m_pUnkC0)
            delete m_pUnkC0;
        m_pUnkC0 = TNULL;
    }
    if (m_pUnkBC) {
        m_pUnkBC->RemoveFromParent();
        if (m_pUnkBC)
            delete m_pUnkBC;
        m_pUnkBC = TNULL;
    }
}

void TUnk7F20A894::Unk7F20AE74(TINT a_iRunning)
{
    m_pUnkBC->Unk14(a_iRunning, 0, 1);
    m_pUnkB8->Unk14(a_iRunning, 0, 1);
}

void TUnk7F20A894::Unk7F20AEEC()
{
    m_pUnkBC->Unk7F20DE58();
    m_pUnkB8->Unk7F20DE58();
}

void TUnk7F20A894::Unk7F20AF24(TFLOAT a_fUnk)
{
    m_pUnkBC->m_fUnk74 = a_fUnk;
    m_pUnkB8->m_fUnk74 = a_fUnk;
}

void TUnk7F20A894::Unk7F20AF38(TUINT32 a_uiColour)
{
    m_uiUnk10C = a_uiColour;
    m_pUnkB8->m_oText.m_iUnk3C = a_uiColour;
    m_pUnkB8->m_uiUnk60 = a_uiColour;
}

void TUnk7F20A894::Tick(TFLOAT a_fDeltaTime)
{
    if (TUnk80195D0C::IsSingletonCreated()) {
        if (m_iUnk110 == 1) {
            m_fUnk114 += a_fDeltaTime;
            if (!(m_fUnk114 <= TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk190))
                m_iUnk110 = 0;
        }
        TUnk7F20DA24::Tick(a_fDeltaTime);
        if (!(m_fUnk104 >= 0.25f)) {
            m_fUnk104 += a_fDeltaTime;
        } else {
            m_fUnk104 = 0.0f;
            Unk7F20AF50();
        }
    }
}

// Shows the lives count; it flashes when the count changed.
void TUnk7F20A894::Unk7F20AF50()
{
    TINT iLives = TUnk80195D0C::ms_pSingleton->Unk7F1C555C();
    if (m_iUnk108 != iLives) {
        m_iUnk110 = 1;
        m_pUnkB8->Unk7F20E200(1);
        m_pUnkB8->Unk7F20DC08(1, 0);
    }
    m_iUnk108 = iLives;
    if (iLives < 0)
        m_iUnk108 = 0;
    Unk7F0124B0(m_awszUnkC4, 0x20, 0x5D, PPropertyValue(m_iUnk108));
    m_pUnkB8->GetText()->SetText(m_awszUnkC4);
    m_pUnkB8->GetText()->SetLayoutWidth(((TUnk801956C0 *)m_iUnkB4)->GetWidth(m_awszUnkC4, 1.0f));
}

void TUnk7F20A894::Render()
{
    TUnkGUIElement::Render();
}

void TUnk7F20A894::Unk13()
{
    if (m_pUnkB8) {
        m_pUnkB8->Unk15(m_pUnkBC->Unk16());
        m_pUnkB8->m_oText.m_iUnk3C = m_uiUnk10C;
    }
}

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

void TUnk7F20B2E8::Unk7F20BBA8(TUINT32 a_uiColour)
{
    if (m_pUnkBC)
        m_pUnkBC->m_oPicture.m_iUnk3C = a_uiColour;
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

// ---- TUnk7F20BF94: the players' icon row ----

TUnk7F20BF94::TUnk7F20BF94(TFLOAT a_fSpacing)
    : m_fSpacing(a_fSpacing)
{
    TUnk8019565C38 *pScales = TUnk8019565C::ms_pSingleton->m_pUnk38;
    m_aEntries[0].m_iPlayer = 3;
    m_aEntries[0].m_fScale = pScales->m_fUnk10;
    m_aEntries[1].m_iPlayer = 1;
    m_aEntries[1].m_fScale = pScales->m_fUnk0C;
    m_aEntries[2].m_iPlayer = 0;
    m_aEntries[2].m_fScale = pScales->m_fUnk08;
    m_aEntries[3].m_iPlayer = 2;
    m_aEntries[3].m_fScale = pScales->m_fUnk14;
    Init();
}

TUnk7F20BF94::~TUnk7F20BF94()
{
    while (m_oIcons.Size() != 0) {
        if (m_oIcons.Back() != TNULL) {
            m_oIcons.Back()->RemoveFromParent();
            delete m_oIcons.Back();
            m_oIcons.Back() = TNULL;
        }
        m_oIcons.PopBack();
    }
}

void TUnk7F20BF94::Init()
{
    for (TINT i = 0; i < 4; i++) {
        TUnk7F20C4B8 *pIcon = new TUnk7F20C4B8(TUnk80195D14::ms_pSingleton->GetPlayer(m_aEntries[i].m_iPlayer),
                                               m_aEntries[i].m_fScale);
        pIcon->SetAttachment(5, 3);
        m_oIcons.PushBack(pIcon);
    }

    IconVector::Iterator itFirst = m_oIcons.Begin();
    TFLOAT fHeight = 0.0f;
    TFLOAT fWidth = fHeight;
    itFirst.Value()->SetAttachment(3, 3);
    IconVector::Iterator itIcon = m_oIcons.Begin();
    IconVector::Iterator itIconsEnd = m_oIcons.End();
    for (; itIcon != itIconsEnd; ++itIcon) {
        TFLOAT fIconWidth, fIconHeight;
        itIcon.Value()->GetDimensions(fIconWidth, fIconHeight);
        itIcon.Value()->SetDimensions(fIconWidth + m_fSpacing, fIconHeight);
        IconVector::Iterator itSaved = itIcon;
        IconVector::Iterator itNext = ++itIcon;
        itIcon = itSaved;
        if (itNext != itIconsEnd)
            itSaved.Value()->AddChildTail(itNext.Value());
        TFLOAT fNewWidth, fNewHeight;
        itIcon.Value()->GetDimensions(fNewWidth, fNewHeight);
        fWidth += fNewWidth;
        if (!(fNewHeight <= fHeight))
            fHeight = fNewHeight;
    }
    SetDimensions(fWidth, fHeight);
    AddChildTail(m_oIcons.Begin().Value());
    Show();
}

template <>
TINT TUnk7F20BF94::IconVector::Size() const
{
    return m_iNumElements;
}

template <>
TUnk7F20C4B8 *&TUnk7F20BF94::IconVector::Back()
{
    return m_aItems[m_iNumElements - 1];
}

template <>
void TUnk7F20BF94::IconVector::PopBack()
{
    m_iNumElements--;
    m_aItems[m_iNumElements] = TNULL;
}

template <>
void TUnk7F20BF94::IconVector::PushBack(TUnk7F20C4B8 *const &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}

template <>
TUnk7F20BF94::IconVector::Iterator TUnk7F20BF94::IconVector::Begin()
{
    return Iterator(0, this);
}

template <>
TUnk7F20BF94::IconVector::Iterator TUnk7F20BF94::IconVector::End()
{
    return Iterator(m_iNumElements, this);
}

// ---- TUnk7F20C4B8: a player's HUD icon ----

TUnk7F20C4B8::TUnk7F20C4B8(APlayerEntity *a_pPlayer, TFLOAT a_fScale)
    : m_pFont(TNULL), m_pUnkB8(TNULL), m_pUnkBC(TNULL), m_pUnkC0(TNULL), m_pUnkC4(TNULL), m_pUnkC8(TNULL),
      m_iUnkCC(0), m_pPlayer(a_pPlayer), m_iUnkD4(4)
{
    TUnk8019565C38 *pBlock = TUnk8019565C::ms_pSingleton->m_pUnk38;
    m_pFont = TUnk801956C0::ms_pUnk801956C4;
    Unk7F20CD20(a_pPlayer);
    Unk7F0124B0(m_awszUnkD8, 0x20, 0x5D, PPropertyValue(m_iUnkCC));
    TUINT32 uiColour = (TINT)(pBlock->m_fNameR * 255.0f) << 24 | (TINT)(pBlock->m_fNameG * 255.0f) << 16 |
                       (TINT)(pBlock->m_fNameB * 255.0f) << 8 | 0xFF;

    m_pUnkB8 = new TUnk7F20E4B0();
    m_pUnkB8->Unk7F20E544((TINT)m_pFont, m_awszUnkD8, m_pFont->GetWidth(m_awszUnkD8, 1.0f));
    m_pUnkB8->m_iUnk30 = m_pUnkB8->m_iUnk2C = 8;
    m_pUnkB8->m_uiFlags |= 1;
    m_pUnkB8->m_oTransform.Scale(pBlock->m_fNameScale, pBlock->m_fNameScale);
    m_pUnkB8->m_oText.m_iUnk3C = uiColour;
    m_pUnkB8->m_oText.SetFixedSize(1, pBlock->m_fNameWidth, m_pFont->GetLineHeight());
    m_pUnkB8->SetDimensions(pBlock->m_fNameWidth, m_pFont->GetLineHeight());
    m_pUnkB8->m_oText.SetUnk58(0);

    TUnk7F2AECAC *pEntry = TUnk80195DE0::ms_pSingleton->Unk7F209A9C(a_pPlayer->m_pUnk318);
    m_pUnkBC = new TUnk7F20E260();
    m_pUnkBC->Unk7F20E338((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkBC->m_iUnk30 = 7;
    m_pUnkBC->m_iUnk2C = 4;
    m_pUnkBC->Unk7F20E35C(pEntry);
    m_pUnkBC->m_uiFlags |= 1;
    m_pUnkBC->Unk7F2AC944(pBlock->m_fUnk48, pBlock->m_fUnk44, 0.0f);
    m_pUnkBC->m_oTransform.Scale(a_fScale, a_fScale);

    m_pUnkC0 = new TUnk7F20E260();
    m_pUnkC0->Unk7F20E338((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkC0->SetAttachment(4, 7);
    m_pUnkC0->Unk7F20E35C(pEntry);
    m_pUnkC0->m_uiFlags |= 1;
    m_pUnkC0->Unk7F2AC944(pBlock->m_fUnk48 - pBlock->m_fUnk50, pBlock->m_fUnk44 + pBlock->m_fUnk54, 0.0f);
    m_pUnkC0->m_oTransform.Scale(a_fScale, a_fScale);
    m_pUnkC0->m_oPicture.m_iUnk3C = 0xFF;

    TUnk7F2AECAC *pArrow = Unk7F2AECAC("SelectArrow");
    m_pUnkC4 = new TUnk7F20E260();
    m_pUnkC4->Unk7F20E338((TFLOAT)(pArrow->m_iUnk10 - pArrow->m_iUnk08), (TFLOAT)(pArrow->m_iUnk14 - pArrow->m_iUnk0C));
    m_pUnkC4->m_iUnk30 = m_pUnkC4->m_iUnk2C = 7;
    m_pUnkC4->Unk7F20E35C(pArrow);
    m_pUnkC4->m_uiFlags |= 1;
    m_pUnkC4->m_oTransform.Scale(pBlock->m_fArrowScale, pBlock->m_fArrowScale);
    TFLOAT fWidth, fHeight;
    m_pUnkC4->GetDimensions(fWidth, fHeight);

    m_pUnkC8 = new TUnk7F2AE5C0();
    m_pUnkC8->Unk7F2AE640(fWidth, fHeight);
    m_pUnkC8->m_iUnk30 = m_pUnkC8->m_iUnk2C = 6;
    m_pUnkC8->m_uiFlags |= 1;
    m_pUnkC8->m_iUnk3C = 0;
    SetDimensions(pBlock->m_fWidth, pBlock->m_fHeight);
    m_pUnkC8->AddChildTail(m_pUnkC4);
    m_pUnkC8->AddChildTail(m_pUnkC0);
    m_pUnkC8->AddChildTail(m_pUnkBC);
    AddChildTail(m_pUnkC8);
    AddChildTail(m_pUnkB8);
}


TUnk7F20C4B8::~TUnk7F20C4B8()
{
    if (m_pUnkC0) {
        m_pUnkC0->RemoveFromParent();
        if (m_pUnkC0)
            delete m_pUnkC0;
        m_pUnkC0 = TNULL;
    }
    if (m_pUnkBC) {
        m_pUnkBC->RemoveFromParent();
        if (m_pUnkBC)
            delete m_pUnkBC;
        m_pUnkBC = TNULL;
    }
    if (m_pUnkC4) {
        m_pUnkC4->RemoveFromParent();
        if (m_pUnkC4)
            delete m_pUnkC4;
        m_pUnkC4 = TNULL;
    }
    if (m_pUnkC8) {
        m_pUnkC8->RemoveFromParent();
        if (m_pUnkC8)
            delete m_pUnkC8;
        m_pUnkC8 = TNULL;
    }
    if (m_pUnkB8) {
        m_pUnkB8->RemoveFromParent();
        if (m_pUnkB8)
            delete m_pUnkB8;
        m_pUnkB8 = TNULL;
    }
}

void TUnk7F20C4B8::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pPlayer) {
        TINT iController = m_pPlayer->m_iUnk314;
        if (iController != 4) {
            if (m_iUnkD4 != iController) {
                Unk7F20CD88(TUnk80195D14::ms_pSingleton->Unk7F1C7440(iController));
                m_pUnkC4->m_uiFlags |= 1;
            }
        } else if (m_pUnkC4->IsVisible() == TTRUE) {
            m_pUnkC4->m_uiFlags &= ~1;
        }
        m_iUnkD4 = iController;
    }
    TUnk7F20DA24::Tick(a_fDeltaTime);
}

void TUnk7F20C4B8::Unk7F20CD20(APlayerEntity *a_pPlayer)
{
    if (TUnk80195D1C::IsSingletonCreated() == TTRUE) {
        if (a_pPlayer->m_iUnk314 != 4)
            m_iUnkCC = TUnk80195D1C::ms_pSingleton->Unk7F1C77F8(a_pPlayer->m_iUnk314);
        else
            m_iUnkCC = 0;
    }
}

void TUnk7F20C4B8::Unk7F20CD88(TUINT32 a_uiColour)
{
    if (m_pUnkC4)
        m_pUnkC4->m_oPicture.m_iUnk3C = a_uiColour;
}

// ---- TUnk7F20B0CC: another character's icon ----

TUnk7F20B0CC::TUnk7F20B0CC(ANTCharEntity *a_pOwner, const TCHAR *a_szName, TINT a_iIndex)
    : TUnk7F203F38((TINT)a_pOwner, a_szName)
{
    m_pOwner = (APlayerEntity *)a_pOwner;
    m_iIndex = a_iIndex;
}


void TUnk7F20B0CC::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pOwner) {
        Unk7F204564(m_iIndex, (TFLOAT)m_pOwner->m_iUnk2E4 / (TFLOAT)m_pOwner->m_iUnk2E0);
        TFLOAT fEnergy = (TFLOAT)m_pOwner->m_iUnk2E4;
        TFLOAT fMax = (TFLOAT)m_pOwner->m_iUnk2E0;
        TBOOL bBelowHalf = fEnergy < fMax * 0.5f;
        TBOOL bBelowQuarter = fEnergy < fMax * 0.25f;
        if (m_iUnkD8 == 1) {
            if (bBelowHalf == TTRUE) {
                Unk7F01D4EC(m_pOwner->m_iUnk310);
                Unk7F01D518(m_pOwner->m_iUnk310, 1);
                m_iUnkD8 = 0;
            }
        } else if (bBelowHalf == TFALSE) {
            m_iUnkD8 = 1;
        }
        if (m_iUnkD4 == 1) {
            if (bBelowQuarter == TTRUE) {
                Unk7F01D4EC(m_pOwner->m_iUnk310);
                Unk7F01D518(m_pOwner->m_iUnk310, 1);
                m_iUnkD4 = 0;
            }
        } else if (bBelowQuarter == TFALSE) {
            m_iUnkD4 = 1;
        }
        TUnk7F203F38::Tick(a_fDeltaTime);
    }
}

TUnk7F20B0CC::~TUnk7F20B0CC()
{
}

// ---- TUnk7F20CD9C: a HUD icon of two animated pictures ----

TUnk7F20CD9C::~TUnk7F20CD9C()
{
    if (m_pUnkB4) {
        m_pUnkB4->RemoveFromParent();
        if (m_pUnkB4)
            delete m_pUnkB4;
        m_pUnkB4 = TNULL;
    }
    if (m_pUnkB8) {
        m_pUnkB8->RemoveFromParent();
        if (m_pUnkB8)
            delete m_pUnkB8;
        m_pUnkB8 = TNULL;
    }
}

// The weapon icon's owner: its weapon at 0x174 and its character at 0x318.
class TUnk7F20CD9COwner {
public:
    TUINT8 m_aUnk00[0x174];
    TINT m_iUnk174;
    TUINT8 m_aUnk178[0x318 - 0x178];
    TINT m_iUnk318;
};

void TUnk7F20CD9C::Tick(TFLOAT a_fDeltaTime)
{
    if (!m_pUnkBC)
        TUnk7F20DA24::Tick(a_fDeltaTime);
    if (m_iUnkC0 == ((TUnk7F20CD9COwner *)m_pUnkBC)->m_iUnk174) {
        if (m_iUnkC8 == 0)
            m_fUnkC4 += a_fDeltaTime;
    } else {
        Unk7F20D40C();
    }
    if (m_iUnkC8 == 0)
        Unk7F20D374();
    TUnk7F20DA24::Tick(a_fDeltaTime);
}

void TUnk7F20CD9C::Unk7F20D260(TINT a_iMode)
{
    TUnk8019565C00 *pBlock = TUnk8019565C::ms_pSingleton->m_pUnk00;
    if (a_iMode == 1)
        m_pUnkB4->m_oPicture.m_iUnk3C = (TINT)(pBlock->m_fUnkFC * 255.0f) << 24 | (TINT)(pBlock->m_fUnk100 * 255.0f) << 16 |
                                        (TINT)(pBlock->m_fUnk104 * 255.0f) << 8 | (TINT)(m_pUnkB8->Unk16() * 255.0f);
    else {
        TINT iWhite = 0xFF;
        m_pUnkB4->m_oPicture.m_iUnk3C = iWhite << 24 | iWhite << 16 | iWhite << 8 | (TINT)(m_pUnkB4->Unk16() * 255.0f);
    }
}

void TUnk7F20CD9C::Unk7F20D374()
{
    if (!(m_fUnkC4 < TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnkAC)) {
        Unk7F20D4DC(1);
        Unk7F20D508(0);
    }
}

void TUnk7F20CD9C::Unk7F20D3C8()
{
    Unk7F20D4DC(1);
    Unk7F20D508(0);
    m_iUnkC8 = 0;
}

void TUnk7F20CD9C::Unk7F20D40C()
{
    m_iUnkC0 = TUnk80195C40::ms_pSingleton->Unk7F194FCC(((TUnk7F20CD9COwner *)m_pUnkBC)->m_iUnk318);
    TUnk7F2AECAC *pEntry = TUnk80195DE0::ms_pSingleton->Unk7F20992C(
        TUnk80195C40::ms_pSingleton->Unk7F196394(((TUnk7F20CD9COwner *)m_pUnkBC)->m_iUnk318, m_iUnkC0));
    m_pUnkB8->Unk7F20E35C(pEntry);
    Unk7F20D4DC(0);
    Unk7F20D508(1);
    m_fUnkC4 = 0.0f;
}

void TUnk7F20CD9C::Unk7F20D49C()
{
    Unk7F20D40C();
    m_iUnkC8 = 1;
}

void TUnk7F20CD9C::Unk7F20D4D0()
{
    m_iUnkC8 = 0;
}

void TUnk7F20CD9C::Unk7F20D4DC(TINT a_iShown)
{
    TUnk7F20E260 *pPicture = m_pUnkB4;
    if (a_iShown == 1) {
        pPicture->m_uiFlags |= 1;
        return;
    }
    pPicture->m_uiFlags &= ~1;
}

void TUnk7F20CD9C::Unk7F20D508(TINT a_iShown)
{
    TUnk7F20E260 *pPicture = m_pUnkB8;
    if (a_iShown == 1) {
        pPicture->m_uiFlags |= 1;
        return;
    }
    pPicture->m_uiFlags &= ~1;
}

void TUnk7F20CD9C::Unk7F20D534()
{
    m_pUnkB4->Unk7F20DE58();
    m_pUnkB8->Unk7F20DE58();
}

void TUnk7F20CD9C::Unk7F20D56C(TINT a_iRunning)
{
    m_pUnkB4->Unk14(a_iRunning, 0, 1);
    m_pUnkB8->Unk14(a_iRunning, 0, 1);
}

void TUnk7F20CD9C::Unk7F20D5E4(TFLOAT a_fScale)
{
    if (m_pUnkB4)
        m_pUnkB4->m_oTransform.Scale(a_fScale, a_fScale);
}

void TUnk7F20CD9C::Unk7F20D658(TFLOAT a_fScale)
{
    if (m_pUnkB8)
        m_pUnkB8->m_oTransform.Scale(a_fScale, a_fScale);
}

void TUnk7F20CD9C::Unk7F20D6CC(TINT a_iAnchor, TINT a_iPivot)
{
    TUnk7F20E260 *pPicture = m_pUnkB4;
    pPicture->m_iUnk2C = a_iAnchor;
    pPicture->m_iUnk30 = a_iPivot;
}

void TUnk7F20CD9C::Unk7F20D6DC(TINT a_iMode)
{
    if (m_iUnkCC != a_iMode) {
        TUnk7F2AECAC *pEntry;
        if (a_iMode == 0)
            pEntry = TUnk80195DE0::ms_pSingleton->Unk7F209A9C(((TUnk7F20CD9COwner *)m_pUnkBC)->m_iUnk318);
        else
            pEntry = TUnk80195DE0::ms_pSingleton->Unk7F209C0C(((TUnk7F20CD9COwner *)m_pUnkBC)->m_iUnk318);
        if (pEntry) {
            m_pUnkB4->Unk7F20E35C(pEntry);
            m_iUnkCC = a_iMode;
        }
    }
}

void TUnk7F20CD9C::Unk7F20D758(TFLOAT a_fUnk)
{
    m_pUnkB4->m_fUnk74 = a_fUnk;
    m_pUnkB8->m_fUnk74 = a_fUnk;
}

void TUnk7F20CD9C::Unk13()
{
    m_pUnkB4->Unk15(m_pUnkB8->Unk16());
}

// ---- TUnk7F20D7D0: a two-choice prompt box ----

TUnk7F20D7D0::~TUnk7F20D7D0()
{
    if (m_pUnk60) {
        m_pUnk60->RemoveFromParent();
        delete m_pUnk60;
        m_pUnk60 = TNULL;
    }
    if (m_pUnk5C) {
        m_pUnk5C->RemoveFromParent();
        delete m_pUnk5C;
        m_pUnk5C = TNULL;
    }
    m_pUnk58->RemoveFromParent();
    delete m_pUnk58;
    m_pUnk54->RemoveFromParent();
    delete m_pUnk54;
}

void TUnk7F20D7D0::Unk13()
{
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    m_pUnk54->SetDimensions(fWidth, fHeight);
    TFLOAT fBorderWidth, fBorderHeight;
    m_pUnk54->Unk7F21AF44(fBorderWidth, fBorderHeight);
    fWidth -= fBorderWidth * 2.0f;
    m_pUnk58->SetLayoutWidth(fWidth);
}

void TUnk7F20D7D0::Tick(TFLOAT a_fDeltaTime)
{
}

TBOOL TUnk7F20D7D0::Unk12(TINT a_iKey)
{
    if (m_iUnk4C == 1 && m_iUnk50 == 0) {
        if (m_iUnk64 == a_iKey) {
            m_iUnk50 = 2;
            return TTRUE;
        }
        if (m_iUnk68 == a_iKey) {
            m_iUnk50 = 1;
            return TTRUE;
        }
        return TFALSE;
    }
    return TFALSE;
}

TINT TUnk7F20D7D0::Unk14()
{
    return m_iUnk50;
}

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
    m_pUnk54->m_iUnk30 = m_pUnk54->m_iUnk2C = 4;
    TFLOAT fW, fH;
    m_pUnk54->GetDimensions(fW, fH);

    m_pUnk50 = new TUnk7F2AE5C0();
    m_pUnk50->Unk7F2AE640(fW, fH);
    m_pUnk50->m_iUnk30 = m_pUnk50->m_iUnk2C = 4;
    m_pUnk50->m_uiFlags |= 1;
    m_pUnk50->m_iUnk3C = 0;

    TFLOAT fScale = 255.0f;
    const TCHAR *szBar = "Bar";
    m_pUnk60 = new TUnk7F2AE5C0();
    m_pUnk60->Unk7F2AE640(fW * pBlock->m_fUnk70, fH);
    m_pUnk60->m_iUnk3C = 0;
    m_pUnk60->m_iUnk30 = m_pUnk60->m_iUnk2C = 5;
    m_pUnk60->m_uiFlags |= 1;

    m_pUnk58 = new TUnk7F204C60(a_pOwner, szBar, a_iIndex);
    m_pUnk58->m_iUnk30 = m_pUnk58->m_iUnk2C = 3;
    m_pUnk58->Unk7F204528((TINT)(pBlock->m_fUnk40 * fScale) << 24 | (TINT)(pBlock->m_fUnk44 * fScale) << 16 | (TINT)(pBlock->m_fUnk48 * fScale) << 8 | 0xFF);
    m_pUnk58->Unk7F204548((TINT)(pBlock->m_fUnk58 * fScale) << 24 | (TINT)(pBlock->m_fUnk5C * fScale) << 16 | (TINT)(pBlock->m_fUnk60 * fScale) << 8 | 0xFF);

    m_pUnk5C = new TUnk7F20B0CC(a_pOwner, szBar, a_iIndex);
    m_pUnk5C->m_iUnk30 = m_pUnk5C->m_iUnk2C = 5;
    m_pUnk5C->Unk7F204528((TINT)(pBlock->m_fUnk4C * fScale) << 24 | (TINT)(pBlock->m_fUnk50 * fScale) << 16 | (TINT)(pBlock->m_fUnk54 * fScale) << 8 | 0xFF);
    m_pUnk5C->Unk7F204548((TINT)(pBlock->m_fUnk58 * fScale) << 24 | (TINT)(pBlock->m_fUnk5C * fScale) << 16 | (TINT)(pBlock->m_fUnk60 * fScale) << 8 | 0xFF);
    m_pUnk60->AddChildTail(m_pUnk58);
    m_pUnk60->AddChildTail(m_pUnk5C);

    m_pUnk68 = new TUnk7F2AE5C0();
    m_pUnk68->Unk7F2AE640(fW * pBlock->m_fUnk78, fH);
    m_pUnk68->m_iUnk30 = m_pUnk68->m_iUnk2C = 3;
    m_pUnk68->m_iUnk3C = 0;
    m_pUnk68->m_uiFlags |= 1;
    m_pUnk64 = new TUnk7F20CD9C(m_pOwner, -a_fAngle);
    m_pUnk64->m_iUnk30 = m_pUnk64->m_iUnk2C = 4;
    m_pUnk68->AddChildTail(m_pUnk64);

    m_pUnk50->AddChildTail(m_pUnk54);
    m_pUnk50->AddChildTail(m_pUnk60);
    m_pUnk50->AddChildTail(m_pUnk68);
    m_pUnk50->m_oTransform.Rotate(a_fAngle);
    AddChildTail(m_pUnk50);

    TINT iPlayer = a_pOwner->m_iUnk314;
    const TWCHAR *wszName = Unk7F20A504(iPlayer);
    m_pFont = TUnk801956C0::ms_pSingleton;
    m_pName = new TUnk7F20E4B0();
    m_pName->Unk7F20E544((TINT)m_pFont, wszName, m_pFont->GetWidth(wszName, 1.0f));
    m_pName->SetAttachment(a_iNameAnchor, a_iNamePivot);
    m_pName->m_uiFlags |= 1;
    m_pName->m_fUnk84 = pBlock->m_fUnk228;
    m_pName->m_fUnk80 = pBlock->m_fUnk22C;
    TBOOL bCreated = TUnk80195D14::IsSingletonCreated();
    if (bCreated == TTRUE && iPlayer != 4)
        m_pName->Unk11(TUnk80195D14::ms_pSingleton->Unk7F1C7440(iPlayer));
    AddChildTail(m_pName);
    T2GUITransform &rTrans = m_pName->m_oTransform;
    rTrans.SetTranslation(rTrans.m_aVectors[2].x + a_vNameOffset.x, rTrans.m_aVectors[2].y + a_vNameOffset.y);
    m_oTransform.Scale(pBlock->m_fUnk3C, pBlock->m_fUnk3C);
    m_pUnk64->Unk7F20D658(pBlock->m_fUnkF4);
    m_uiFlags |= 1;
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
    TUnkGUIElement::Tick(a_fDeltaTime);
}

void TUnk7F204E20::Unk7F2056E4()
{
    m_pUnk64->Unk7F20D40C();
}

void TUnk7F204E20::Unk7F205708()
{
    m_pUnk64->Unk7F20D49C();
}

void TUnk7F204E20::Unk7F20572C()
{
    m_pUnk64->Unk7F20D4D0();
}

void TUnk7F204E20::Unk7F205750()
{
    m_pUnk64->Unk7F20D3C8();
}

void TUnk7F204E20::Unk7F205774()
{
    m_pUnk54->Unk7F20BDA0();
    m_pUnk58->Unk7F204A78();
    m_pUnk5C->Unk7F204A78();
    m_pUnk64->Unk7F20D534();
}

void TUnk7F204E20::Unk7F2057BC(TINT a_iRunning)
{
    m_pUnk54->Unk7F20BE24(a_iRunning);
    m_pUnk58->Unk7F2049D8(a_iRunning);
    m_pUnk5C->Unk7F2049D8(a_iRunning);
    m_pUnk64->Unk7F20D56C(a_iRunning);
}

void TUnk7F204E20::Unk7F205814(TFLOAT a_fUnk)
{
    TUnk8019565C00 *pBlock = TUnk8019565C::ms_pSingleton->m_pUnk00;
    m_pUnk54->Unk7F20BEEC(pBlock->m_fUnk118);
    m_pUnk54->Unk7F20BEF8(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk11C);
    m_pUnk54->Unk7F20BF04(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk120);
    m_pUnk54->Unk7F20BF10(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk168);
    m_pUnk58->Unk7F204A50(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnkB8);
    m_pUnk58->Unk7F204A64(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnkBC);
    m_pUnk5C->Unk7F204A50(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnkB8);
    m_pUnk5C->Unk7F204A64(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnkBC);
    m_pUnk64->Unk7F20D758(a_fUnk);
}

void TUnk7F204E20::Unk7F2058F4(TINT a_iAnchor, TINT a_iPivot)
{
    m_pUnk64->Unk7F20D6CC(a_iAnchor, a_iPivot);
}

void TUnk7F204E20::Unk7F205918(TFLOAT a_fScale)
{
    m_pUnk64->Unk7F20D5E4(a_fScale);
}

void TUnk7F204E20::Unk7F20593C()
{
    if (m_pOwner) {
        TBOOL bCreated = TUnk80195D14::IsSingletonCreated();
        if (bCreated == TTRUE) {
            TINT iPlayer = m_pOwner->m_iUnk314;
            const TWCHAR *wszName = Unk7F20A504(iPlayer);
            m_pName->GetText()->SetText(wszName);
            m_pName->GetText()->SetLayoutWidth(m_pFont->GetWidth(wszName, 1.0f));
            if (iPlayer != 4)
                m_pName->GetText()->m_iUnk3C = TUnk80195D14::ms_pSingleton->Unk7F1C7440(iPlayer);
            m_pName->GetText()->SetAlpha(1.0f);
            m_pName->Unk14(TTRUE, 0, TTRUE);
        }
    }
}

// ---- TUnk80195DE0: the in-game HUD's manager ----

TUnk80195DE0::TUnk80195DE0()
    : m_oUnk04(10, 0), m_oUnk14(10, 0)
{
    m_aiUnk30[0] = 0;
    m_aiUnk30[1] = 0;
    m_aiUnk30[2] = 0;
    m_aiUnk30[3] = 0;
    m_fUnk2C = 0.0f;
    m_pUnk24 = TNULL;
    m_pUnk28 = TNULL;

    TUnkGUIElement *pRoot = AGUISystem::GetSingleton()->m_pRootElement;
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);

    m_pUnk24 = new TUnkGUIElement();
    m_pUnk24->SetDimensions(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk13C, TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk140);
    m_pUnk24->SetAttachment(6, 6);
    m_pUnk24->m_uiUnk44 = 1;
    pRoot->AddChildTail(m_pUnk24);

    m_pUnk28 = new TUnkGUIElement();
    m_pUnk28->SetDimensions(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk21C, TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk220);
    m_pUnk28->SetAttachment(2, 2);
    m_pUnk28->m_uiUnk44 = 1;
    pRoot->AddChildTail(m_pUnk28);

    Unk7F205DE8();
    Unk7F208C7C();
    Unk7F20A01C(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk138);
    Unk7F20A088(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk144, TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk148);
}

// Fills the table of the power-up icons' texture section names.
void TUnk80195DE0::Unk7F205DE8()
{
    m_oUnk04.Insert(TUnk80195DE0Icon(0, "GhostPunch"));
    m_oUnk04.Insert(TUnk80195DE0Icon(1, "OverShadow"));
    m_oUnk04.Insert(TUnk80195DE0Icon(2, "GhostThingy"));
    m_oUnk04.Insert(TUnk80195DE0Icon(3, "GhostWail"));
    m_oUnk04.Insert(TUnk80195DE0Icon(4, "BubbleBomb"));
    m_oUnk04.Insert(TUnk80195DE0Icon(5, "Soak"));
    m_oUnk04.Insert(TUnk80195DE0Icon(6, "DoodleBob"));
    m_oUnk04.Insert(TUnk80195DE0Icon(7, "KarateIcon"));
    m_oUnk04.Insert(TUnk80195DE0Icon(8, "VortexBlower"));
    m_oUnk04.Insert(TUnk80195DE0Icon(9, "ShrinkAScope"));
    m_oUnk04.Insert(TUnk80195DE0Icon(10, "FlareGun"));
    m_oUnk04.Insert(TUnk80195DE0Icon(11, "Helmet"));
    m_oUnk04.Insert(TUnk80195DE0Icon(12, "PocketPoofer"));
    m_oUnk04.Insert(TUnk80195DE0Icon(13, "Remedy"));
    m_oUnk04.Insert(TUnk80195DE0Icon(14, "CleftBoyWonder"));
    m_oUnk04.Insert(TUnk80195DE0Icon(15, "FreezeRay"));
}

// Fills the table of the characters' names and their "bad" variants.
void TUnk80195DE0::Unk7F208C7C()
{
    m_oUnk14.Insert(TUnk80195DE0Icon2(0, TUnk80195DE0Names("Jimmy", "JimmyBad")));
    m_oUnk14.Insert(TUnk80195DE0Icon2(1, TUnk80195DE0Names("Timmy", "TimmyBad")));
    m_oUnk14.Insert(TUnk80195DE0Icon2(3, TUnk80195DE0Names("Danny", "DannyBad")));
    m_oUnk14.Insert(TUnk80195DE0Icon2(2, TUnk80195DE0Names("Bob", "BobBad")));
}

TUnk80195DE0::~TUnk80195DE0()
{
    m_oUnk04.FreeData();
    m_oUnk14.FreeData();
    if (m_pUnk24) {
        m_pUnk24->RemoveFromParent();
        if (m_pUnk24)
            delete m_pUnk24;
        m_pUnk24 = TNULL;
    }
    if (m_pUnk28) {
        m_pUnk28->RemoveFromParent();
        if (m_pUnk28)
            delete m_pUnk28;
        m_pUnk28 = TNULL;
    }
}

// ---- TUnk7F20E668: a HUD icon with six children ----

// ---- TUnk7F20E668: the constructor ----

TUnk7F20E668::TUnk7F20E668(TINT a_iUnk, TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    TFLOAT fZero = 0.0f;
    TFLOAT fScale = 255.0f;
    m_pUnkB4 = TNULL;
    m_pUnkB8 = TNULL;
    m_pUnkBC = TNULL;
    m_pUnkC0 = TNULL;
    m_pUnkC4 = TNULL;
    m_pUnkC8 = TNULL;
    m_iUnk11C = 1;
    m_iUnk118 = -1;
    m_fUnkCC = (TFLOAT)a_iUnk;
    m_fUnkD0 = fZero;
    m_iUnk114 = 0;
    TUnk8019565C2C *pBlock = TUnk8019565C::ms_pSingleton->m_pUnk2C;
    TUINT32 uiColour = (TINT)(pBlock->m_fUnk174 * fScale) << 24 | (TINT)(pBlock->m_fUnk178 * fScale) << 16 | (TINT)(pBlock->m_fUnk17C * fScale) << 8 | 0xFF;

    m_pUnkB4 = new TUnk7F20E4B0();
    m_pUnkB4->Unk7F20E544((TINT)TUnk801956C0::ms_pUnk801956C8, T2Locale::ms_pSingleton->GetString(0x161), pBlock->m_fUnk180);
    m_pUnkB4->m_iUnk30 = m_pUnkB4->m_iUnk2C = 3;
    m_pUnkB4->m_oText.m_iUnk30 = m_pUnkB4->m_oText.m_iUnk2C = 3;
    m_pUnkB4->m_oText.m_iUnk3C = uiColour;
    m_pUnkB4->m_oText.m_iUnk58 = 0;
    m_pUnkB4->m_uiFlags |= 1;
    TFLOAT fW1, fH1;
    m_pUnkB4->GetDimensions(fW1, fH1);

    m_pUnkB8 = new TUnk7F2AE5C0();
    m_pUnkB8->Unk7F2AE640(pBlock->m_fUnk180, Unk7F2AD1B8(TUnk801956C0::ms_pUnk801956C8));
    m_pUnkB8->m_iUnk30 = m_pUnkB8->m_iUnk2C = 3;
    m_pUnkB8->m_uiFlags |= 1;
    m_pUnkB8->m_iUnk3C = 0;

    Unk7F0124B0(m_awszUnkD4, 0x20, 0x171, PPropertyValue(0));
    m_iUnk114 = (TINT)TUnk801956C0::ms_pUnk801956C4;
    m_pUnkBC = new TUnk7F20E4B0();
    m_pUnkBC->Unk7F20E544(m_iUnk114, m_awszUnkD4, ((TUnk801956C0 *)m_iUnk114)->GetWidth(m_awszUnkD4, 1.0f));
    m_pUnkBC->m_iUnk30 = m_pUnkBC->m_iUnk2C = 5;
    m_pUnkBC->m_uiFlags |= 1;
    m_pUnkBC->m_oText.m_iUnk3C = uiColour;
    m_pUnkBC->m_oText.m_iUnk58 = 0;
    TFLOAT fW, fH;
    m_pUnkBC->GetDimensions(fW, fH);

    m_pUnkC0 = new TUnk7F2AE5C0();
    m_pUnkC0->Unk7F2AE640(pBlock->m_fUnk184, fH);
    m_pUnkC0->m_iUnk2C = 3;
    m_pUnkC0->m_iUnk30 = 5;
    m_pUnkC0->m_uiFlags |= 1;
    m_pUnkC0->m_iUnk3C = 0;

    TUnk7F2AECAC *pEntry = Unk7F2AECAC("LivesBg");
    m_pUnkC4 = new TUnk7F20E260();
    m_pUnkC4->Unk7F20E338((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkC4->m_iUnk30 = m_pUnkC4->m_iUnk2C = 4;
    m_pUnkC4->Unk7F20E35C(pEntry);
    m_pUnkC4->m_uiFlags |= 1;
    TFLOAT fHudScale = pBlock->m_fUnk18C;
    T2GUITransform oTransform;
    oTransform.m_aVectors[0].Set(fHudScale, fZero);
    oTransform.m_aVectors[1].Set(fZero, fHudScale);
    oTransform.m_aVectors[2].Set(fZero, fZero);
    m_pUnkC4->m_oTransform.PreMultiply(oTransform);
    TFLOAT fW2, fH2;
    m_pUnkC4->GetDimensions(fW2, fH2);

    m_pUnkC8 = new TUnk7F2AE5C0();
    m_pUnkC8->Unk7F2AE640(fW2, fH2);
    m_pUnkC8->m_iUnk30 = m_pUnkC8->m_iUnk2C = 5;
    m_pUnkC8->m_uiFlags |= 1;
    m_pUnkC8->m_iUnk3C = 0;

    m_pUnkB8->AddChildTail(m_pUnkB4);
    AddChildTail(m_pUnkB8);
    m_pUnkC0->AddChildTail(m_pUnkBC);
    m_pUnkC8->AddChildTail(m_pUnkC4);
    m_pUnkC8->AddChildTail(m_pUnkC0);
    AddChildTail(m_pUnkC8);
    Unk7F2AC9D8(a_fWidth, a_fHeight);
    m_uiFlags |= 1;
}

TUnk7F20E668::~TUnk7F20E668()
{
    if (m_pUnkB4) {
        m_pUnkB4->RemoveFromParent();
        if (m_pUnkB4)
            delete m_pUnkB4;
        m_pUnkB4 = TNULL;
    }
    if (m_pUnkB8) {
        m_pUnkB8->RemoveFromParent();
        if (m_pUnkB8)
            delete m_pUnkB8;
        m_pUnkB8 = TNULL;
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
    if (m_pUnkC4) {
        m_pUnkC4->RemoveFromParent();
        if (m_pUnkC4)
            delete m_pUnkC4;
        m_pUnkC4 = TNULL;
    }
    if (m_pUnkC8) {
        m_pUnkC8->RemoveFromParent();
        if (m_pUnkC8)
            delete m_pUnkC8;
        m_pUnkC8 = TNULL;
    }
}

// Rolls the number up towards m_fUnkCC (the huddata 0x2C block's 0x190 is
// the time it takes), with the counting sound while it moves.
void TUnk7F20E668::Tick(TFLOAT a_fDeltaTime)
{
    if (!(m_fUnkCC <= m_fUnkD0)) {
        m_fUnkD0 += m_fUnkCC * a_fDeltaTime / TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk190;
        TMath::Clip(m_fUnkD0, 0.0f, m_fUnkCC);
        Unk7F20EF38(1);
        Unk7F0124B0(m_awszUnkD4, 0x20, 0x171, PPropertyValue(TMath::Round(m_fUnkD0)));
        m_pUnkBC->GetText()->SetText(m_awszUnkD4);
        if (m_iUnk114) {
            TFLOAT fWidth, fHeight;
            m_pUnkBC->GetText()->GetDimensions(fWidth, fHeight);
            m_pUnkBC->SetDimensions(((TUnk801956C0 *)m_iUnk114)->GetWidth(m_awszUnkD4, 1.0f), fHeight);
            m_pUnkBC->GetText()->SetLayoutWidth(((TUnk801956C0 *)m_iUnk114)->GetWidth(m_awszUnkD4, 1.0f));
        }
    } else {
        Unk7F20EF38(0);
        if (m_iUnk11C == 1) {
            ASoundManager::ms_pSingleton->Unk7F03CBE8(3);
            m_iUnk11C = 0;
        }
    }
    TUnk7F20DA24::Tick(a_fDeltaTime);
}

void TUnk7F20E668::Render()
{
    TUnkGUIElement::Render();
}

void TUnk7F20E668::Unk7F20EF38(TINT a_iOn)
{
    if (a_iOn == 1) {
        if (m_iUnk118 == -1)
            m_iUnk118 = ASoundManager::ms_pSingleton->Unk7F03CBE8(0xC);
    } else if (m_iUnk118 != -1) {
        ASoundManager::ms_pSingleton->Unk7F03D078(m_iUnk118);
        m_iUnk118 = -1;
    }
}

// ---- TUnk7F2034D0: a row of menu lines from a text record ----

// The text records Unk7F2039CC copies: the button and text of each line.
static const TUnk7F2103A4Line s_aText0[] = { { 1, 0x60, 1.0f }, { 2, 0x61, 1.0f } };
static const TUnk7F2103A4Line s_aText1[] = { { 1, 0x60, 1.0f }, { 2, 0x61, 1.0f } };
static const TUnk7F2103A4Line s_aText2[] = { { 1, 0x60, 1.0f }, { 2, 0x61, 1.0f } };
static const TUnk7F2103A4Line s_aText3[] = { { 1, 0x60, 1.0f } };
static const TUnk7F2103A4Line s_aText5[] = { { 6, 0x158, 1.0f }, { 1, 0x159, 1.0f }, { 2, 0x162, 1.0f } };
static const TUnk7F2103A4Line s_aText4[] = { { 1, 0x60, 1.0f }, { 2, 0x61, 1.0f }, { 0, 0, 0.0f } };

struct TUnk7F2103A4Source {
    const TUnk7F2103A4Line *m_pLines;
    TINT m_iNumLines;
};

static const TUnk7F2103A4Source s_aTexts[6] = {
    { s_aText0, 2 }, { s_aText1, 2 }, { s_aText2, 2 }, { s_aText3, 1 }, { s_aText4, 3 }, { s_aText5, 3 },
};

TUnk7F2034D0::TUnk7F2034D0(TUnk7F2103A4 a_oText, TFLOAT a_fSpacing)
{
    m_fSpacing = a_fSpacing;
    Init(a_oText);
}

TUnk7F2034D0::~TUnk7F2034D0()
{
    while (m_oLines.Size() != 0) {
        if (m_oLines.Back() != TNULL) {
            m_oLines.Back()->RemoveFromParent();
            delete m_oLines.Back();
            m_oLines.Back() = TNULL;
        }
        m_oLines.PopBack();
    }
}

void TUnk7F2034D0::Init(TUnk7F2103A4 a_oText)
{
    TUnk7F2103A4::Iterator it = a_oText.Begin();
    TUnk7F2103A4::Iterator itEnd = a_oText.End();
    for (; it != itEnd; ++it) {
        TUnk7F203B2C *pLine = new TUnk7F203B2C(it.Value().m_iCommand,
            T2Locale::ms_pSingleton->GetString(it.Value().m_iStringId), it.Value().m_fScale);
        pLine->Unk7F203D2C();
        pLine->SetAttachment(5, 3);
        m_oLines.PushBack(pLine);
    }

    LineVector::Iterator itFirst = m_oLines.Begin();
    TFLOAT fHeight = 0.0f;
    TFLOAT fWidth = fHeight;
    itFirst.Value()->SetAttachment(3, 3);
    LineVector::Iterator itLine = m_oLines.Begin();
    LineVector::Iterator itLinesEnd = m_oLines.End();
    for (; itLine != itLinesEnd; ++itLine) {
        TFLOAT fLineWidth, fLineHeight;
        itLine.Value()->GetDimensions(fLineWidth, fLineHeight);
        itLine.Value()->SetDimensions(fLineWidth + m_fSpacing, fLineHeight);
        LineVector::Iterator itSaved = itLine;
        LineVector::Iterator itNext = ++itLine;
        itLine = itSaved;
        if (itNext != itLinesEnd)
            itLine.Value()->AddChildTail(itNext.Value());
        TFLOAT fNewWidth, fNewHeight;
        itLine.Value()->GetDimensions(fNewWidth, fNewHeight);
        fWidth += fNewWidth;
        if (!(fNewHeight <= fHeight))
            fHeight = fNewHeight;
    }
    SetDimensions(fWidth, fHeight);
    AddChildTail(m_oLines.Begin().Value());
    Show();
}

TBOOL Unk7F2039CC(TUINT a_uiIndex, TUnk7F2103A4 *a_pText)
{
    if (a_uiIndex <= 5) {
        TUnk7F2103A4Source oSource = s_aTexts[a_uiIndex];
        const TUnk7F2103A4Line *pLine = oSource.m_pLines;
        for (TINT i = 0; i < oSource.m_iNumLines; i++)
            a_pText->PushBack(pLine[i]);
        return TTRUE;
    }
    return TFALSE;
}

template <>
TINT TUnk7F2034D0::LineVector::Size() const
{
    return m_iNumElements;
}

template <>
TUnk7F203B2C *&TUnk7F2034D0::LineVector::Back()
{
    return m_aItems[m_iNumElements - 1];
}

template <>
void TUnk7F2034D0::LineVector::PopBack()
{
    m_iNumElements--;
    m_aItems[m_iNumElements] = TNULL;
}

template <>
T2Vector<TUnk7F2103A4Line, 5>::Iterator T2Vector<TUnk7F2103A4Line, 5>::Begin()
{
    return Iterator(0, this);
}

template <>
T2Vector<TUnk7F2103A4Line, 5>::Iterator T2Vector<TUnk7F2103A4Line, 5>::End()
{
    return Iterator(m_iNumElements, this);
}

template <>
void TUnk7F2034D0::LineVector::PushBack(TUnk7F203B2C *const &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}

template <>
TUnk7F2034D0::LineVector::Iterator TUnk7F2034D0::LineVector::Begin()
{
    return Iterator(0, this);
}

template <>
TUnk7F2034D0::LineVector::Iterator TUnk7F2034D0::LineVector::End()
{
    return Iterator(m_iNumElements, this);
}

template <>
void T2Vector<TUnk7F2103A4Line, 5>::PushBack(const TUnk7F2103A4Line &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}

// ---- TUnk7F203B2C: a menu line with a key or a text ----

TUnk7F203B2C::TUnk7F203B2C(TINT a_iCommand, const TWCHAR *a_wszLabel, TFLOAT a_fScale)
    : m_fScale(a_fScale), m_strLabel(a_wszLabel), m_strText()
{
    m_iCommand = a_iCommand;
    m_pText = TNULL;
    m_iFixed = 0;
}

TUnk7F203B2C::TUnk7F203B2C(const TWCHAR *a_wszText, const TWCHAR *a_wszLabel, TFLOAT a_fScale)
    : m_fScale(a_fScale), m_strLabel(a_wszLabel), m_strText(a_wszText)
{
    m_iCommand = 0;
    m_pText = TNULL;
    m_iFixed = 1;
}

TUnk7F203B2C::~TUnk7F203B2C()
{
    if (m_pText) {
        m_pText->RemoveFromParent();
        if (m_pText)
            delete m_pText;
    }
}

void TUnk7F203B2C::Tick(TFLOAT a_fDeltaTime)
{
    TUnkGUIElement::Tick(a_fDeltaTime);
    TINT iValue = m_iUnk3C;
    m_pText->m_iUnk3C = iValue;
}

void TUnk7F203B2C::Unk7F203D2C()
{
    AInputMapManager *pManager = AInputMapManager::ms_pSingleton;
    TINT iPushed = 0;
    if (pManager->m_pActiveInputMap == TNULL) {
        iPushed = 1;
        pManager->PushInputMap((AInputMap *)TUnk7F0115C4::ms_pSingleton->GetCurrentState()->m_pInputMap);
    }
    TINT iDoodad = AInputMapManager::ms_pSingleton->Unk7F02D18C(m_iCommand);
    if (iPushed != 0)
        AInputMapManager::ms_pSingleton->PopInputMap();
    TString16 *pString;
    TINT iAction;
    if (m_iFixed == 0) {
        if (!AInputMapManager::ms_pSingleton->Unk7F02CD4C((AInputMapManager::Doodad)iDoodad, iAction)) {
            pString = &(m_strLabel += TString16("[*not found*]"));
        } else {
            m_strLabel += (const TWCHAR *)L" ";
            m_strLabel += (const TWCHAR *)iAction;
            pString = &m_strLabel;
        }
    } else {
        m_strLabel += (const TWCHAR *)L" ";
        m_strLabel += m_strText;
        pString = &m_strLabel;
    }
    TFLOAT fWidth = TUnk801956C0::ms_pUnk801956C4->GetWidth(pString->GetString(0), m_fScale);
    m_pText = new TUnk7F2AE940();
    Unk7F2AE9D0(m_pText, TUnk801956C0::ms_pUnk801956C4, fWidth);
    TUnk7F2AE940 *pText = m_pText;
    pText->m_iUnk30 = pText->m_iUnk2C = 0;
    pText = m_pText;
    pText->m_pUnk4C = (void *)pString->GetString(0);
    pText->m_iUnk5C = 1;
    m_pText->m_iUnk5C = 1;
    m_pText->m_fUnk54 = m_fScale;
    m_pText->m_iUnk58 = 0;
    AddChildTail(m_pText);
    TFLOAT fW, fH;
    m_pText->GetDimensions(fW, fH);
    SetDimensions(fW, fH);
}

// ---- TUnk7F20CD9C: the constructor ----

void Unk7F2AF2A4(void *a_pUnk, TFLOAT a_fUnk) __asm__("Rotate__14T2GUITransformf");

TUnk7F20CD9C::TUnk7F20CD9C(void *a_pOwner, TFLOAT a_fUnk)
{
    TFLOAT fScale = 255.0f;
    m_fUnkC4 = 0.0f;
    m_iUnkC0 = -1;
    m_iUnkCC = 0;
    m_pUnkB4 = TNULL;
    m_pUnkB8 = TNULL;
    m_iUnkC8 = 0;
    m_pUnkBC = a_pOwner;
    m_uiUnkD0 = 0xFF;
    TUnk8019565C00 *pBlock = TUnk8019565C::ms_pSingleton->m_pUnk00;

    m_pUnkB4 = new TUnk7F20E260();
    TUnk7F2AECAC *pEntry = TUnk80195DE0::ms_pSingleton->Unk7F209A9C(((TUnk7F20CD9COwner *)m_pUnkBC)->m_iUnk318);
    m_pUnkB4->Unk7F20E338((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkB4->m_iUnk30 = m_pUnkB4->m_iUnk2C = 4;
    m_pUnkB4->Unk7F20E35C(pEntry);
    m_pUnkB4->m_uiFlags |= 1;
    TUINT32 uiColour = (TINT)(pBlock->m_fUnk1C4 * fScale) << 24 | (TINT)(pBlock->m_fUnk1C8 * fScale) << 16 | (TINT)(pBlock->m_fUnk1CC * fScale) << 8 | 0xFF;
    m_uiUnkD0 = uiColour;
    m_pUnkB4->m_uiUnk5C = uiColour;
    m_pUnkB4->m_uiUnk58 = m_uiUnkD0;
    m_pUnkB4->m_fUnk54 = pBlock->m_fUnkF8;
    m_pUnkB4->m_fUnk68 = pBlock->m_fUnk1D0;
    m_pUnkB4->m_fUnk80 = TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnkD8;
    m_pUnkB4->m_fUnk84 = TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnkD4;

    m_pUnkB8 = new TUnk7F20E260();
    TINT iKey = TUnk80195C40::ms_pSingleton->Unk7F196324(((TUnk7F20CD9COwner *)m_pUnkBC)->m_iUnk174, 0);
    pEntry = TUnk80195DE0::ms_pSingleton->Unk7F20992C(iKey);
    m_pUnkB8->Unk7F20E338((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    m_pUnkB8->m_iUnk30 = m_pUnkB8->m_iUnk2C = 4;
    m_pUnkB8->Unk7F20E35C(pEntry);
    m_pUnkB8->m_uiFlags &= ~1;
    m_pUnkB8->m_fUnk80 = TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnkD8;
    m_pUnkB8->m_fUnk84 = TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnkD4;
    AddChildTail(m_pUnkB4);
    AddChildTail(m_pUnkB8);
    m_uiFlags |= 1;
    TFLOAT fW, fH;
    m_pUnkB8->GetDimensions(fW, fH);
    Unk7F2AC9D8(fW, fH);
    Unk7F2AF2A4(&m_oTransform, a_fUnk);
    m_pUnkB4->m_pUnkB0 = this;
}

// ---- TUnk7F211480: a menu entry with a picture ----

TUnk7F211480::TUnk7F211480()
{
    m_pPicture = TNULL;
    m_iUnk5C = 0;
    m_fUnk60 = 0.0f;
}

TUnk7F211480::~TUnk7F211480()
{
    if (m_pPicture) {
        m_pPicture->RemoveFromParent();
        if (m_pPicture)
            delete m_pPicture;
        m_pPicture = TNULL;
    }
}

void TUnk7F211480::Unk7F211560(const TUnk7F211560Record *a_pRecord)
{
    m_fUnk60 = a_pRecord->m_fUnkC;
    m_pPicture = new TUnk7F2AE5C0();
    m_pPicture->Unk7F2AE640(a_pRecord->m_fWidth, a_pRecord->m_fHeight);
    Unk7F2AE710(m_pPicture, a_pRecord->m_pMaterial);
    m_pPicture->m_iUnk3C = a_pRecord->m_uiColour;
    m_pPicture->m_iUnk30 = m_pPicture->m_iUnk2C = 4;
    m_pPicture->m_uiFlags |= 1;
}

void TUnk7F211480::Unk11()
{
    TUnk7F2AE5C0 *pPicture = m_pPicture;
    pPicture->RemoveFromParent();
    AddChildTail(m_pPicture);
    m_iUnk5C = 1;
}

void TUnk7F211480::Unk12()
{
    TUnk7F2AE5C0 *pPicture = m_pPicture;
    pPicture->RemoveFromParent();
    m_iUnk5C = 0;
}

void TUnk7F211480::SetEnabled(TBOOL a_bEnabled)
{
    m_bEnabled = a_bEnabled;
}

void TUnk7F211480::Render()
{
    TUnkGUIElement::Render();
}

TFLOAT TUnk7F211480::Unk17()
{
    return m_fUnk60;
}

TFLOAT TUnk7F211480::Unk18()
{
    return m_fUnk60;
}

void TUnk7F211480::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_pPicture->GetDimensions(a_rfWidth, a_rfHeight);
}

void TUnk7F211480::Unk13(TFLOAT a_fUnk)
{
    TUnk7F038B90::Unk13(a_fUnk);
}

TINT TUnk7F211480::Unk16()
{
    return 0;
}

// ---- TUnk7F20EFA4: the front-end menu ----

extern TCHAR lbl_800A5004[];
extern void *lbl_80195DE4;
extern TFLOAT lbl_80195DE8;

TUnk7F20EFA4::TUnk7F20EFA4(TINT a_iCapacity, TUnkGUIElement *a_pParent, TINT a_iUnk2, TINT a_iUnk3,
                           TUINT32 a_uiColour, TINT a_iUnk5, TFLOAT a_fUnk6, TFLOAT a_fWidth,
                           TFLOAT a_fHeight)
    : TUnk7F210220(a_iCapacity, a_fUnk6)
{
    m_pUnk68 = TNULL;
    m_pFont = TUnk801956C0::ms_pUnk801956C4;
    m_iUnk6C = 1;
    TUINT32 uiColour = (a_uiColour >> 24) << 24 | ((a_uiColour >> 16) & 0xFF) << 16 | ((a_uiColour >> 8) & 0xFF) << 8 |
                       (TINT)((TFLOAT)(TINT)(a_uiColour & 0xFF) * 0.75f);
    m_pUnkC = new TUnk7F038698(uiColour, a_iUnk5);
    m_pSlots = new TUnk7F20EFA4Slot[a_iCapacity];
    m_pUnkC->m_iUnk30 = a_iUnk3;
    m_pUnkC->m_iUnk2C = a_iUnk2;
    m_pUnkC->SetDimensions(a_fWidth, a_fHeight);
    TFLOAT fZero = 0.0f;
    m_pUnk38 = new TUnk7F21A4EC(-1, 0xFF, 1, 0, (const TCHAR **)lbl_800A5004);
    m_pUnk38->Unk7F21B3FC();
    m_pUnk38->m_fUnkA8 = 0.2f;
    m_pUnk2C = new TUnk7F2AE940();
    Unk7F2AE9D0(m_pUnk2C, TUnk801956C0::ms_pUnk801956CC, fZero);
    m_pUnk30 = new TUnk7F2AE940();
    Unk7F2AE9D0(m_pUnk30, TUnk801956C0::ms_pSingleton, fZero);
    m_pUnk34 = new TUnk7F2AE5C0();
    m_pUnk58 = new TUnk7F2AE5C0();
    m_pUnk54 = new TUnk7F2AE940();
    Unk7F2AE9D0(m_pUnk54, TUnk801956C0::ms_pSingleton, fZero);
    a_pParent->AddChildTail(m_pUnkC);
    a_pParent->AddChildTail(m_pUnk38);
}

TUnk7F20EFA4::~TUnk7F20EFA4()
{
    for (TINT i = 0; i < m_iCapacity; i++) {
        TUnk7F038B90 *pEntry = m_pSlots[i].m_pEntry;
        if (pEntry) {
            pEntry->RemoveFromParent();
            if (m_pSlots[i].m_pEntry)
                delete m_pSlots[i].m_pEntry;
        }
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
    if (m_pUnk30) {
        m_pUnk30->RemoveFromParent();
        if (m_pUnk30)
            delete m_pUnk30;
        m_pUnk30 = TNULL;
    }
    if (m_pUnk34) {
        m_pUnk34->RemoveFromParent();
        if (m_pUnk34)
            delete m_pUnk34;
        m_pUnk34 = TNULL;
    }
    if (m_pUnk58) {
        m_pUnk58->RemoveFromParent();
        if (m_pUnk58)
            delete m_pUnk58;
        m_pUnk58 = TNULL;
    }
    m_pUnk2C->RemoveFromParent();
    delete m_pUnk2C;
    m_pUnk38->RemoveFromParent();
    delete m_pUnk38;
    if (m_pSlots)
        TFree(m_pSlots);
    m_pUnkC->RemoveFromParent();
    if (m_pUnkC)
        delete m_pUnkC;
}

void TUnk7F20EFA4::Unk7F20F5D0(TFLOAT a_f0, TFLOAT a_f1)
{
    m_fUnk24 = a_f0;
    m_fUnk28 = a_f1;
}

TUnk7F038B90 *TUnk7F20EFA4::Unk7F20F5DC(const TWCHAR *a_wszText, void (*a_pCallback)(void *), void *a_pData,
                                        TUnk801956C0 *a_pFont, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    TUnk7F214FF0 *pEntry = new TUnk7F214FF0();
    TUnk801956C0 *pFont = a_pFont;
    if (!a_pFont)
        pFont = m_pFont;
    TFLOAT fWidth, fHeight;
    m_pUnkC->GetDimensions(fWidth, fHeight);
    TFLOAT fUnk1 = m_fUnk20;
    if (a_fUnk1 != -1.0f)
        fUnk1 = a_fUnk1;
    TFLOAT fUnk2;
    if (a_fUnk2 == -1.0f) {
        TFLOAT fTextWidth = m_pFont->GetWidth(a_wszText, 1.0f);
        fUnk2 = TMath::Min(fTextWidth, fWidth);
    } else {
        fUnk2 = a_fUnk2;
    }
    pEntry->SetText(pFont, a_wszText, fUnk2, fUnk1, m_fUnk24, m_fUnk28);
    m_pSlots[m_iCount].m_pCallback = a_pCallback;
    m_pSlots[m_iCount].m_pData = a_pData;
    m_pSlots[m_iCount].m_pEntry = pEntry;
    m_pUnkC->Unk7F038730(pEntry);
    m_iCount++;
    if (a_fUnk1 != -1.0f)
        pEntry->m_iUnkE8 = 1;
    return pEntry;
}

class TUnk7F211DF8 *TUnk7F20EFA4::Unk7F20F8C4(const TUnk7F1D7E78 *a_pRecord, void (*a_pCallback)(void *), void *a_pData)
{
    TUnk7F211DF8 *pEntry = new TUnk7F211DF8();
    pEntry->Unk7F2121AC(a_pRecord);
    m_pSlots[m_iCount].m_pCallback = a_pCallback;
    m_pSlots[m_iCount].m_pData = a_pData;
    m_pSlots[m_iCount].m_pEntry = pEntry;
    m_pUnkC->Unk7F038730(pEntry);
    m_iCount++;
    return pEntry;
}

TUnk7F213EE8 *TUnk7F20EFA4::Unk7F20F76C(const TUnk7F213EE8Record *a_pRecord, void (*a_pCallback)(void *), void *a_pData)
{
    TUnk7F213EE8 *pEntry = new TUnk7F213EE8();
    pEntry->Init(a_pRecord);
    m_pSlots[m_iCount].m_pCallback = a_pCallback;
    m_pSlots[m_iCount].m_pData = a_pData;
    m_pSlots[m_iCount].m_pEntry = pEntry;
    m_pUnkC->Unk7F038730(pEntry);
    m_iCount++;
    return pEntry;
}

TUnk7F2107E0 *TUnk7F20EFA4::Unk7F20F818(const TUnk7F20F818 &a_rEntry, void (*a_pCallback)(void *), void *a_pData)
{
    TUnk7F2107E0 *pEntry = new TUnk7F2107E0();
    pEntry->Unk7F2109F4(a_rEntry);
    m_pSlots[m_iCount].m_pCallback = a_pCallback;
    m_pSlots[m_iCount].m_pData = a_pData;
    m_pSlots[m_iCount].m_pEntry = pEntry;
    m_pUnkC->Unk7F038730(pEntry);
    m_iCount++;
    return pEntry;
}

TINT TUnk7F20EFA4::Unk7F2100B8(const TInputInterface::InputEvent *a_pEvent)
{
    TINT iResult = 0;
    switch (a_pEvent->m_iDoodad) {
    case 0x10001:
    case 0x10011:
        iResult = 0x10;
        break;
    case 0x10003:
    case 0x10013:
        iResult = 0x11;
        break;
    case 0x10004:
    case 0x10014:
        iResult = 0x12;
        break;
    case 0x10002:
    case 0x10012:
        iResult = 0x13;
        break;
    }
    return iResult;
}

void TUnk7F20EFA4::Unk7F210164(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2)
{
    if (a_iUnk0 >= 0 && a_iUnk0 < m_iCapacity) {
        TUnk7F038B90 *pEntry = m_pSlots[a_iUnk0].m_pEntry;
        if (pEntry->Unk16())
            ((TUnk7F214FF0 *)m_pSlots[a_iUnk0].m_pEntry)->Unk7F215634(a_iUnk1, a_iUnk2);
    }
}

TUnk7F038B90 *TUnk7F20EFA4::Unk7F2101F0(TINT a_iIndex)
{
    if (a_iIndex >= 0 && a_iIndex < m_iCapacity)
        return m_pSlots[a_iIndex].m_pEntry;
    return TNULL;
}

TINT TUnk7F20EFA4::Unk7F20FE48(TFLOAT a_fDeltaTime)
{
    TINT iResult = m_pUnkC->Unk7F0388EC(a_fDeltaTime, &m_iUnk14);
    m_iUnk14 = 0;
    TUnk7F20EFA4Slot *pFound = TNULL;
    void *pSelected = m_pUnkC->m_pUnkB8;
    for (TINT i = 0; i < m_iCapacity; i++) {
        if (m_pSlots[i].m_pEntry == pSelected)
            pFound = &m_pSlots[i];
    }
    if (iResult == 1 && pFound && pFound->m_pEntry->m_bEnabled != 0 && pFound->m_pCallback)
        pFound->m_pCallback(pFound->m_pData);
    return iResult;
}

TBOOL TUnk7F20EFA4::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (a_pEvent->m_eEventType == 0 || a_pEvent->m_eEventType == 2) {
        switch (a_iCommand) {
        case 0x10:
            m_iUnk14 |= 1;
            a_pEvent->StartRepeat(0.5f, 0.1f);
            ASoundManager::ms_pSingleton->Unk7F03CBE8(7);
            return TTRUE;
        case 0x11:
            m_iUnk14 |= 2;
            a_pEvent->StartRepeat(0.5f, 0.1f);
            ASoundManager::ms_pSingleton->Unk7F03CBE8(7);
            return TTRUE;
        case 0x12:
            m_iUnk14 |= 4;
            a_pEvent->StartRepeat(0.5f, 0.1f);
            return TTRUE;
        case 0x13:
            m_iUnk14 |= 8;
            a_pEvent->StartRepeat(0.5f, 0.1f);
            return TTRUE;
        case 1:
            m_iUnk14 |= 0x10;
            lbl_80195DE4 = a_pEvent->m_pSource;
            ASoundManager::ms_pSingleton->Unk7F03CBE8(5);
            return TTRUE;
        case 2:
            m_iUnk14 |= 0x20;
            ASoundManager::ms_pSingleton->Unk7F03CBE8(6);
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL TUnk7F20EFA4::ProcessInput(const TInputInterface::InputEvent *a_pEvent)
{
    if (a_pEvent->m_eEventType == 2) {
        TINT iCommand = Unk7F2100B8(a_pEvent);
        if (iCommand)
            return ProcessCommand(iCommand, a_pEvent);
    }
    return TFALSE;
}

void TUnk7F20EFA4::Unk7F210220(TINT a_bOn)
{
    if (m_pUnkC) {
        if (a_bOn == 1)
            m_pUnkC->m_uiFlags |= 1;
        else
            m_pUnkC->m_uiFlags &= ~1;
    }
    if (m_pUnk38) {
        if (a_bOn) {
            if (m_oUnk3C.Length())
                m_pUnk38->m_uiFlags |= 1;
        } else {
            m_pUnk38->m_uiFlags &= ~1;
        }
    }
    if (m_pUnk68) {
        if (a_bOn == 1)
            m_pUnk68->m_uiFlags |= 1;
        else
            m_pUnk68->m_uiFlags &= ~1;
    }
}

void TUnk7F20EFA4::Unk7F2102EC(const TWCHAR *a_wszText)
{
    m_oUnk3C = a_wszText;
    const TWCHAR *wszString = m_oUnk3C.GetString(0);
    TUnk7F2AE940 *pText = m_pUnk2C;
    pText->m_pUnk4C = (void *)wszString;
    pText->m_iUnk5C = 1;
    TFLOAT fWidth = TUnk801956C0::ms_pUnk801956CC->GetWidth(m_oUnk3C.GetString(0), 1.0f);
    TUnk7F2AE940 *pText2 = m_pUnk2C;
    pText2->m_fUnk34 = fWidth;
    pText2->m_iUnk5C = 1;
    m_pUnk2C->m_iUnk30 = m_pUnk2C->m_iUnk2C = 4;
    m_pUnk38->m_pUnk9C->AddChildTail(m_pUnk2C);
}

void TUnk7F20EFA4::Unk7F2103A4(const TUnk7F2103A4 *a_pData)
{
    TUnk7F2034D0 *pText = new TUnk7F2034D0(*a_pData, TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk1C);
    m_pUnk68 = pText;
    pText->m_iUnk2C = 4;
    pText->m_iUnk30 = 1;
    m_pUnkC->AddChildTail(m_pUnk68);
    TFLOAT fHeight, fWidth;
    m_pUnkC->GetDimensions(fWidth, fHeight);
    TFLOAT *pfPos = &m_pUnkC->m_oTransform.m_aVectors[0].x;
    TFLOAT fY = fHeight * 0.1f + pfPos[5] + TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk14 +
                TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk18;
    TFLOAT *pfDest = &m_pUnk68->m_oTransform.m_aVectors[0].x;
    pfDest[5] = fY;
    pfDest[4] = pfPos[4];
}

void TUnk7F20EFA4::Unk7F2104F4(const TWCHAR *a_wszText, TUINT32 a_uiColour)
{
    m_oUnk5C = a_wszText;
    const TWCHAR *wszString = m_oUnk5C.GetString(0);
    TUnk7F2AE940 *pText = m_pUnk54;
    pText->m_pUnk4C = (void *)wszString;
    pText->m_iUnk5C = 1;
    TFLOAT fTextWidth = TUnk801956C0::ms_pSingleton->GetWidth(m_oUnk5C.GetString(0), 1.0f);
    TUnk7F2AE940 *pText2 = m_pUnk54;
    pText2->m_fUnk34 = fTextWidth;
    pText2->m_iUnk5C = 1;
    m_pUnk54->m_iUnk30 = m_pUnk54->m_iUnk2C = 4;
    m_pUnk54->m_iUnk3C = a_uiColour;
    TFLOAT fWidth, fHeight;
    m_pUnk54->GetDimensions(fWidth, fHeight);
    m_pUnk58->Unk7F2AE640(fWidth, fHeight * TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk44);
    m_pUnk58->AddChildTail(m_pUnk54);
    m_pUnk58->m_iUnk3C = 0;
    TUnk7F2AE5C0 *pPicture = m_pUnk58;
    pPicture->m_iUnk2C = 7;
    pPicture->m_iUnk30 = 1;
    m_pUnk58->m_uiFlags |= 1;
    m_pUnk38->AddChildTail(m_pUnk58);
    TFLOAT *pfPos = &m_pUnkC->m_oTransform.m_aVectors[0].x;
    TFLOAT fX = pfPos[4];
    TFLOAT fY = pfPos[5];
    TFLOAT fPicWidth, fPicHeight;
    m_pUnk58->GetDimensions(fPicWidth, fPicHeight);
    TFLOAT *pfPos2 = &m_pUnkC->m_oTransform.m_aVectors[0].x;
    fY += fPicHeight;
    pfPos2[4] = fX;
    pfPos2[5] = fY;
}

void TUnk7F20EFA4::Unk7F210674(const TWCHAR *a_wszText, TUINT32 a_uiColour, TFLOAT a_fScale)
{
    m_oUnk48 = a_wszText;
    const TWCHAR *wszString = m_oUnk48.GetString(0);
    TUnk7F2AE940 *pText = m_pUnk30;
    pText->m_pUnk4C = (void *)wszString;
    pText->m_iUnk5C = 1;
    TFLOAT fTextWidth = TUnk801956C0::ms_pSingleton->GetWidth(m_oUnk48.GetString(0), 1.0f);
    TUnk7F2AE940 *pText2 = m_pUnk30;
    pText2->m_fUnk34 = fTextWidth;
    pText2->m_iUnk5C = 1;
    m_pUnk30->m_iUnk30 = m_pUnk30->m_iUnk2C = 4;
    m_pUnk30->m_iUnk3C = a_uiColour;
    TFLOAT *pfTransform = &m_pUnk30->m_oTransform.m_aVectors[0].x;
    T2GUITransform oScale;
    oScale.m_aVectors[0].x = a_fScale;
    oScale.m_aVectors[0].y = 0.0f;
    oScale.m_aVectors[1].x = 0.0f;
    oScale.m_aVectors[1].y = a_fScale;
    oScale.m_aVectors[2].x = 0.0f;
    oScale.m_aVectors[2].y = 0.0f;
    ((T2GUITransform *)pfTransform)->PreMultiply(oScale);
    TFLOAT fWidth, fHeight;
    m_pUnk30->GetDimensions(fWidth, fHeight);
    m_pUnk34->Unk7F2AE640(fWidth, fHeight * TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk14C);
    m_pUnk34->AddChildTail(m_pUnk30);
    m_pUnk34->m_iUnk3C = 0;
    m_pUnk34->m_iUnk30 = m_pUnk34->m_iUnk2C = 7;
    m_pUnk34->m_uiFlags |= 1;
    m_pUnk38->AddChildTail(m_pUnk34);
}

void TUnk7F20EFA4::Unk7F20F970(TINT a_iUnk, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4)
{
    if (m_iUnk6C == 1)
        ASoundManager::ms_pSingleton->Unk7F03CBE8(0);
    m_pUnkC->Unk7F038784(a_f1, a_f2, a_f3);
    TFLOAT fTotal = a_f2;
    TFLOAT fWidthA = 0.0f;
    TFLOAT fWidthB = 0.0f;
    TFLOAT fWidth, fHeight;
    for (TINT i = 0; i < m_iCapacity; i++) {
        TUnk7F038B90 *pEntry = m_pSlots[i].m_pEntry;
        if (pEntry) {
            pEntry->GetDimensions(fWidth, fHeight);
            fWidthA = TMath::Max(fWidth, fWidthA);
            if (m_pSlots[i].m_pEntry->m_bEnabled)
                fWidthB = TMath::Max(fWidth, fWidthB);
            fTotal += fHeight;
            fTotal += m_pSlots[i].m_pEntry->Unk18();
            fTotal += m_pSlots[i].m_pEntry->Unk17();
        }
    }
    fWidthA += 20.0f;
    fWidthB += 20.0f;
    for (TINT i = 0; i < m_iCapacity; i++) {
        TUnk7F038B90 *pEntry = m_pSlots[i].m_pEntry;
        if (pEntry)
            pEntry->Unk19(fWidthB);
    }
    TFLOAT fBarWidth, fBarHeight;
    m_pUnkC->Unk7F21AF44(fBarWidth, fBarHeight);
    fWidthA += 120.0f;
    fTotal += fBarHeight + a_f1;
    TFLOAT fTitleWidth = 0.0f;
    if (m_oUnk3C.Length()) {
        fTitleWidth = TUnk801956C0::ms_pUnk801956CC->GetWidth(m_oUnk3C.GetString(0), 1.0f) + a_f4;
        if (!(fTitleWidth <= fWidthA))
            fWidthA = fTitleWidth + a_f4;
    }
    if (a_f3 != -1.0f)
        fWidthA = a_f3;
    m_pUnkC->SetDimensions(fWidthA, fTotal);
    TFLOAT fTitleHeight = Unk7F2AD1B8(TUnk801956C0::ms_pUnk801956CC) * 1.25f + lbl_80195DE8;
    TFLOAT fTitleW, fTitleH;
    m_pUnk38->Unk7F21AF44(fTitleW, fTitleH);
    fTitleHeight += fTitleH + fTitleH;
    m_pUnk38->SetDimensions(fTitleWidth, fTitleHeight);
    fTitleHeight = fTitleHeight * 0.5f;
    m_pUnk38->Unk7F2AC944(0.0f, -fTotal * 0.5f - fTitleHeight + fTitleH, 0.0f);
    if (!m_oUnk3C.Length())
        m_pUnk38->m_uiFlags &= ~1;
    if (a_iUnk != -1 && m_pSlots[a_iUnk].m_pEntry->m_bEnabled != 0) {
        m_pUnkC->Unk7F038AAC(m_pSlots[a_iUnk].m_pEntry);
        for (TINT i = 0; i < m_iCapacity; i++) {
            if (i != a_iUnk)
                m_pSlots[i].m_pEntry->Unk12();
        }
    } else {
        TBOOL bFound = TFALSE;
        for (TINT i = 0; i < m_iCapacity; i++) {
            if (m_pSlots[i].m_pEntry->m_bEnabled != 0) {
                m_pUnkC->Unk7F038AAC(m_pSlots[i].m_pEntry);
                bFound = TTRUE;
                break;
            }
        }
        if (!bFound) {
            for (TINT i = 0; i < m_iCapacity; i++)
                m_pSlots[i].m_pEntry->Unk12();
        }
    }
}

void TUnk7F20EFA4::Unk7F2102B8(TINT a_bOn)
{
    if (m_pUnkC) {
        if (a_bOn == 1)
            m_pUnkC->m_uiFlags |= 1;
        else
            m_pUnkC->m_uiFlags &= ~1;
    }
}

void TUnk7F20EFA4::Unk7F21038C(TFLOAT a_fUnk)
{
    TFLOAT *pfUnk = &m_pUnk2C->m_oTransform.m_aVectors[0].x;
    pfUnk[5] += a_fUnk;
}


// ---- TUnk7F2107E0: an on/off menu entry ----

TUnk7F2107E0::TUnk7F2107E0()
{
    m_pUnk64 = TNULL;
    m_pUnk68 = TNULL;
    m_pUnk6C = TNULL;
    m_pUnk70 = TNULL;
    m_pUnk74 = TNULL;
    m_fUnk78 = 0.0f;
    m_iValue = 0;
    m_iUnk80 = 0;
}

TUnk7F2107E0::~TUnk7F2107E0()
{
    if (m_pUnk6C) {
        m_pUnk6C->RemoveFromParent();
        if (m_pUnk6C)
            delete m_pUnk6C;
        m_pUnk6C = TNULL;
    }
    if (m_pUnk70) {
        m_pUnk70->RemoveFromParent();
        if (m_pUnk70)
            delete m_pUnk70;
        m_pUnk70 = TNULL;
    }
    if (m_pUnk74) {
        m_pUnk74->RemoveFromParent();
        if (m_pUnk74)
            delete m_pUnk74;
        m_pUnk74 = TNULL;
    }
    if (m_pUnk68) {
        m_pUnk68->RemoveFromParent();
        if (m_pUnk68)
            delete m_pUnk68;
        m_pUnk68 = TNULL;
    }
    if (m_pUnk64) {
        m_pUnk64->RemoveFromParent();
        if (m_pUnk64)
            delete m_pUnk64;
        m_pUnk64 = TNULL;
    }
}

void TUnk7F2107E0::Unk11()
{
    TUnk7F211480::Unk11();
    TUnkGUIElement *pPicture = m_pUnk64;
    pPicture->RemoveFromParent();
    AddChildTail(m_pUnk64);
    m_iUnk80 = 1;
    m_pUnk6C->Unk11();
    if (m_iValue == 0) {
        m_pUnk70->Unk7F211A80(1);
        m_pUnk70->Unk11();
        m_pUnk74->Unk12();
    } else if (m_iValue == 1) {
        m_pUnk74->Unk7F211A80(1);
        m_pUnk70->Unk12();
        m_pUnk74->Unk11();
    }
}

void TUnk7F2107E0::Unk12()
{
    TUnk7F211480::Unk12();
    m_iUnk80 = 0;
    m_pUnk6C->Unk12();
    m_pUnk70->Unk12();
    m_pUnk74->Unk12();
}

void TUnk7F2107E0::SetEnabled(TBOOL a_bEnabled)
{
    TUnk7F211480::SetEnabled(a_bEnabled);
    if (a_bEnabled == 1) {
        m_pUnk6C->SetEnabled(1);
        m_pUnk70->SetEnabled(1);
        m_pUnk74->SetEnabled(0);
    } else {
        m_pUnk6C->SetEnabled(0);
        m_pUnk70->SetEnabled(0);
        m_pUnk74->SetEnabled(0);
    }
}

void TUnk7F2107E0::Render()
{
    TUnk7F211480::Render();
}

TFLOAT TUnk7F2107E0::Unk17()
{
    return m_fUnk78;
}

TFLOAT TUnk7F2107E0::Unk18()
{
    return m_fUnk78;
}

// The size of the entry is the size of its first element.
void TUnk7F2107E0::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_pUnk64->GetDimensions(a_rfWidth, a_rfHeight);
}

void TUnk7F2107E0::Unk13(TFLOAT a_fUnk)
{
    TUnk7F211480::Unk13(a_fUnk);
}

// Inputs 4 and 8 flip the value.
TINT TUnk7F2107E0::Unk14(const TUINT32 *a_puiFlags)
{
    switch (*a_puiFlags) {
    case 4:
        if (m_iValue == 0)
            Unk7F21130C(1, 1);
        else if (m_iValue == 1)
            Unk7F21130C(0, 1);
        break;
    case 8:
        if (m_iValue == 1)
            Unk7F21130C(0, 1);
        else if (m_iValue == 0)
            Unk7F21130C(1, 1);
        break;
    }
    return TUnk7F211480::Unk14(a_puiFlags);
}

void TUnk7F2107E0::Unk7F2109F4(const TUnk7F20F818 &a_rEntry)
{
    TUnk8019565C34 *pLook = TUnk8019565C::ms_pSingleton->m_pUnk34;
    TUnk7F211560Record oPicture;
    oPicture.m_pMaterial = a_rEntry.m_pMaterial;
    oPicture.m_fWidth = a_rEntry.m_fUnk20;
    oPicture.m_fHeight = a_rEntry.m_pFont->GetLineHeight() * a_rEntry.m_fUnk1C;
    oPicture.m_uiColour = a_rEntry.m_uiColour;
    Unk7F211560(&oPicture);

    TUINT32 uiColour20 = Unk7F211480Colour(pLook->m_afUnk30[0], pLook->m_afUnk30[1], pLook->m_afUnk30[2], 1.0f);
    TUINT32 uiColour14 = Unk7F211480Colour(pLook->m_afUnk0C[0], pLook->m_afUnk0C[1], pLook->m_afUnk0C[2], 1.0f);
    TUINT32 uiColour18 = Unk7F211480Colour(pLook->m_afUnk18[0], pLook->m_afUnk18[1], pLook->m_afUnk18[2], 1.0f);
    TUINT32 uiColour1C = Unk7F211480Colour(pLook->m_afUnk24[0], pLook->m_afUnk24[1], pLook->m_afUnk24[2], 1.0f);
    m_fUnk78 = a_rEntry.m_fUnk28;

    m_pUnk70 = new TUnk7F21171C();
    {
        TUnk7F21171CRecord oText;
        oText.m_pFont = a_rEntry.m_pFont;
        oText.m_wszText = a_rEntry.m_wszOn;
        oText.m_fUnk24 = oText.m_pFont->GetWidth(oText.m_wszText, 1.0f);
        oText.m_fUnk0C = a_rEntry.m_fUnk18;
        oText.m_fUnk10 = a_rEntry.m_fUnk1C;
        oText.m_oUnk20 = uiColour20;
        oText.m_oUnk14 = uiColour14;
        oText.m_oUnk18 = uiColour18;
        oText.m_oUnk1C = uiColour1C;
        m_pUnk70->Unk7F211828(&oText);
    }
    m_pUnk70->SetAttachment(3, 3);

    m_pUnk74 = new TUnk7F21171C();
    {
        TUnk7F21171CRecord oText;
        oText.m_pFont = a_rEntry.m_pFont;
        oText.m_wszText = a_rEntry.m_wszOff;
        oText.m_fUnk24 = oText.m_pFont->GetWidth(oText.m_wszText, 1.0f);
        oText.m_fUnk0C = a_rEntry.m_fUnk18;
        oText.m_fUnk10 = a_rEntry.m_fUnk1C;
        oText.m_oUnk20 = uiColour20;
        oText.m_oUnk14 = uiColour14;
        oText.m_oUnk18 = uiColour18;
        oText.m_oUnk1C = uiColour1C;
        m_pUnk74->Unk7F211828(&oText);
    }
    m_pUnk74->SetAttachment(5, 5);

    m_pUnk68 = new TUnk7F2AE5C0();
    m_pUnk68->Unk7F2AE640(a_rEntry.m_fUnk24, a_rEntry.m_pFont->GetLineHeight());
    m_pUnk68->SetAttachment(5, 5);
    m_pUnk68->m_iUnk3C = 0;
    m_pUnk68->AddChildTail(m_pUnk70);
    m_pUnk68->AddChildTail(m_pUnk74);

    m_pUnk6C = new TUnk7F21171C();
    {
        TUnk7F21171CRecord oText;
        oText.m_pFont = a_rEntry.m_pFont;
        oText.m_wszText = a_rEntry.m_wszTitle;
        oText.m_fUnk24 = oText.m_pFont->GetWidth(oText.m_wszText, 1.0f);
        oText.m_oUnk20 = uiColour20;
        oText.m_oUnk14 = uiColour14;
        oText.m_oUnk18 = uiColour18;
        oText.m_oUnk1C = uiColour1C;
        oText.m_fUnk0C = a_rEntry.m_fUnk18;
        oText.m_fUnk10 = a_rEntry.m_fUnk1C;
        m_pUnk6C->Unk7F211828(&oText);
    }
    m_pUnk6C->SetAttachment(3, 3);
    m_pUnk6C->m_oText.SetUnk58(0);

    m_pUnk64 = new TUnk7F2AE5C0();
    m_pUnk64->Unk7F2AE640(a_rEntry.m_fUnk20, a_rEntry.m_pFont->GetLineHeight());
    m_pUnk64->SetAttachment(4, 4);
    m_pUnk64->m_iUnk3C = 0;
    m_pUnk64->AddChildTail(m_pUnk6C);
    m_pUnk64->AddChildTail(m_pUnk68);
    AddChildTail(m_pUnk64);
    Unk7F21130C(a_rEntry.m_iUnk2C, 0);
    m_pUnk6C->SetEnabled(TTRUE);
}

void TUnk7F2107E0::Unk7F21130C(TINT a_iValue, TINT a_iUnk)
{
    m_iValue = a_iValue;
    if (a_iValue == 0) {
        m_pUnk70->SetEnabled(1);
        m_pUnk74->SetEnabled(0);
        if (m_iUnk80 == 1)
            m_pUnk70->Unk7F211A80(1);
        if (a_iUnk == 1) {
            m_pUnk70->Unk11();
            m_pUnk74->Unk12();
        }
    } else if (a_iValue == 1) {
        m_pUnk70->SetEnabled(0);
        m_pUnk74->SetEnabled(1);
        if (m_iUnk80 == 1)
            m_pUnk74->Unk7F211A80(1);
        if (a_iUnk == 1) {
            m_pUnk70->Unk12();
            m_pUnk74->Unk11();
        }
    }
}

// ---- TUnk7F21171C: a menu entry with a text ----

// The colour's parts, 0 to 1 (each divided by the int 255, converted at run
// time).
void TUnkGUIElement::GetColour(TFLOAT *a_pfR, TFLOAT *a_pfG, TFLOAT *a_pfB, TFLOAT *a_pfA)
{
    TUINT32 uiColour = m_iUnk3C;
    TINT iMax = 0xFF;
    *a_pfR = (TFLOAT)(TINT)(uiColour >> 24) / (TFLOAT)iMax;
    *a_pfG = (TFLOAT)(TINT)((uiColour >> 16) & 0xFF) / (TFLOAT)iMax;
    *a_pfB = (TFLOAT)(TINT)((uiColour >> 8) & 0xFF) / (TFLOAT)iMax;
    *a_pfA = (TFLOAT)(TINT)(uiColour & 0xFF) / (TFLOAT)iMax;
}

void TUnkGUIElement::SetAlpha(TFLOAT a_fAlpha)
{
    TFLOAT fR, fG, fB, fA;
    GetColour(&fR, &fG, &fB, &fA);
    m_iUnk3C = Unk7F211480Colour(fR, fG, fB, a_fAlpha);
}

TFLOAT TUnkGUIElement::GetAlpha()
{
    TFLOAT fR, fG, fB, fA;
    GetColour(&fR, &fG, &fB, &fA);
    return fA;
}

void TUnkGUIElement::SetRGB(TFLOAT a_fR, TFLOAT a_fG, TFLOAT a_fB)
{
    TFLOAT fR, fG, fB, fA;
    GetColour(&fR, &fG, &fB, &fA);
    m_iUnk3C = Unk7F211480Colour(a_fR, a_fG, a_fB, fA);
}

// The selected text's shake: a random offset from -1 to 1 on each axis (the
// text's per-character callback).
void Unk7F211C00(void *a_pUnk, TFLOAT *a_pfX, TFLOAT *a_pfY)
{
    *a_pfX = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(-1.0f, 1.0f);
    *a_pfY = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(-1.0f, 1.0f);
}
TFLOAT Unk7F2AD200(void *a_pFont) __asm__("GetLinesMargin__9T2GUIFont");

TUnk7F21171C::TUnk7F21171C()
    : m_iUnkBC(0), m_iUnkC0(0), m_iUnkEC(0)
{
}

TUnk7F21171C::~TUnk7F21171C()
{
    TFree(m_oStyle.m_wszText);
}

// The style's assignment returns a copy (the original's stack copy of all
// 0x28 bytes, never used).
TUnk7F21171CStyle TUnk7F21171CStyle::operator=(const TUnk7F21171CRecord &a_rRecord)
{
    m_pFont = a_rRecord.m_pFont;
    TFree(m_wszText);
    m_wszText = TStringManager::String16Duplicate(a_rRecord.m_wszText, -1);
    m_fUnk08 = a_rRecord.m_fUnk08;
    m_fUnk0C = a_rRecord.m_fUnk0C;
    m_fUnk10 = a_rRecord.m_fUnk10;
    m_uiUnk14 = a_rRecord.m_oUnk14.m_uiValue;
    m_uiUnk18 = a_rRecord.m_oUnk18.m_uiValue;
    m_uiUnk1C = a_rRecord.m_oUnk1C.m_uiValue;
    m_uiUnk20 = a_rRecord.m_oUnk20.m_uiValue;
    m_fUnk24 = a_rRecord.m_fUnk24;
    return *this;
}

void TUnk7F21171C::Unk7F211828(const TUnk7F21171CRecord *a_pRecord)
{
    m_oStyle = *a_pRecord;
    TUnk7F2AE940 *pText = &m_oText;
    m_oStyle.m_fUnk24 = a_pRecord->m_fUnk24;
    pText->SetFont(m_oStyle.m_pFont, m_oStyle.m_fUnk24);
    pText->SetText(a_pRecord->m_wszText);
    pText->SetColour(a_pRecord->m_oUnk14.m_uiValue);
    pText->SetScale(a_pRecord->m_fUnk0C);
}

void TUnk7F21171C::SetText(const TWCHAR *a_wszText)
{
    TUnk7F2AE940 *pText = &m_oText;
    pText->m_iUnk5C = 1;
    pText->m_pUnk4C = (void *)a_wszText;
    TFree(m_oStyle.m_wszText);
    m_oStyle.m_wszText = TStringManager::String16Duplicate(a_wszText, -1);
}

void TUnk7F21171C::Unk11()
{
    if (m_bEnabled != 0) {
        TUnk7F2AE940 *pText = &m_oText;
        pText->SetScale(m_oStyle.m_fUnk10);
        m_oText.SetColour(m_iUnkC0 == 1 ? m_oStyle.m_uiUnk20 : m_oStyle.m_uiUnk14);
        m_oText.SetLayoutWidth(m_oStyle.m_fUnk24 * m_oStyle.m_fUnk10);
        m_iUnkBC = 1;
    }
}

void TUnk7F21171C::Unk12()
{
    TUnk7F2AE940 *pText = &m_oText;
    pText->SetScale(m_oStyle.m_fUnk0C);
    pText->SetLayoutWidth(m_oStyle.m_fUnk24);
    pText->m_iUnk3C = m_bEnabled == 1 ? m_oStyle.m_uiUnk18 : m_oStyle.m_uiUnk1C;
    m_iUnkBC = 0;
    m_iUnkC0 = 0;
}

void TUnk7F21171C::SetEnabled(TBOOL a_bEnabled)
{
    m_bEnabled = a_bEnabled;
    if (a_bEnabled == 1) {
        m_oText.m_iUnk3C = m_oStyle.m_uiUnk18;
        return;
    }
    m_oText.m_iUnk3C = m_oStyle.m_uiUnk1C;
}

void TUnk7F21171C::Unk7F211A80(TINT a_iUnk)
{
    m_iUnkC0 = a_iUnk;
    m_oText.m_iUnk3C = m_oStyle.m_uiUnk20;
}

void TUnk7F21171C::Render()
{
    TUnkGUIElement::Render();
    if (m_iUnkBC != 0 && m_iUnkEC == 0) {
        m_oText.Unk7F2AEAB8((void *)Unk7F211C00);
        return;
    }
    m_oText.Unk7F2AEAB8(TNULL);
}

TFLOAT TUnk7F21171C::Unk17()
{
    return Unk7F2AD200(m_oStyle.m_pFont) + m_oStyle.m_fUnk08;
}

TFLOAT TUnk7F21171C::Unk18()
{
    return Unk7F2AD200(m_oStyle.m_pFont) + m_oStyle.m_fUnk08;
}

TINT TUnk7F21171C::Unk16()
{
    return 1;
}

void TUnk7F21171C::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_oText.GetDimensions(a_rfWidth, a_rfHeight);
    a_rfWidth *= m_oStyle.m_fUnk10;
}

void TUnk7F21171C::SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_oText.SetLayoutWidth(a_fWidth * m_oStyle.m_fUnk10);
    TUnkGUIElement::SetDimensions(a_fWidth, a_fHeight);
}

void TUnk7F21171C::Unk13(TFLOAT a_fUnk)
{
    TUnk7F038B90::Unk13(a_fUnk);
}

// ---- three more menu entries: the small functions ----

TUnk7F2132F0::TUnk7F2132F0()
    : m_pUnk58(TNULL), m_pUnk5C(TNULL), m_pUnk60(TNULL), m_pUnk64(TNULL), m_pUnk68(TNULL), m_fUnk6C(0.0f), m_iUnk70(0),
      m_fAlpha(0.0f), m_uiColour(0xFF), m_iUnk84(0)
{
}

TUnk7F2132F0::~TUnk7F2132F0()
{
    TFree(m_wszText);
    TFree(m_wszText2);
    if (m_pUnk5C) {
        m_pUnk5C->RemoveFromParent();
        if (m_pUnk5C)
            delete m_pUnk5C;
        m_pUnk5C = TNULL;
    }
    if (m_pUnk60) {
        m_pUnk60->RemoveFromParent();
        if (m_pUnk60)
            delete m_pUnk60;
        m_pUnk60 = TNULL;
    }
    if (m_pUnk68) {
        m_pUnk68->RemoveFromParent();
        if (m_pUnk68)
            delete m_pUnk68;
        m_pUnk68 = TNULL;
    }
    if (m_pUnk64) {
        m_pUnk64->RemoveFromParent();
        if (m_pUnk64)
            delete m_pUnk64;
        m_pUnk64 = TNULL;
    }
    if (m_pUnk58) {
        m_pUnk58->RemoveFromParent();
        if (m_pUnk58)
            delete m_pUnk58;
        m_pUnk58 = TNULL;
    }
}

// 26 instructions off: the original stores the first record's default colours
// through the record's address register, like plain TUINT32 fields, and the
// second record's through the stack pointer, like TColor fields (one record of
// each kind matches).
void TUnk7F2132F0::Init(const TUnk7F2132F0Record *a_pRecord)
{
    m_wszText = TStringManager::String16Duplicate(a_pRecord->m_wszText, -1);
    m_wszText2 = TStringManager::String16Duplicate(a_pRecord->m_wszText2, -1);
    TUnk8019565C3C *pColours = TUnk8019565C::ms_pSingleton->m_pUnk3C;
    m_fUnk6C = a_pRecord->m_fUnk20;
    TUINT32 uiSelected = Unk7F211480Colour(pColours->m_fUnk34, pColours->m_fUnk38, pColours->m_fUnk3C, 1.0f);
    m_uiColour = Unk7F211480Colour(pColours->m_fUnk28, pColours->m_fUnk2C, pColours->m_fUnk30, 1.0f);
    m_fAlpha = a_pRecord->m_fAlpha;
    TFLOAT fWidth = a_pRecord->m_fWidth;
    TFLOAT fHeight = a_pRecord->m_pFont->GetLineHeight();

    m_pUnk64 = new TUnk7F21171C();
    TUnk7F21171CRecord oText;
    oText.m_pFont = a_pRecord->m_pFont;
    oText.m_wszText = m_wszText;
    oText.m_fUnk24 = a_pRecord->m_pFont->GetWidth(a_pRecord->m_wszText, 1.0f);
    oText.m_oUnk14 = a_pRecord->m_uiUnk10;
    oText.m_oUnk18 = a_pRecord->m_uiUnk0C;
    oText.m_oUnk1C = m_uiColour;
    oText.m_oUnk20 = uiSelected;
    oText.m_fUnk0C = a_pRecord->m_fScale;
    oText.m_fUnk10 = a_pRecord->m_fScaleSelected;
    m_pUnk64->Unk7F211828(&oText);
    m_pUnk64->SetAttachment(3, 3);
    m_pUnk64->SetDimensions(oText.m_fUnk24, oText.m_pFont->GetLineHeight());
    m_pUnk64->SetEnabled(TTRUE);
    m_pUnk64->m_iUnkEC = 1;

    m_pUnk68 = new TUnk7F21171C();
    TUnk7F21171CRecord oText2;
    oText2.m_pFont = a_pRecord->m_pFont2;
    oText2.m_wszText = m_wszText2;
    oText2.m_fUnk24 = a_pRecord->m_pFont2->GetWidth(a_pRecord->m_wszText2, 1.0f);
    oText2.m_oUnk14 = a_pRecord->m_uiUnk10;
    oText2.m_oUnk18 = a_pRecord->m_uiUnk0C;
    oText2.m_oUnk1C = m_uiColour;
    oText2.m_oUnk20 = uiSelected;
    oText2.m_fUnk0C = a_pRecord->m_fScale;
    oText2.m_fUnk10 = a_pRecord->m_fScaleSelected;
    m_pUnk68->Unk7F211828(&oText2);
    m_pUnk68->SetAttachment(8, 6);
    m_pUnk68->SetDimensions(oText2.m_fUnk24, oText2.m_pFont->GetLineHeight());
    m_pUnk68->SetEnabled(TTRUE);
    m_pUnk68->m_iUnkEC = 1;

    if (a_pRecord->m_pSection) {
        m_pUnk5C = new TUnk7F2AE5C0();
        m_pUnk5C->Unk7F2AE640(a_pRecord->m_pSection->GetWidth(), a_pRecord->m_pSection->GetHeight());
        m_pUnk5C->Unk7F2AE710(a_pRecord->m_pSection);
        m_pUnk5C->SetAttachment(4, 4);
        m_pUnk5C->m_uiFlags |= 1;
        m_pUnk5C->m_oTransform.Scale(0.75f, 0.75f);
        m_pUnk60 = new TUnk7F2AE5C0();
        m_pUnk60->Unk7F2AE640(a_pRecord->m_pSection->GetWidth(), a_pRecord->m_pSection->GetHeight());
        m_pUnk60->SetAttachment(8, 6);
        m_pUnk60->m_iUnk3C = 0;
        m_pUnk60->m_uiFlags |= 1;
        m_pUnk60->m_oTransform.Scale(0.75f, 0.75f);
    }

    m_pUnk58 = new TUnk7F2AE5C0();
    m_pUnk58->Unk7F2AE640(fWidth, fHeight);
    m_pUnk58->SetAttachment(4, 4);
    m_pUnk58->m_iUnk3C = 0;
    m_pUnk58->m_uiFlags |= 1;
    if (m_pUnk60) {
        m_pUnk60->AddChildTail(m_pUnk5C);
        m_pUnk68->AddChildTail(m_pUnk60);
    }
    m_pUnk64->AddChildTail(m_pUnk68);
    m_pUnk58->AddChildTail(m_pUnk64);
    AddChildTail(m_pUnk58);
}

void TUnk7F2132F0::Unk11()
{
    TUnk7F038B90::Unk11();
    m_iUnk70 = 1;
    m_pUnk64->Unk11();
    m_pUnk68->Unk11();
    m_pUnk64->SetAlpha(1.0f);
    m_pUnk68->SetAlpha(1.0f);
    if (m_pUnk5C) {
        m_pUnk5C->m_iUnk3C = -1;
        m_pUnk5C->SetAlpha(1.0f);
        m_iUnk84 = 1;
    }
}

void TUnk7F2132F0::Unk12()
{
    TUnk7F038B90::Unk12();
    m_iUnk70 = 0;
    m_pUnk64->Unk12();
    m_pUnk68->Unk12();
    m_pUnk64->SetAlpha(m_fAlpha);
    m_pUnk68->SetAlpha(m_fAlpha);
    if (m_pUnk5C) {
        m_pUnk5C->m_iUnk3C = m_uiColour;
        m_pUnk5C->SetAlpha(m_fAlpha);
        Unk7F213DBC();
    }
}

void TUnk7F2132F0::SetEnabled(TBOOL a_bEnabled)
{
    m_bEnabled = a_bEnabled;
    m_pUnk64->SetEnabled(a_bEnabled);
    m_pUnk68->SetEnabled(a_bEnabled);
}

void TUnk7F2132F0::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_pUnk58->GetDimensions(a_rfWidth, a_rfHeight);
}

void TUnk7F2132F0::Unk13(TFLOAT a_fDeltaTime)
{
    TUnk7F038B90::Unk13(a_fDeltaTime);
    if (m_pUnk5C && m_iUnk84 == 1)
        Unk7F213D78(a_fDeltaTime);
}

void TUnk7F2132F0::Unk7F213D78(TFLOAT a_fDeltaTime)
{
    m_pUnk5C->m_oTransform.Rotate(TUnk8019565C::ms_pSingleton->m_pUnk3C->m_fUnk7C * a_fDeltaTime * 0.017453294f);
}

void TUnk7F2132F0::Unk7F213DBC()
{
    m_iUnk84 = 0;
    m_pUnk5C->m_oTransform.SetIdentity();
    m_pUnk5C->m_oTransform.Scale(0.75f, 0.75f);
}

void TUnk7F2132F0::Render() { TUnkGUIElement::Render(); }
TINT TUnk7F2132F0::Unk14(const TUINT32 *a_puiFlags) { return TUnk7F038B90::Unk14(a_puiFlags); }
TFLOAT TUnk7F2132F0::Unk17() { return m_fUnk6C; }
TFLOAT TUnk7F2132F0::Unk18() { return m_fUnk6C; }

TUnk7F211DF8::TUnk7F211DF8()
    : m_pUnk64(TNULL), m_pUnk68(TNULL), m_pUnk6C(TNULL), m_pUnk70(TNULL), m_pUnk74(TNULL), m_pUnk78(TNULL),
      m_pUnk7C(TNULL), m_pUnk80(TNULL), m_pUnk84(TNULL), m_pUnk88(TNULL), m_fUnk8C(0.0f), m_fUnk90(0.0f),
      m_iUnk94(0), m_fAlpha(0.0f), m_pUnk9C(TNULL), m_pUnkA0(TNULL), m_fScale(1.0f), m_iGrowing(1), m_iPulsing(0),
      m_iUnkB8(1)
{
}

void TUnk7F211DF8::Unk7F2121AC(const TUnk7F1D7E78 *a_pRecord)
{
    m_wszUnkA4 = TStringManager::String16Duplicate(a_pRecord->m_wsz30, -1);
    m_wszUnkA8 = TStringManager::String16Duplicate(a_pRecord->m_wsz34, -1);
    m_fAlpha = a_pRecord->m_f58;
    TFLOAT fWidth = a_pRecord->m_f48;
    TFLOAT fHeight = a_pRecord->m_p08->GetLineHeight() * a_pRecord->m_f54 + a_pRecord->m_f64;

    TUnk7F211560Record oBar;
    oBar.m_pMaterial = a_pRecord->m_p10;
    oBar.m_uiColour = a_pRecord->m_ui2C;
    oBar.m_fWidth = fWidth;
    oBar.m_fHeight = fHeight;
    Unk7F211560(&oBar);
    m_fUnk8C = a_pRecord->m_f4C;
    m_fUnk90 = a_pRecord->m_f50;

    m_pUnk68 = new TUnk7F2AE5C0();
    m_pUnk68->Unk7F2AE640(fWidth * TUnk8019565C::ms_pSingleton->m_pUnk3C->m_fUnk68, fHeight);
    m_pUnk68->SetAttachment(3, 3);
    m_pUnk68->m_iUnk3C = 0;
    m_pUnk68->m_uiFlags |= 1;

    m_pUnk84 = new TUnk7F21171C();
    TUnk7F21171CRecord oText;
    oText.m_pFont = a_pRecord->m_p08;
    oText.m_wszText = m_wszUnkA4;
    oText.m_fUnk24 = a_pRecord->m_p08->GetWidth(a_pRecord->m_wsz30, 1.0f);
    TFLOAT fHalf = fHeight * 0.5f;
    oText.m_oUnk20 = a_pRecord->m_ui28;
    oText.m_oUnk14 = a_pRecord->m_ui20;
    oText.m_oUnk1C = a_pRecord->m_ui1C;
    oText.m_fUnk0C = a_pRecord->m_f5C;
    oText.m_fUnk10 = a_pRecord->m_f60;
    oText.m_oUnk18 = a_pRecord->m_ui1C;
    m_pUnk84->Unk7F211828(&oText);
    m_pUnk84->SetAttachment(3, 3);
    m_pUnk84->SetEnabled(TTRUE);
    m_pUnk84->m_oTransform.Scale(a_pRecord->m_f54, a_pRecord->m_f54);
    m_pUnk84->m_iUnkEC = 1;

    m_pUnk6C = new TUnk7F2AE5C0();
    m_pUnk6C->Unk7F2AE640(fHeight, fHeight);
    m_pUnk6C->Unk7F2AE710(a_pRecord->m_p14);
    m_pUnk6C->SetAttachment(5, 5);
    m_pUnk6C->m_uiFlags |= 1;
    m_pUnk68->AddChildTail(m_pUnk84);
    m_pUnk68->AddChildTail(m_pUnk6C);

    TFLOAT fRight = fWidth * (1.0f - TUnk8019565C::ms_pSingleton->m_pUnk3C->m_fUnk68);
    m_pUnk70 = new TUnk7F2AE5C0();
    m_pUnk70->Unk7F2AE640(fRight, fHeight);
    m_pUnk70->SetAttachment(5, 5);
    m_pUnk70->m_iUnk3C = 0;
    m_pUnk70->m_uiFlags |= 1;
    m_pUnk74 = new TUnk7F2AE5C0();
    m_pUnk74->Unk7F2AE640(fRight, fHalf);
    m_pUnk74->SetAttachment(1, 1);
    m_pUnk74->m_iUnk3C = 0;
    m_pUnk74->m_uiFlags |= 1;
    m_pUnk78 = new TUnk7F2AE5C0();
    m_pUnk78->Unk7F2AE640(fRight, fHalf);
    m_pUnk78->SetAttachment(7, 7);
    m_pUnk78->m_iUnk3C = 0;
    m_pUnk78->m_uiFlags |= 1;

    m_pUnk88 = new TUnk7F21171C();
    TUnk7F21171CRecord oText2;
    oText2.m_pFont = a_pRecord->m_p04;
    oText2.m_wszText = m_wszUnkA8;
    oText2.m_fUnk24 = a_pRecord->m_p04->GetWidth(a_pRecord->m_wsz34, 1.0f);
    oText2.m_oUnk20 = a_pRecord->m_ui28;
    oText2.m_oUnk14 = a_pRecord->m_ui20;
    oText2.m_oUnk1C = a_pRecord->m_ui1C;
    oText2.m_fUnk0C = a_pRecord->m_f5C;
    oText2.m_fUnk10 = a_pRecord->m_f60;
    oText2.m_oUnk18 = a_pRecord->m_ui1C;
    m_pUnk88->Unk7F211828(&oText2);
    m_pUnk88->SetAttachment(0, 0);
    m_pUnk88->SetEnabled(TTRUE);
    m_pUnk88->m_oText.SetUnk58(0);
    m_pUnk88->m_iUnkEC = 1;

    m_pUnk7C = new TUnk7F2132F0();
    TUnk7F2132F0Record oSub;
    oSub.m_pSection = a_pRecord->m_p18;
    oSub.m_pFont = a_pRecord->m_p08;
    oSub.m_pFont2 = a_pRecord->m_p0C;
    oSub.m_uiUnk0C = a_pRecord->m_ui1C;
    oSub.m_uiUnk10 = a_pRecord->m_ui24;
    oSub.m_wszText = a_pRecord->m_wsz38;
    oSub.m_wszText2 = a_pRecord->m_wsz3C;
    oSub.m_fWidth = fRight * 0.35f;
    oSub.m_fAlpha = a_pRecord->m_f58;
    m_pUnk7C->Init(&oSub);
    m_pUnk7C->SetAttachment(3, 3);
    m_pUnk7C->SetDimensions(oSub.m_fWidth, fHalf);
    m_pUnk7C->m_uiFlags |= 1;

    m_pUnk80 = new TUnk7F2132F0();
    TUnk7F2132F0Record oSub2;
    oSub2.m_pFont = a_pRecord->m_p08;
    oSub2.m_pFont2 = a_pRecord->m_p0C;
    oSub2.m_uiUnk0C = a_pRecord->m_ui1C;
    oSub2.m_uiUnk10 = a_pRecord->m_ui28;
    oSub2.m_wszText = a_pRecord->m_wsz40;
    oSub2.m_wszText2 = a_pRecord->m_wsz44;
    oSub2.m_fWidth = fRight * 0.65f;
    oSub2.m_fAlpha = a_pRecord->m_f58;
    m_pUnk80->Init(&oSub2);
    m_pUnk80->SetAttachment(5, 5);
    m_pUnk80->SetDimensions(oSub2.m_fWidth, fHalf);
    m_pUnk80->m_uiFlags |= 1;

    m_pUnk78->AddChildTail(m_pUnk7C);
    m_pUnk78->AddChildTail(m_pUnk80);
    m_pUnk74->AddChildTail(m_pUnk88);
    m_pUnk70->AddChildTail(m_pUnk78);
    m_pUnk70->AddChildTail(m_pUnk74);
    T2GUITransform *pTransform = &m_pUnk70->m_oTransform;
    pTransform->m_aVectors[2].x += TUnk8019565C::ms_pSingleton->m_pUnk3C->m_fUnk64;

    m_pUnk64 = new TUnk7F2AE5C0();
    m_pUnk64->Unk7F2AE640(fWidth, fHeight);
    m_pUnk64->SetAttachment(4, 4);
    m_pUnk64->m_iUnk3C = 0;
    m_pUnk64->m_uiFlags |= 1;
    m_pUnk9C = new TUnk7F2AE5C0();
    m_pUnk9C->Unk7F2AE640(fWidth * 1.2f, fHeight * 1.5f);
    m_pUnk9C->SetAttachment(4, 4);
    m_pUnk9C->m_iUnk3C = 0;
    m_pUnk9C->m_uiFlags |= 1;

    m_pUnkA0 = new TUnk7F21A4EC(0xFFFFFF7F, 0xFF, 1, 1, (const TCHAR **)lbl_800A5004);
    m_pUnkA0->m_fUnkA8 = TUnk8019565C::ms_pSingleton->m_pUnk3C->m_fUnk84;
    TUnk8019565C3C *pColours = TUnk8019565C::ms_pSingleton->m_pUnk3C;
    m_pUnkA0->SetColourB(Unk7F211480Colour(pColours->m_afUnk88[0], pColours->m_afUnk88[1], pColours->m_afUnk88[2], 1.0f));
    m_pUnk9C->AddChildTail(m_pUnkA0);
    m_pUnk64->AddChildTail(m_pUnk68);
    m_pUnk64->AddChildTail(m_pUnk70);
    AddChildTail(m_pUnk9C);
    AddChildTail(m_pUnk64);
    SetEnabled(TTRUE);
    m_uiFlags |= 1;

    TFLOAT fScale = TUnk8019565C::ms_pSingleton->m_pUnk3C->m_fUnk5C;
    m_oTransform.Scale(fScale, fScale);
    TFLOAT fFrameWidth, fFrameHeight;
    m_pUnk9C->GetDimensions(fFrameWidth, fFrameHeight);
    SetDimensions(fFrameWidth * fScale, fFrameHeight * fScale);
}

TUnk7F211DF8::~TUnk7F211DF8()
{
    TFree(m_wszUnkA4);
    TFree(m_wszUnkA8);
    if (m_pUnkA0) {
        m_pUnkA0->RemoveFromParent();
        if (m_pUnkA0)
            delete m_pUnkA0;
        m_pUnkA0 = TNULL;
    }
    if (m_pUnk9C) {
        m_pUnk9C->RemoveFromParent();
        if (m_pUnk9C)
            delete m_pUnk9C;
        m_pUnk9C = TNULL;
    }
    if (m_pUnk84) {
        m_pUnk84->RemoveFromParent();
        if (m_pUnk84)
            delete m_pUnk84;
        m_pUnk84 = TNULL;
    }
    if (m_pUnk6C) {
        m_pUnk6C->RemoveFromParent();
        if (m_pUnk6C)
            delete m_pUnk6C;
        m_pUnk6C = TNULL;
    }
    if (m_pUnk68) {
        m_pUnk68->RemoveFromParent();
        if (m_pUnk68)
            delete m_pUnk68;
        m_pUnk68 = TNULL;
    }
    if (m_pUnk7C) {
        m_pUnk7C->RemoveFromParent();
        if (m_pUnk7C)
            delete m_pUnk7C;
        m_pUnk7C = TNULL;
    }
    if (m_pUnk80) {
        m_pUnk80->RemoveFromParent();
        if (m_pUnk80)
            delete m_pUnk80;
        m_pUnk80 = TNULL;
    }
    if (m_pUnk78) {
        m_pUnk78->RemoveFromParent();
        if (m_pUnk78)
            delete m_pUnk78;
        m_pUnk78 = TNULL;
    }
    if (m_pUnk88) {
        m_pUnk88->RemoveFromParent();
        if (m_pUnk88)
            delete m_pUnk88;
        m_pUnk88 = TNULL;
    }
    if (m_pUnk74) {
        m_pUnk74->RemoveFromParent();
        if (m_pUnk74)
            delete m_pUnk74;
        m_pUnk74 = TNULL;
    }
    if (m_pUnk70) {
        m_pUnk70->RemoveFromParent();
        if (m_pUnk70)
            delete m_pUnk70;
        m_pUnk70 = TNULL;
    }
    if (m_pUnk64) {
        m_pUnk64->RemoveFromParent();
        if (m_pUnk64)
            delete m_pUnk64;
        m_pUnk64 = TNULL;
    }
}

void TUnk7F211DF8::Unk11()
{
    m_pUnk9C->RemoveFromParent();
    AddChildTail(m_pUnk9C);
    TUnk7F211480::Unk11();
    m_pUnk64->RemoveFromParent();
    AddChildTail(m_pUnk64);
    m_iUnk94 = 1;
    m_pUnk84->Unk11();
    m_pUnk88->Unk11();
    m_pUnk7C->Unk11();
    m_pUnk80->Unk11();
    m_pUnkA0->SetColourA(0xFFFFFFFF);
    m_pUnkA0->Unk7F21B3A4(1.0f);
    m_pUnk84->SetAlpha(1.0f);
    m_pUnk6C->SetAlpha(1.0f);
    m_pUnk88->SetAlpha(1.0f);
    m_pUnk7C->SetAlpha(1.0f);
    m_pUnk80->SetAlpha(1.0f);
    m_iPulsing = 1;
}

void TUnk7F211DF8::Unk12()
{
    TUnk7F211480::Unk12();
    m_iUnk94 = 0;
    m_pUnk84->Unk12();
    m_pUnk88->Unk12();
    m_pUnk7C->Unk12();
    m_pUnk80->Unk12();
    TFLOAT fFrameAlpha = 0.5f;
    m_pUnkA0->SetColourA(0xFFFFFF7F);
    m_pUnkA0->Unk7F21B3A4(fFrameAlpha);
    m_pUnk84->SetAlpha(m_fAlpha);
    m_pUnk6C->SetAlpha(m_fAlpha);
    m_pUnk88->SetAlpha(m_fAlpha);
    m_pUnk7C->SetAlpha(m_fAlpha);
    m_pUnk80->SetAlpha(m_fAlpha);
    Unk7F213190();
}

void TUnk7F211DF8::SetEnabled(TBOOL a_bEnabled)
{
    TUnk7F211480::SetEnabled(a_bEnabled);
    m_pUnk84->SetEnabled(a_bEnabled);
    m_pUnk88->SetEnabled(a_bEnabled);
    m_pUnk7C->SetEnabled(a_bEnabled);
    m_pUnk80->SetEnabled(a_bEnabled);
}

void TUnk7F211DF8::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    TFLOAT fWidth, fHeight;
    m_pUnk9C->GetDimensions(fWidth, fHeight);
    a_rfWidth = fWidth * TUnk8019565C::ms_pSingleton->m_pUnk3C->m_fUnk5C;
    a_rfHeight = fHeight * TUnk8019565C::ms_pSingleton->m_pUnk3C->m_fUnk5C;
}

void TUnk7F211DF8::Unk13(TFLOAT a_fDeltaTime)
{
    TUnk7F211480::Unk13(a_fDeltaTime);
    m_pUnk7C->Unk13(a_fDeltaTime);
    m_pUnk80->Unk13(a_fDeltaTime);
    if (m_iPulsing == 1)
        Unk7F213088(a_fDeltaTime);
}

void TUnk7F211DF8::Unk7F212F4C(const TWCHAR *a_wszText)
{
    m_pUnk88->SetText(a_wszText);
    TFLOAT fWidth, fHeight;
    m_pUnk88->GetDimensions(fWidth, fHeight);
    m_pUnk88->SetDimensions(m_pUnk88->m_oStyle.m_pFont->GetWidth(a_wszText, 1.0f) *
                                TUnk8019565C::ms_pSingleton->m_pUnk3C->m_fUnk5C,
                            fHeight * TUnk8019565C::ms_pSingleton->m_pUnk3C->m_fUnk5C);
}

void TUnk7F211DF8::Unk7F212FF4(TINT a_iUnk)
{
    if (a_iUnk != 1) {
        m_pUnk6C->RemoveFromParent();
        m_pUnk78->RemoveFromParent();
        m_pUnk7C->SetEnabled(TFALSE);
        m_pUnk80->SetEnabled(TFALSE);
    }
}

void TUnk7F211DF8::Unk7F213088(TFLOAT a_fDeltaTime)
{
    if (m_iUnkB8 == 1 && m_iGrowing == 0 && m_fScale < TUnk8019565C::ms_pSingleton->m_pUnk3C->m_fUnk78)
        return;
    if (m_iGrowing == 1)
        m_fScale += a_fDeltaTime * TUnk8019565C::ms_pSingleton->m_pUnk3C->m_fUnk6C;
    else
        m_fScale -= a_fDeltaTime * TUnk8019565C::ms_pSingleton->m_pUnk3C->m_fUnk6C;
    if (!(m_fScale <= TUnk8019565C::ms_pSingleton->m_pUnk3C->m_fUnk74))
        m_iGrowing = 0;
    if (!(m_fScale >= TUnk8019565C::ms_pSingleton->m_pUnk3C->m_fUnk70))
        m_iGrowing = 1;
    TMath::Clip(m_fScale, TUnk8019565C::ms_pSingleton->m_pUnk3C->m_fUnk70, TUnk8019565C::ms_pSingleton->m_pUnk3C->m_fUnk74);
    Unk7F2131D8(m_fScale);
}

void TUnk7F211DF8::Unk7F213190()
{
    m_iPulsing = 0;
    m_iGrowing = 1;
    m_fScale = TUnk8019565C::ms_pSingleton->m_pUnk3C->m_fUnk5C;
    Unk7F2131D8(m_fScale);
}

void TUnk7F211DF8::Unk7F2131D8(TFLOAT a_fScale)
{
    T2GUITransform *pTransform = &m_oTransform;
    TFLOAT fX = pTransform->m_aVectors[2].x;
    TFLOAT fY = pTransform->m_aVectors[2].y;
    m_oTransform.SetIdentity();
    pTransform->m_aVectors[2].x = fX;
    pTransform->m_aVectors[2].y = fY;
    pTransform->Scale(a_fScale, a_fScale);
}

void TUnk7F211DF8::Render() { TUnk7F211480::Render(); }
TINT TUnk7F211DF8::Unk14(const TUINT32 *a_puiFlags) { return TUnk7F038B90::Unk14(a_puiFlags); }
TFLOAT TUnk7F211DF8::Unk17() { return m_fUnk8C; }
TFLOAT TUnk7F211DF8::Unk18() { return m_fUnk90; }

TUnk7F213EE8::TUnk7F213EE8()
{
    m_pUnk64 = TNULL;
    m_pUnk68 = TNULL;
    m_pUnk6C = TNULL;
    m_pUnk70 = TNULL;
    m_pUnk74 = TNULL;
    m_pUnk78 = TNULL;
    m_pUnk7C = TNULL;
    m_pUnk80 = TNULL;
    m_pUnk84 = TNULL;
    m_pUnk88 = TNULL;
    m_fUnk8C = 0.0f;
    m_iUnk90 = 0;
    m_fUnk94 = 0.0f;
    m_fUnk98 = 0.0f;
    m_fValue = 0.0f;
}

TUnk7F213EE8::~TUnk7F213EE8()
{
    if (m_pUnk84) {
        m_pUnk84->RemoveFromParent();
        if (m_pUnk84)
            delete m_pUnk84;
        m_pUnk84 = TNULL;
    }
    if (m_pUnk88) {
        m_pUnk88->RemoveFromParent();
        if (m_pUnk88)
            delete m_pUnk88;
        m_pUnk88 = TNULL;
    }
    if (m_pUnk7C) {
        m_pUnk7C->RemoveFromParent();
        if (m_pUnk7C)
            delete m_pUnk7C;
        m_pUnk7C = TNULL;
    }
    if (m_pUnk80) {
        m_pUnk80->RemoveFromParent();
        if (m_pUnk80)
            delete m_pUnk80;
        m_pUnk80 = TNULL;
    }
    if (m_pUnk78) {
        m_pUnk78->RemoveFromParent();
        if (m_pUnk78)
            delete m_pUnk78;
        m_pUnk78 = TNULL;
    }
    if (m_pUnk70) {
        m_pUnk70->RemoveFromParent();
        if (m_pUnk70)
            delete m_pUnk70;
        m_pUnk70 = TNULL;
    }
    if (m_pUnk74) {
        m_pUnk74->RemoveFromParent();
        if (m_pUnk74)
            delete m_pUnk74;
        m_pUnk74 = TNULL;
    }
    if (m_pUnk68) {
        m_pUnk68->RemoveFromParent();
        if (m_pUnk68)
            delete m_pUnk68;
        m_pUnk68 = TNULL;
    }
    if (m_pUnk6C) {
        m_pUnk6C->RemoveFromParent();
        if (m_pUnk6C)
            delete m_pUnk6C;
        m_pUnk6C = TNULL;
    }
    if (m_pUnk64) {
        m_pUnk64->RemoveFromParent();
        if (m_pUnk64)
            delete m_pUnk64;
        m_pUnk64 = TNULL;
    }
    TFree(m_pUnkB4);
}

void TUnk7F213EE8::Init(const TUnk7F213EE8Record *a_pRecord)
{
    TFLOAT fHeight = a_pRecord->m_pFont->GetLineHeight() * a_pRecord->m_fScale;
    m_pFont = a_pRecord->m_pFont;
    m_iUnkAC = a_pRecord->m_oUnk24.m_uiValue;
    m_iUnkB0 = a_pRecord->m_oUnk1C.m_uiValue;
    TUnk7F211560Record oBar;
    oBar.m_pMaterial = a_pRecord->m_pSection00;
    oBar.m_uiColour = a_pRecord->m_oUnk28.m_uiValue;
    oBar.m_fWidth = a_pRecord->m_fUnk30;
    oBar.m_fHeight = fHeight;
    Unk7F211560(&oBar);
    m_pUnkB4 = TStringManager::String16Duplicate(a_pRecord->m_wszLabel, -1);
    m_fUnk8C = a_pRecord->m_fUnk14;

    m_pUnk80 = new TUnk7F038C88();
    m_pUnk80->SetSize(a_pRecord->m_pSection08->GetWidth(), a_pRecord->m_pSection08->GetHeight());
    m_pUnk80->SetSection(a_pRecord->m_pSection08);
    m_pUnk80->SetEnabled(TTRUE);
    m_pUnk80->RemoveFromParent();
    m_pUnk80->SetAttachment(4, 4);

    if (a_pRecord->m_pSection0C && a_pRecord->m_pSection10) {
        m_pUnk84 = new TUnk7F038C88();
        m_pUnk84->SetSize(a_pRecord->m_pSection0C->GetWidth(), a_pRecord->m_pSection0C->GetHeight());
        m_pUnk84->SetSection(a_pRecord->m_pSection0C);
        m_pUnk84->SetEnabled(TTRUE);
        m_pUnk88 = new TUnk7F038C88();
        m_pUnk88->SetSize(a_pRecord->m_pSection10->GetWidth(), a_pRecord->m_pSection10->GetHeight());
        m_pUnk88->SetSection(a_pRecord->m_pSection10);
        m_pUnk88->SetEnabled(TTRUE);
        m_pUnk84->RemoveFromParent();
        m_pUnk84->SetAttachment(3, 5);
        m_pUnk88->RemoveFromParent();
        m_pUnk88->SetAttachment(5, 3);
        m_pUnk80->AddChildTail(m_pUnk84);
        m_pUnk80->AddChildTail(m_pUnk88);
    }

    m_pUnk7C = new TUnk7F038C88();
    m_pUnk7C->SetSize(a_pRecord->m_pSection04->GetWidth(), a_pRecord->m_pSection04->GetHeight());
    m_pUnk7C->SetSection(a_pRecord->m_pSection04);
    m_pUnk7C->SetEnabled(TTRUE);
    m_pUnk7C->RemoveFromParent();
    m_pUnk7C->SetAttachment(3, 4);

    TFLOAT fTrackWidth, fTrackHeight;
    m_pUnk80->GetPicture()->GetDimensions(fTrackWidth, fTrackHeight);
    TFLOAT fKnobWidth, fKnobHeight;
    m_pUnk7C->GetPicture()->GetDimensions(fKnobWidth, fKnobHeight);
    m_fUnk94 = fTrackWidth;
    m_fUnk98 = fKnobHeight;
    if (a_pRecord->m_fUnk30 != -1.0f) {
        m_pUnk80->GetPicture()->SetDimensions(a_pRecord->m_fUnk2C, fTrackHeight);
        m_fUnk94 = a_pRecord->m_fUnk2C;
    }

    TFLOAT fLeftWidth, fLeftHeight;
    m_pUnk84->GetDimensions(fLeftWidth, fLeftHeight);
    TFLOAT fRightWidth, fRightHeight;
    m_pUnk88->GetDimensions(fRightWidth, fRightHeight);
    TFLOAT fWidth, fBarHeight;
    m_pUnk80->GetDimensions(fWidth, fBarHeight);

    m_pUnk78 = new TUnk7F2AE5C0();
    m_pUnk78->Unk7F2AE640(fLeftWidth + fWidth + fRightWidth, m_fUnk98);
    TFLOAT fKnobStart = 0.0f;
    m_pUnk78->SetAttachment(3, 3);
    m_pUnk78->m_uiFlags |= 1;
    m_pUnk78->m_iUnk3C = 0;
    m_pUnk78->AddChildTail(m_pUnk80);
    m_pUnk80->AddChildTail(m_pUnk7C);
    m_fUnk9C = fKnobStart;
    m_fUnkA0 = fWidth;

    TFLOAT fLabelWidth = a_pRecord->m_fUnk30 * TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk08;
    m_pUnk68 = new TUnk7F2AE5C0();
    m_pUnk68->Unk7F2AE640(fLabelWidth, fHeight);
    m_pUnk68->m_iUnk3C = 0;
    m_pUnk68->SetAttachment(3, 3);
    m_pUnk68->m_uiFlags |= 1;

    m_pUnk70 = new TUnk7F21171C();
    {
        TUnk7F21171CRecord oText;
        oText.m_pFont = a_pRecord->m_pFont;
        oText.m_wszText = m_pUnkB4;
        oText.m_fUnk24 = a_pRecord->m_pFont->GetWidth(m_pUnkB4, 1.0f);
        oText.m_oUnk20 = a_pRecord->m_oUnk24;
        oText.m_oUnk14 = a_pRecord->m_oUnk18;
        oText.m_oUnk18 = a_pRecord->m_oUnk1C;
        oText.m_oUnk1C = a_pRecord->m_oUnk20;
        oText.m_fUnk0C = a_pRecord->m_fUnk44;
        oText.m_fUnk10 = a_pRecord->m_fScale;
        m_pUnk70->Unk7F211828(&oText);
        m_pUnk70->SetAttachment(3, 3);
        m_pUnk70->SetDimensions(oText.m_fUnk24 * a_pRecord->m_fScale, a_pRecord->m_pFont->GetLineHeight());
    }
    m_pUnk70->m_oText.SetUnk58(0);
    m_pUnk68->AddChildTail(m_pUnk70);

    m_pUnk6C = new TUnk7F2AE5C0();
    m_pUnk6C->Unk7F2AE640(a_pRecord->m_fUnk30 * (1.0f - TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk08), fHeight);
    m_pUnk6C->m_iUnk3C = 0;
    m_pUnk6C->SetAttachment(5, 5);
    m_pUnk6C->m_uiFlags |= 1;
    Unk7F0124B0(m_wszValue, 0x40, 0x117, PPropertyValue((TINT)(m_fValue * 100.0f)));

    m_pUnk74 = new TUnk7F21171C();
    {
        TUnk7F21171CRecord oText;
        oText.m_pFont = a_pRecord->m_pFont;
        oText.m_wszText = m_wszValue;
        oText.m_fUnk24 = a_pRecord->m_fUnk34;
        oText.m_oUnk20 = a_pRecord->m_oUnk24;
        oText.m_oUnk14 = a_pRecord->m_oUnk18;
        oText.m_oUnk18 = a_pRecord->m_oUnk1C;
        oText.m_oUnk1C = a_pRecord->m_oUnk20;
        oText.m_fUnk0C = a_pRecord->m_fUnk44;
        oText.m_fUnk10 = a_pRecord->m_fScale;
        m_pUnk74->Unk7F211828(&oText);
        m_pUnk74->SetAttachment(5, 5);
        m_pUnk74->SetDimensions(oText.m_fUnk24 * a_pRecord->m_fScale, a_pRecord->m_pFont->GetLineHeight());
    }
    m_pUnk6C->AddChildTail(m_pUnk78);
    m_pUnk6C->AddChildTail(m_pUnk74);

    m_pUnk64 = new TUnk7F2AE5C0();
    m_pUnk64->Unk7F2AE640(a_pRecord->m_fUnk30, fHeight);
    m_pUnk64->SetAttachment(4, 4);
    m_pUnk64->m_uiFlags |= 1;
    m_pUnk64->m_iUnk3C = 0;
    m_pUnk64->AddChildTail(m_pUnk68);
    m_pUnk64->AddChildTail(m_pUnk6C);
    AddChildTail(m_pUnk64);
    Unk12();
}

void TUnk7F213EE8::Render() { TUnk7F211480::Render(); }
void TUnk7F213EE8::Unk13(TFLOAT a_fUnk) { TUnk7F211480::Unk13(a_fUnk); }
void TUnk7F213EE8::SetEnabled(TBOOL a_bEnabled) { TUnk7F211480::SetEnabled(a_bEnabled); }
TFLOAT TUnk7F213EE8::Unk17() { return m_fUnk8C; }
TFLOAT TUnk7F213EE8::Unk18() { return m_fUnk8C; }

void TUnk7F213EE8::Unk11()
{
    TUnk7F211480::Unk11();
    TUnkGUIElement *pPicture = m_pUnk64;
    m_iUnk90 = 1;
    pPicture->RemoveFromParent();
    AddChildTail(m_pUnk64);
    m_pUnk70->Unk11();
    m_pUnk74->Unk11();
    m_pUnk7C->m_oPicture.m_iUnk3C = m_iUnkAC;
    m_pUnk74->Unk7F211A80(1);
}

void TUnk7F213EE8::Unk12()
{
    m_iUnk90 = 0;
    m_pUnk7C->m_oPicture.m_iUnk3C = m_iUnkB0;
    m_pUnk74->Unk7F211A80(0);
    m_pUnk70->Unk12();
    m_pUnk74->Unk12();
    TUnk7F211480::Unk12();
}

void TUnk7F213EE8::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_pUnk64->GetDimensions(a_rfWidth, a_rfHeight);
}

TINT TUnk7F213EE8::Unk14(const TUINT32 *a_puiFlags)
{
    switch (*a_puiFlags) {
    case 4:
        Unk7F214DA4(0);
        break;
    case 8:
        Unk7F214DA4(1);
        break;
    }
    return TUnk7F038B90::Unk14(a_puiFlags);
}

void TUnk7F213EE8::Unk7F214DA4(TINT a_iDirection)
{
    if (m_pUnk7C) {
        TFLOAT *pfPos = &m_pUnk7C->m_oTransform.m_aVectors[0].x;
        TFLOAT fStep = 0.05f;
        TFLOAT fX = pfPos[4];
        TFLOAT fY = pfPos[5];
        TFLOAT fNewX;
        switch (a_iDirection) {
        case 0:
            fNewX = fX - m_fUnk94 * fStep;
            m_fValue = m_fValue - fStep;
            break;
        case 1:
            m_fValue = m_fValue + fStep;
            fNewX = m_fUnk94 * fStep + fX;
            break;
        }
        TMath::Clip(fNewX, m_fUnk9C, m_fUnkA0);
        TMath::Clip(m_fValue, 0.0f, 1.0f);
        m_pUnk7C->Unk7F2AC944(fNewX, fY, 0.0f);
        Unk7F214F24();
    }
}

void TUnk7F213EE8::Unk7F214E84(TFLOAT a_fValue)
{
    m_pUnk7C->Unk7F2AC944(a_fValue * m_fUnk94 + m_fUnk9C, m_pUnk7C->m_oTransform.m_aVectors[2].y, 0.0f);
}

void TUnk7F213EE8::Unk7F214EC4(TFLOAT a_fValue)
{
    TFLOAT fValue = a_fValue;
    TMath::Clip(fValue, 0.0f, 1.0f);
    m_fValue = fValue;
    Unk7F214E84(fValue);
    Unk7F214F24();
}

void TUnk7F213EE8::Unk7F214F24()
{
    Unk7F0124B0(m_wszValue, 0x40, 0x117, PPropertyValue(TMath::Round(m_fValue * 100.0f)));
    m_pUnk74->SetText(m_wszValue);
    TFLOAT fWidth = m_pFont->GetWidth(m_wszValue, 1.0f);
    m_pUnk74->SetDimensions(fWidth, Unk7F2AD1B8(m_pFont));
}

// ---- TUnk7F214FF0: the menu's text box ----

TUnk7F214FF0::TUnk7F214FF0()
    : m_pFont(TNULL)
{
    m_fUnkD0 = 0.0f;
    m_fUnkE0 = 0.5f;
    m_fUnkE4 = 0.75f;
    m_iUnkCC = 0;
    m_pwszCopy = TNULL;
    m_iUnkD8 = 0;
    m_iUnkE8 = 0;
}

TUnk7F214FF0::~TUnk7F214FF0()
{
    m_pFrame->RemoveFromParent();
    if (m_pFrame)
        delete m_pFrame;
    for (TINT i = 0; i < 2; i++) {
        m_apKnob[i]->RemoveFromParent();
        if (m_apKnob[i])
            delete m_apKnob[i];
    }
    TFree(m_pwszCopy);
}

void TUnk7F214FF0::SetEnabled(TBOOL a_bEnabled)
{
    m_bEnabled = a_bEnabled;
    if (m_iUnkD8 == 0)
        m_oText.m_iUnk3C = (a_bEnabled != 0 ? 0xFF0000 : 0x7F0000) | 0xFF;
}

void TUnk7F214FF0::Unk7F215634(TUINT32 a_uiColour, TINT a_iFixed)
{
    m_oText.m_iUnk3C = a_uiColour;
    m_iUnkD8 = a_iFixed;
    m_bEnabled = a_iFixed ^ 1;
}

TINT TUnk7F214FF0::Unk16()
{
    return 1;
}

void Unk7F2156A0(TFLOAT *a_pfX, TFLOAT *a_pfY) __asm__("fn_7F2156A0");

void Unk7F2156A0(TFLOAT *a_pfX, TFLOAT *a_pfY)
{
    TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
    *a_pfX = pRandom->GetFloat() * 2.0f + -1.0f;
    pRandom = &ARandom::ms_pSingleton->m_oRandom;
    *a_pfY = pRandom->GetFloat() * 2.0f + -1.0f;
}

void TUnk7F214FF0::SetText(TUnk801956C0 *a_pFont, const TWCHAR *a_wszText, TFLOAT a_fWidth, TFLOAT a_fMargin,
                           TFLOAT a_fScale, TFLOAT a_fScaleSelected)
{
    m_fUnkE0 = a_fScale;
    m_fUnkE4 = a_fScaleSelected;
    m_fUnkD0 = a_fMargin;
    m_fUnkDC = a_fWidth;
    m_pFont = a_pFont;
    TUnk7F2AE940 *pText = &m_oText;
    Unk7F2AE9D0(pText, a_pFont, a_fWidth);
    pText->m_iUnk5C = 1;
    pText->m_iUnk3C = 0xFF00FF;
    pText->m_pUnk4C = (void *)a_wszText;
    pText->m_fUnk54 = m_fUnkE0;
    TFLOAT fZero = 0.0f;
    m_pFrame = new TUnk7F037D6C(3, 0.05f);
    TUnk7F2AECAC *pEntry = Unk7F2AECAC("zap1");
    m_pFrame->Unk7F037E50((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
    TFLOAT *pfTransform = &m_pFrame->m_oTransform.m_aVectors[0].x;
    TFLOAT fOne = 1.0f;
    TFLOAT fScale = TUnk8019565C::ms_pSingleton->m_pUnk2C->m_fUnk194;
    T2GUITransform oScale;
    oScale.m_aVectors[0].x = fOne;
    oScale.m_aVectors[0].y = fZero;
    oScale.m_aVectors[1].x = fZero;
    oScale.m_aVectors[1].y = fScale;
    oScale.m_aVectors[2].x = fZero;
    oScale.m_aVectors[2].y = fZero;
    ((T2GUITransform *)pfTransform)->PreMultiply(oScale);
    m_pFrame->Unk7F037E74(0, pEntry);
    m_pFrame->Unk7F037E74(1, Unk7F2AECAC("zap2"));
    m_pFrame->Unk7F037E74(2, Unk7F2AECAC("zap3"));
    for (TINT i = 0; i < 2; i++) {
        pEntry = Unk7F2AECAC("MenuKnob");
        m_apKnob[i] = new TUnk7F2AE5C0();
        m_apKnob[i]->Unk7F2AE640((TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08), (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C));
        Unk7F2AE710(m_apKnob[i], pEntry);
    }
    TVector2 vUV0, vUV1, vUV2, vUV3;
    m_apKnob[1]->Unk7F2AE748(&vUV0, &vUV1, &vUV2, &vUV3);
    m_apKnob[1]->Unk7F2AE6CC(&vUV1, &vUV0, &vUV3, &vUV2);
    TFree(m_pwszCopy);
    m_pwszCopy = TStringManager::String16Duplicate(a_wszText, -1);
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    m_pFrame->SetDimensions(m_fUnkDC, fHeight);
}

void TUnk7F214FF0::Unk11()
{
    TUnk7F2AE940 *pText = &m_oText;
    pText->m_fUnk54 = m_fUnkE4;
    pText->m_iUnk5C = 1;
    if (m_iUnkD8 == 0)
        pText->m_iUnk3C = -1;
    pText->m_fUnk34 = m_fUnkDC * m_fUnkE4;
    pText->m_iUnk5C = 1;
    m_pFrame->RemoveFromParent();
    TUnk7F037D6C *pFrame = m_pFrame;
    pFrame->m_iUnk30 = pFrame->m_iUnk2C = 4;
    AddChildTail(m_pFrame);
    m_apKnob[0]->RemoveFromParent();
    TUnk7F2AE5C0 *pKnob0 = m_apKnob[0];
    pKnob0->m_iUnk2C = 3;
    pKnob0->m_iUnk30 = 4;
    AddChildTail(m_apKnob[0]);
    m_apKnob[1]->RemoveFromParent();
    TUnk7F2AE5C0 *pKnob1 = m_apKnob[1];
    pKnob1->m_iUnk2C = 5;
    pKnob1->m_iUnk30 = 4;
    AddChildTail(m_apKnob[1]);
    m_iUnkCC = 1;
}

void TUnk7F214FF0::Unk12()
{
    m_pFrame->RemoveFromParent();
    for (TINT i = 0; i < 2; i++)
        m_apKnob[i]->RemoveFromParent();
    TUnk7F2AE940 *pText = &m_oText;
    pText->m_fUnk54 = m_fUnkE0;
    pText->m_iUnk5C = 1;
    pText->m_fUnk34 = m_fUnkDC;
    if (m_iUnkD8 == 0) {
        TINT iColour;
        if (m_bEnabled != 0)
            iColour = 0xFF0000;
        else
            iColour = 0x7F0000;
        pText->m_iUnk3C = iColour | 0xFF;
    }
    m_iUnkCC = 0;
}

void TUnk7F214FF0::Render()
{
    TUnkGUIElement::Render();
    if (m_iUnkCC != 0)
        m_oText.Unk7F2AEAB8((void *)Unk7F2156A0);
    else
        m_oText.Unk7F2AEAB8(TNULL);
}

void TUnk7F214FF0::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_oText.TUnk7F2AE940::GetDimensions(a_rfWidth, a_rfHeight);
    a_rfWidth *= m_fUnkE4;
    TFLOAT fFrameWidth, fFrameHeight;
    m_pFrame->GetDimensions(fFrameWidth, fFrameHeight);
    TFLOAT fKnobWidth, fKnobHeight;
    m_apKnob[0]->GetDimensions(fKnobWidth, fKnobHeight);
    TFLOAT fMinWidth = fKnobWidth * 0.5f + fFrameWidth;
    a_rfWidth = TMath::Max(a_rfWidth, fMinWidth);
}

TFLOAT TUnk7F214FF0::Unk17()
{
    return m_iUnkE8 != 0 ? m_fUnkD0 : Unk7F2AD200(m_pFont) + m_fUnkD0;
}

TFLOAT TUnk7F214FF0::Unk18()
{
    return m_iUnkE8 != 0 ? m_fUnkD0 : Unk7F2AD200(m_pFont) + m_fUnkD0;
}

void TUnk7F214FF0::Unk19(TFLOAT a_fWidth)
{
    TFLOAT fWidth, fHeight;
    m_pFrame->GetDimensions(fWidth, fHeight);
    m_pFrame->SetDimensions(a_fWidth, fHeight);
    GetDimensions(fWidth, fHeight);
    SetDimensions(a_fWidth, fHeight);
}

void TUnk7F214FF0::Unk13(TFLOAT a_fUnk)
{
    TUnk7F038B90::Unk13(a_fUnk);
    m_pFrame->Unk13(a_fUnk);
}

// Two colours the message box's set-up (Unk7F215C34) copies: the text's
// and the background's. TColor has a constructor, so the unit's static
// initialiser sets them.
TColor lbl_80197508 __asm__("lbl_80197508") = 0x00FF00FF;
TColor lbl_8019750C __asm__("lbl_8019750C") = 0x7F;

// The message box (include/game/TUnk7F215A70.h).
TUnk7F215A70::TUnk7F215A70()
    : AHudElement(0x40), m_iUnk2C(0), m_fWidth(0.0f), m_fUnk2F4(50.0f)
{
    Unk7F215B94();
    m_pTitle = TNULL;
    m_pText = TNULL;
    m_pFont2C4 = TUnk801956C0::ms_pSingleton;
    m_pFont2C8 = TUnk801956C0::ms_pUnk801956C4;
    m_fWidth = TUnk801956D8::ms_pSingleton->m_pUnk4->GetWidth() * TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk28;
}

TUnk7F215A70::~TUnk7F215A70()
{
}

void TUnk7F215A70::Unk7F215B94()
{
    m_oFrame.m_oBack.m_pSection = T2GUITextureSectionManager::GetTextureSection("textboxback");
    m_oFrame.m_oBar0.m_pSection = T2GUITextureSectionManager::GetTextureSection("metalbar");
    m_oFrame.m_oBar1.m_pSection = T2GUITextureSectionManager::GetTextureSection("metalbar");
    m_oFrame.m_oBar2.m_pSection = T2GUITextureSectionManager::GetTextureSection("metalbar");
    m_oFrame.m_oBar3.m_pSection = T2GUITextureSectionManager::GetTextureSection("metalbar");
    m_oFrame.m_oCorner0.m_pSection = T2GUITextureSectionManager::GetTextureSection("metalcorner");
    m_oFrame.m_oCorner1.m_pSection = T2GUITextureSectionManager::GetTextureSection("metalcorner");
    m_oFrame.m_oCorner2.m_pSection = T2GUITextureSectionManager::GetTextureSection("metalcorner");
    m_oFrame.m_oCorner3.m_pSection = T2GUITextureSectionManager::GetTextureSection("metalcorner");
}

void TUnk7F215A70::Unk7F215C34(const TWCHAR *a_wszTitle, const TWCHAR *a_wszText, TINT a_iUnk)
{
    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);
    m_fWidth = fWidth * TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk28;

    m_pTitle = new TUnk7F038DD8();
    m_pTitle->Unk7F038E74(m_pFont2C4, a_wszTitle, m_fWidth);
    m_pTitle->SetEnabled(TTRUE);
    m_pText = new TUnk7F038DD8();
    m_pText->Unk7F038E74(m_pFont2C8, a_wszText, m_fWidth);
    m_pText->SetEnabled(TTRUE);

    SetColours(lbl_80197508, lbl_8019750C);

    if (a_iUnk == 5) {
        m_pTitle->RemoveFromParent();
        m_pTitle->SetAttachment(0, 1);
        m_pText->RemoveFromParent();
        m_pText->SetAttachment(0, 6);
        Unk7F217B64();
    }

    Unk7F2167FC(&m_oFrame.m_oBack);
    Unk7F216604(&m_oFrame.m_oBar0);
    Unk7F216604(&m_oFrame.m_oBar1);
    Unk7F216604(&m_oFrame.m_oBar2);
    Unk7F216604(&m_oFrame.m_oBar3);
    Unk7F216604(&m_oFrame.m_oCorner0);
    Unk7F216604(&m_oFrame.m_oCorner1);
    Unk7F216604(&m_oFrame.m_oCorner2);
    Unk7F216604(&m_oFrame.m_oCorner3);
    Unk7F2168E8();

    Unk7F2172EC(m_oFrame.m_oBack);
    Unk7F21728C(m_oFrame.m_oBar1);
    Unk7F21728C(m_oFrame.m_oBar0);
    Unk7F21728C(m_oFrame.m_oBar2);
    Unk7F21728C(m_oFrame.m_oBar3);
    Unk7F21728C(m_oFrame.m_oCorner0);
    Unk7F21728C(m_oFrame.m_oCorner1);
    Unk7F21728C(m_oFrame.m_oCorner2);
    Unk7F21728C(m_oFrame.m_oCorner3);

    pRoot->AddChildTail(m_pTitle);
    pRoot->AddChildTail(m_pText);
    m_pTitle->m_uiUnk44 = 9;
    m_pText->m_uiUnk44 = 9;
    Unk7F216430(TFALSE);
}

void TUnk7F215A70::SetVisible(TBOOL a_bVisible)
{
    m_iUnk2C = a_bVisible;

    if (a_bVisible == TTRUE) {
        if (ANickToonsWorldState::IsSingletonCreated() == TTRUE) {
            TUnk7F034AE8 &rParams = ANickToonsWorldState::ms_pSingleton->m_HUDParams;
            rParams.SetFlags(rParams.m_uiFlags & ~2);
        }
    } else {
        if (ANickToonsWorldState::IsSingletonCreated() == TTRUE) {
            TUnk7F034AE8 &rParams = ANickToonsWorldState::ms_pSingleton->m_HUDParams;
            rParams.SetFlags(rParams.m_uiFlags | 2);
        }
    }

    Unk7F216430(a_bVisible);
}

void TUnk7F215A70::Unk7F216430(TBOOL a_bVisible)
{
    if (m_oFrame.m_oBack.m_pElement)
        m_oFrame.m_oBack.m_pElement->SetFlag(1, a_bVisible);
    if (m_oFrame.m_oBar0.m_pElement)
        m_oFrame.m_oBar0.m_pElement->SetFlag(1, a_bVisible);
    if (m_oFrame.m_oBar1.m_pElement)
        m_oFrame.m_oBar1.m_pElement->SetFlag(1, a_bVisible);
    if (m_oFrame.m_oBar2.m_pElement)
        m_oFrame.m_oBar2.m_pElement->SetFlag(1, a_bVisible);
    if (m_oFrame.m_oBar3.m_pElement)
        m_oFrame.m_oBar3.m_pElement->SetFlag(1, a_bVisible);
    if (m_oFrame.m_oCorner0.m_pElement)
        m_oFrame.m_oCorner0.m_pElement->SetFlag(1, a_bVisible);
    if (m_oFrame.m_oCorner1.m_pElement)
        m_oFrame.m_oCorner1.m_pElement->SetFlag(1, a_bVisible);
    if (m_oFrame.m_oCorner2.m_pElement)
        m_oFrame.m_oCorner2.m_pElement->SetFlag(1, a_bVisible);
    if (m_oFrame.m_oCorner3.m_pElement)
        m_oFrame.m_oCorner3.m_pElement->SetFlag(1, a_bVisible);
    if (m_pTitle)
        m_pTitle->SetFlag(1, a_bVisible);
    if (m_pText)
        m_pText->SetFlag(1, TFALSE);
}

void TUnk7F215A70::Unk7F216604(TUnk7F215A70Piece *a_pPiece)
{
    if (a_pPiece->m_pElement == TNULL) {
        a_pPiece->m_pElement = new TUnk7F038C88();
        a_pPiece->m_pElement->SetSize(a_pPiece->m_pSection->GetWidth(), a_pPiece->m_pSection->GetHeight());
        a_pPiece->m_pElement->SetSection(a_pPiece->m_pSection);
        a_pPiece->m_pElement->SetEnabled(TTRUE);

        TVector2 vMin, vMax, vUnk3, vUnk4;
        a_pPiece->m_pElement->m_oPicture.Unk7F2AE748(&vMin, &vMax, &vUnk3, &vUnk4);
        a_pPiece->m_vUnk3C = TVector2(vMax.x - vMin.x, vMax.y - vMin.y);
        a_pPiece->m_fUnk44 = a_pPiece->m_pSection->GetWidth();
        Unk7F2171B4(*a_pPiece);
    }
}

void TUnk7F215A70::Unk7F2167FC(TUnk7F215A70Back *a_pBack)
{
    if (a_pBack->m_pElement == TNULL) {
        a_pBack->m_pElement = new TUnk7F2AE338();
        a_pBack->m_pElement->Unk7F2AE3F0(4);
        a_pBack->m_pElement->m_pUnk4C = a_pBack->m_pSection->GetMaterial();
        a_pBack->m_fUnk44 = a_pBack->m_pSection->GetWidth();
        a_pBack->m_fUnk44 = a_pBack->m_pSection->GetHeight();
        Unk7F217220(*a_pBack);
    }
}

// Pi and half pi (shared .sdata2 constants).
extern const TFLOAT lbl_801984C8;
extern const TFLOAT lbl_801984CC;

// Lays out the frame around the title: the background's four corners, the
// four corner pieces (turned by -pi/2, 0, pi and pi/2), and each bar at the
// middle of its two ends, turned to their direction and stretched to their
// distance. NonMatching (register-blind, 70 lines off): the original writes
// the four corners' zero start values with plain stack offsets (this build
// goes through their address registers), saves one register fewer, and
// orders a few stores differently.
void TUnk7F215A70::Unk7F2168E8()
{
    if (!m_pTitle)
        return;

    TVector2 vPos, vTopLeft, vTopRight, vBottomLeft, vBottomRight;
    vPos = TVector2::VEC_ZERO;
    vTopLeft = TVector2::VEC_ZERO;
    vTopRight = TVector2::VEC_ZERO;
    vBottomLeft = TVector2::VEC_ZERO;
    vBottomRight = TVector2::VEC_ZERO;
    m_pTitle->m_oTransform.GetTranslation(vPos);

    TFLOAT fWidth, fHeight;
    m_pTitle->GetText()->GetDimensions(fWidth, fHeight);

    vTopLeft = vPos - TVector2(fWidth * 0.5f + TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk20,
                               TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk18);
    vTopRight = vPos + TVector2(fWidth * 0.5f + TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk24,
                                -TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk18);
    vBottomLeft = vPos + TVector2((-fWidth * 0.5f - TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk20) *
                                      TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk2C,
                                  fHeight + TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk1C);
    vBottomRight = vPos + TVector2((fWidth * 0.5f + TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk24) *
                                       TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk2C,
                                   fHeight + TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk1C);

    m_oFrame.m_oBack.m_vUnk0C.x = 0.0f;
    m_oFrame.m_oBack.m_vUnk0C.y = 0.0f;

    TVector2 *pPositions = (TVector2 *)m_oFrame.m_oBack.m_pElement->m_pFloats54;
    TVector2 v0 = vTopLeft + TVector2(-TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk08,
                                      -TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk0C);
    TVector2 v1 = vTopRight + TVector2(TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk08,
                                       -TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk0C);
    TVector2 v2 = vBottomLeft + TVector2(-TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk10,
                                         TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk14);
    TVector2 v3 = vBottomRight + TVector2(TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk10,
                                          TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk14);
    pPositions[0] = v0;
    pPositions[1] = v1;
    pPositions[2] = v2;
    pPositions[3] = v3;

    TUnk7F2AECAC *pSection = m_oFrame.m_oBack.m_pSection;
    TFLOAT *pUVs = m_oFrame.m_oBack.m_pElement->m_pFloats58;
    pUVs[0] = pSection->m_fUnk1C;
    pUVs[1] = pSection->m_fUnk20;
    pUVs[2] = pSection->m_fUnk24;
    pUVs[3] = pSection->m_fUnk28;
    pUVs[4] = pSection->m_fUnk34;
    pUVs[5] = pSection->m_fUnk38;
    pUVs[6] = pSection->m_fUnk2C;
    pUVs[7] = pSection->m_fUnk30;
    m_oFrame.m_oBack.m_pElement->m_iUnk5C = 0;

    m_oFrame.m_oCorner0.m_vUnk0C = vTopLeft;
    m_oFrame.m_oCorner0.m_fUnk08 = -lbl_801984CC;
    m_oFrame.m_oCorner1.m_vUnk0C = vTopRight;
    m_oFrame.m_oCorner1.m_fUnk08 = 0.0f;
    m_oFrame.m_oCorner2.m_vUnk0C = vBottomLeft;
    m_oFrame.m_oCorner2.m_fUnk08 = lbl_801984C8;
    m_oFrame.m_oCorner3.m_vUnk0C = vBottomRight;
    m_oFrame.m_oCorner3.m_fUnk08 = lbl_801984CC;

    // The left bar.
    v0 = vBottomLeft + TVector2(-TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk00,
                                -TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk04);
    v2 = vTopLeft + TVector2(-TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk00,
                             TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk04);
    m_oFrame.m_oBar1.m_vUnk0C = (v0 + v2) * 0.5f;
    TVector2 vLeft = v2 - v0;
    m_oFrame.m_oBar1.m_fUnk08 = TVector3(vLeft.x, vLeft.y, 0.0f).GetAngleBetweenVector(TVector3::VEC_NEGX);
    TFLOAT fBar1Scale = TMath::Abs((v0 - v2).Magnitude()) / m_oFrame.m_oBar1.m_fUnk44;
    Unk7F21712C(&m_oFrame.m_oBar1, fBar1Scale);

    // The top bar.
    v2 = vTopLeft + TVector2(TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk00,
                             -TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk04);
    v3 = vTopRight + TVector2(-TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk00,
                              -TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk04);
    m_oFrame.m_oBar0.m_vUnk0C = (v2 + v3) * 0.5f;
    m_oFrame.m_oBar0.m_fUnk08 = 0.0f;
    TFLOAT fBar0Scale = TMath::Abs((v3 - v2).Magnitude()) / m_oFrame.m_oBar0.m_fUnk44;
    Unk7F21712C(&m_oFrame.m_oBar0, fBar0Scale);

    // The right bar.
    v3 = vTopRight + TVector2(TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk00,
                              TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk04);
    v1 = vBottomRight + TVector2(TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk00,
                                 -TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk04);
    m_oFrame.m_oBar3.m_vUnk0C = (v3 + v1) * 0.5f;
    TVector2 vRight = v3 - v1;
    m_oFrame.m_oBar3.m_fUnk08 = TVector3(vRight.x, vRight.y, 0.0f).GetAngleBetweenVector(TVector3::VEC_NEGX);
    TFLOAT fBar3Scale = TMath::Abs((v3 - v1).Magnitude()) / m_oFrame.m_oBar3.m_fUnk44;
    Unk7F21712C(&m_oFrame.m_oBar3, fBar3Scale);

    // The bottom bar.
    v0 = vBottomLeft + TVector2(TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk00,
                                TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk04);
    v1 = vBottomRight + TVector2(-TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk00,
                                 TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk04);
    m_oFrame.m_oBar2.m_vUnk0C = (v0 + v1) * 0.5f;
    m_oFrame.m_oBar2.m_fUnk08 = 0.0f;
    TFLOAT fBar2Scale = TMath::Abs((v0 - v1).Magnitude()) / m_oFrame.m_oBar2.m_fUnk44;
    Unk7F21712C(&m_oFrame.m_oBar2, fBar2Scale);
}

void TUnk7F215A70::Unk7F21712C(TUnk7F215A70Piece *a_pPiece, TFLOAT a_fScale)
{
    TFLOAT fNewWidth = a_pPiece->m_fUnk44 * a_fScale;
    TFLOAT fWidth, fHeight;
    a_pPiece->m_pElement->GetPicture()->GetDimensions(fWidth, fHeight);
    a_pPiece->m_pElement->GetPicture()->SetDimensions(fNewWidth, fHeight);
}

void TUnk7F215A70::Unk7F2171B4(TUnk7F215A70Piece a_oPiece)
{
    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    a_oPiece.m_pElement->RemoveFromParent();
    a_oPiece.m_pElement->SetAttachment(0, 4);
    pRoot->AddChildTail(a_oPiece.m_pElement);
    a_oPiece.m_pElement->m_uiUnk44 = 9;
}

void TUnk7F215A70::Unk7F217220(TUnk7F215A70Back a_oBack)
{
    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    a_oBack.m_pElement->RemoveFromParent();
    a_oBack.m_pElement->SetAttachment(0, 4);
    pRoot->AddChildTail(a_oBack.m_pElement);
    a_oBack.m_pElement->m_uiUnk44 = 9;
}

void TUnk7F215A70::Unk7F21728C(TUnk7F215A70Piece a_oPiece)
{
    if (a_oPiece.m_pElement) {
        a_oPiece.m_pElement->Unk7F2AC944(a_oPiece.m_vUnk0C.x, a_oPiece.m_vUnk0C.y, a_oPiece.m_fUnk08);
        if (a_oPiece.m_iUnk14 == 0)
            Unk7F217B1C(a_oPiece);
    }
}

void TUnk7F215A70::Unk7F2172EC(TUnk7F215A70Back a_oBack)
{
    if (a_oBack.m_pElement)
        a_oBack.m_pElement->Unk7F2AC944(a_oBack.m_vUnk0C.x, a_oBack.m_vUnk0C.y, a_oBack.m_fUnk08);
}

void TUnk7F215A70::Unk7F217324(const TWCHAR *a_wszText)
{
    if (m_pText && m_pFont2C8) {
        m_pText->GetText()->SetText(a_wszText);
        m_pText->GetText()->SetColour(m_uiTextColour);
        m_pText->GetText()->SetFixedSize(0, m_pFont2C8->GetWidth(a_wszText, 1.0f), 0.0f);
    }
}

void TUnk7F215A70::SetText(const TWCHAR *a_wszText, TINT a_iPriority)
{
    if (!m_pTitle || !m_pFont2C4)
        return;

    m_pTitle->GetText()->SetText(a_wszText);
    Unk7F217324(TS16_LITERAL("\000h\000e\000l\000l\000o\000:\000"));

    TUnk8019565C30 *pHud = TUnk8019565C::ms_pSingleton->m_pUnk30;
    TFLOAT fScreenWidth, fScreenHeight;
    TUnk801956D8::ms_pSingleton->GetRootElement()->GetDimensions(fScreenWidth, fScreenHeight);
    m_fUnk2F4 = 50.0f;

    switch (a_iPriority) {
        case 0:
            m_oFrame.m_oBack.m_uiUnk38 = ((TINT)(pHud->m_fUnk30 * 255.0f) << 24) | ((TINT)(pHud->m_fUnk34 * 255.0f) << 16) |
                                         ((TINT)(pHud->m_fUnk38 * 255.0f) << 8) | 0xFF;
            break;
        case 1: {
            m_oFrame.m_oBack.m_uiUnk38 = ((TINT)(pHud->m_fUnk48 * 255.0f) << 24) | ((TINT)(pHud->m_fUnk4C * 255.0f) << 16) |
                                         ((TINT)(pHud->m_fUnk50 * 255.0f) << 8) | 0xFF;
            TFLOAT fWidth, fHeight;
            m_pTitle->GetDimensions(fWidth, fHeight);
            m_fUnk2F4 = fScreenHeight * 0.5f - fHeight * 0.5f - TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk1C;
            break;
        }
        case -2000:
        case -1000:
        case 2:
        case 400:
        case 500:
            m_oFrame.m_oBack.m_uiUnk38 = ((TINT)(pHud->m_fUnk3C * 255.0f) << 24) | ((TINT)(pHud->m_fUnk40 * 255.0f) << 16) |
                                         ((TINT)(pHud->m_fUnk44 * 255.0f) << 8) | 0xFF;
            break;
        default:
            m_oFrame.m_oBack.m_uiUnk38 = ((TINT)(pHud->m_fUnk3C * 255.0f) << 24) | ((TINT)(pHud->m_fUnk40 * 255.0f) << 16) |
                                         ((TINT)(pHud->m_fUnk44 * 255.0f) << 8) | 0xFF;
            break;
    }

    m_oFrame.m_oBack.m_pElement->SetColour(m_oFrame.m_oBack.m_uiUnk38);
    Unk7F217B64();
    Unk7F2168E8();

    Unk7F2172EC(m_oFrame.m_oBack);
    Unk7F21728C(m_oFrame.m_oBar1);
    Unk7F21728C(m_oFrame.m_oBar0);
    Unk7F21728C(m_oFrame.m_oBar2);
    Unk7F21728C(m_oFrame.m_oBar3);
    Unk7F21728C(m_oFrame.m_oCorner0);
    Unk7F21728C(m_oFrame.m_oCorner1);
    Unk7F21728C(m_oFrame.m_oCorner2);
    Unk7F21728C(m_oFrame.m_oCorner3);
}

void TUnk7F215A70::Unk7F217B1C(TUnk7F215A70Piece &a_rPiece)
{
    if (a_rPiece.m_iUnk14 == 0)
        a_rPiece.m_pElement->m_oPicture.Unk7F2AE6CC(&a_rPiece.m_vUnk18, &a_rPiece.m_vUnk20, &a_rPiece.m_vUnk30, &a_rPiece.m_vUnk28);
}

void TUnk7F215A70::Unk7F217B64()
{
    TFLOAT fWidth, fHeight;
    m_pTitle->GetDimensions(fWidth, fHeight);
    m_fTitleHeight = fHeight;
    m_fTitleWidth = fWidth;

    TFLOAT fScreenWidth, fScreenHeight;
    TUnk801956D8::ms_pSingleton->GetRootElement()->GetDimensions(fScreenWidth, fScreenHeight);
    m_fTitleX = fScreenWidth * 0.5f;
    m_fTitleY = fScreenHeight - fHeight - m_fUnk2F4 - TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk1C;
    m_pTitle->Unk7F2AC944(m_fTitleX, m_fTitleY, 0.0f);

    TFLOAT fX = m_fTitleX - fWidth * 0.5f;
    m_pText->Unk7F2AC944(fX, m_fTitleY - m_pFont2C8->GetLinesMargin(), 0.0f);
}

void TUnk7F215A70::Update(TFLOAT a_fDeltaTime)
{
}

TBOOL TUnk7F215A70::OnAttach()
{
    return TTRUE;
}

// Takes an element off the screen and deletes it.
#define TUNK7F215A70_DELETE(ELEMENT)      \
    if (ELEMENT) {                        \
        (ELEMENT)->RemoveFromParent();    \
        delete (ELEMENT);                 \
        (ELEMENT) = TNULL;                \
    }

void TUnk7F215A70::OnDetach()
{
    TUNK7F215A70_DELETE(m_oFrame.m_oBack.m_pElement);
    TUNK7F215A70_DELETE(m_oFrame.m_oBar0.m_pElement);
    TUNK7F215A70_DELETE(m_oFrame.m_oBar1.m_pElement);
    TUNK7F215A70_DELETE(m_oFrame.m_oBar2.m_pElement);
    TUNK7F215A70_DELETE(m_oFrame.m_oBar3.m_pElement);
    TUNK7F215A70_DELETE(m_oFrame.m_oCorner0.m_pElement);
    TUNK7F215A70_DELETE(m_oFrame.m_oCorner1.m_pElement);
    TUNK7F215A70_DELETE(m_oFrame.m_oCorner2.m_pElement);
    TUNK7F215A70_DELETE(m_oFrame.m_oCorner3.m_pElement);
    TUNK7F215A70_DELETE(m_pTitle);
    TUNK7F215A70_DELETE(m_pText);
}

#undef TUNK7F215A70_DELETE

TBOOL TUnk7F215A70::Show()
{
    TUnk801956D8_4 *pScreen = TUnk801956D8::ms_pSingleton->m_pUnk4;
    m_oListener.Connect(&pScreen->m_oUnkC0, this, Unk7F218058, 0);
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void TUnk7F215A70::Hide()
{
    m_oListener.Disconnect();
    m_bCurrentlyVisible = TFALSE;
}

TBOOL TUnk7F215A70::Unk7F218058(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return ((TUnk7F215A70 *)a_pCaller)->Unk7F218078(a_pOwner, a_pData);
}

TBOOL TUnk7F215A70::Unk7F218078(void *a_pOwner, void *a_pData)
{
    return TTRUE;
}

void TUnk7F215A70::Unk7F218080(TUnkGUIElement *a_pElement)
{
    m_oFrame.m_oCorner0.m_pElement->AddChildTail(a_pElement);
    a_pElement->m_uiUnk44 = 9;
}

// Defined after its users, so they call it and it is written out of line
// after the static initialiser (0x7F2180E8).
inline TUnk7F215A70Back::TUnk7F215A70Back(const TUnk7F215A70Back &a_rOther)
{
    *this = a_rOther;
}
