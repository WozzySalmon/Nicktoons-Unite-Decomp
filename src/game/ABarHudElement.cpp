// Unit 0x7F015F80-0x7F016E88: ABarHudElement, the health bar HUD element
// (include/game/ABarHudElement.h). The two containers before it are their
// own units (TUnk7F015BD8.cpp, TUnk7F015E8C.cpp).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/ABarHudElement.h"

// The character's two counters as floats (declared in ANTCharEntity.h).
inline TFLOAT ANTCharEntity::GetUnk17C() const { return (TFLOAT)m_iUnk17C; }
inline TFLOAT ANTCharEntity::GetUnk180() const { return (TFLOAT)m_iUnk180; }

TDEFINE_CLASS_NORUNTIME(ABarHudElement, AHudElement, 0x10000, 1);


ABarHudElement::~ABarHudElement()
{
}

TBOOL ABarHudElement::OnAttach()
{
    Unk7F016034(m_fUnk18);
    Unk7F01607C(m_fUnk1C);
    return TTRUE;
}

// Constants of functions the linker removed (TSTRIPPED) that the original
// has here: an unread 0.0f, 1.0f pair.
static TSTRIPPED TFLOAT ABarHudElement_StrippedConstants(TBOOL a_bUnk)
{
    return a_bUnk ? 0.0f : 1.0f;
}

void ABarHudElement::Unk7F016034(TFLOAT a_fValue)
{
    m_fUnk18 = a_fValue - (TFLOAT)m_iUnk74 * 0.5f;
}

// An unread int-to-float conversion constant, from another removed function.
static TSTRIPPED TFLOAT ABarHudElement_StrippedToFloat(TINT a_iValue) { return (TFLOAT)a_iValue; }

void ABarHudElement::Unk7F01607C(TFLOAT a_fValue) { m_fUnk1C = a_fValue; }
void ABarHudElement::Unk7F016084(TFLOAT a_fValue) { m_fUnk7C = a_fValue; }
void ABarHudElement::Unk7F01608C(TFLOAT a_fValue) { m_fUnk80 = a_fValue; }
void ABarHudElement::Unk7F016094(TFLOAT a_fValue) { m_fUnk84 = a_fValue; }
void ABarHudElement::Unk7F01609C(TFLOAT a_fValue) { m_fUnk88 = a_fValue; }

void ABarHudElement::Unk7F0160A4(TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4)
{
    TGUIColour *pColour = &m_oColour8C;
    pColour->m_uiRed = (TUINT8)(a_f1 * 255.0f);
    pColour->m_uiGreen = (TUINT8)(a_f2 * 255.0f);
    pColour->m_uiBlue = (TUINT8)(a_f3 * 255.0f);
    pColour->m_uiAlpha = (TUINT8)(a_f4 * 255.0f);
}

void ABarHudElement::Unk7F016118(TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4)
{
    TGUIColour *pColour = &m_oColour90;
    pColour->m_uiRed = (TUINT8)(a_f1 * 255.0f);
    pColour->m_uiGreen = (TUINT8)(a_f2 * 255.0f);
    pColour->m_uiBlue = (TUINT8)(a_f3 * 255.0f);
    pColour->m_uiAlpha = (TUINT8)(a_f4 * 255.0f);
}

void ABarHudElement::Unk7F01618C()
{
    TGUIColour *pDst = &m_oColour8C;
    TGUIColour *pSrc = &m_oColour94;
    pDst->m_uiRed = pSrc->m_uiRed;
    pDst->m_uiGreen = pSrc->m_uiGreen;
    pDst->m_uiBlue = pSrc->m_uiBlue;
    pDst->m_uiAlpha = pSrc->m_uiAlpha;
}

void ABarHudElement::Unk7F0161B8()
{
    TGUIColour *pDst = &m_oColour90;
    TGUIColour *pSrc = &m_oColour98;
    pDst->m_uiRed = pSrc->m_uiRed;
    pDst->m_uiGreen = pSrc->m_uiGreen;
    pDst->m_uiBlue = pSrc->m_uiBlue;
    pDst->m_uiAlpha = pSrc->m_uiAlpha;
}

void ABarHudElement::Unk7F0161E4()
{
    Unk7F0161B8();
    Unk7F01618C();
}

void ABarHudElement::Unk7F016218(TINT a_iValue)
{
    m_iUnk20 = a_iValue;
    if (a_iValue == 0) {
        Unk7F0161B8();
        m_oColour90.m_uiAlpha = (TUINT8)a_iValue;
    }
}

void ABarHudElement::Unk7F016258()
{
    TFLOAT f = (TFLOAT)m_oColour90.GetAlpha() * 0.00392156886f;
    TFLOAT f1 = (TFLOAT)m_oColour90.GetRed() * 0.00392156886f;
    TFLOAT f2 = (TFLOAT)m_oColour90.GetGreen() * 0.00392156886f;
    TFLOAT f3 = (TFLOAT)m_oColour90.GetBlue() * 0.00392156886f;
    if (!(f > 0.0f)) {
        f = 0.0f;
        TUnk80195668::ms_iValue = 1;
    }
    TFLOAT fLow = m_oColour8C.GetAlpha() * 0.00392156886f;
    if (!(f < fLow)) {
        f = fLow;
        TUnk80195668::ms_iValue = 0;
    }
    if (TUnk80195668::ms_iValue == 1)
        f = f + 0.2f;
    else
        f = f - 0.2f;
    TMath::Clip(f, 0.0f, fLow);
    Unk7F016118(f1, f2, f3, f);
}

// An unread 1.5f, from another removed function.
static TSTRIPPED TFLOAT ABarHudElement_StrippedConstant15() { return 1.5f; }

void ABarHudElement::Unk7F0163E8()
{
    TFLOAT f, f1, f2, f3;
    m_oColour90.Get(f, f1, f2, f3);
    TFLOAT fLow, fLow1, fLow2, fLow3;
    m_oColour8C.Get(fLow, fLow1, fLow2, fLow3);
    if (!(m_fUnkA4 <= m_fUnkA0)) {
        f = f - 0.02f;
        fLow = fLow - 0.02f;
        TMath::Clip(f, 0.0f, 1.0f);
        TMath::Clip(fLow, 0.0f, 1.0f);
        if (!(fLow > 0.0f)) {
            f = fLow = 0.0f;
            Unk7F016610(0);
        }
        Unk7F016118(f1, f2, f3, f);
        Unk7F0160A4(fLow1, fLow2, fLow3, fLow);
    }
}

void ABarHudElement::Unk7F016610(TINT a_iValue)
{
    if (a_iValue == 1) {
        Unk7F0161E4();
    } else {
        m_oColour8C.m_uiAlpha = m_oColour90.m_uiAlpha = 0;
        m_iUnk20 = m_iUnk9C = 0;
    }
    m_iUnkA8 = a_iValue;
}

void ABarHudElement::OnDetach()
{
}

TBOOL ABarHudElement::Show()
{
    TUnk801956D8_4 *pUnk = TUnk801956D8::ms_pSingleton->m_pUnk4;
    m_oListener.Connect(&pUnk->m_oUnkC0, this, Unk7F0166FC, 0);
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void ABarHudElement::Hide()
{
    m_oListener.Disconnect();
    m_bCurrentlyVisible = TFALSE;
}

TBOOL ABarHudElement::Unk7F0166FC(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return ((ABarHudElement *)a_pCaller)->Unk7F01671C(a_pOwner, (TINT *)a_pData);
}

TBOOL ABarHudElement::Unk7F01671C(void *a_pOwner, TINT *a_pData)
{
    if (*a_pData != 0)
        return TTRUE;
    TGUIDisplayContext *pContext = ((TUnk801956D8 *)a_pOwner)->m_pUnkCC;
    if (m_iUnk20 == 1 && m_iUnkA8 == 1)
        Unk7F016258();
    if (m_iUnk9C == 1)
        Unk7F0163E8();
    m_iUnk74 = (TINT)((TFLOAT)m_iUnk64 * m_fUnk7C);
    m_iUnk6C = (TINT)((TFLOAT)m_iUnk5C * m_fUnk84);
    m_iUnk78 = (TINT)((TFLOAT)m_iUnk68 * m_fUnk80);
    m_iUnk70 = (TINT)((TFLOAT)m_iUnk60 * m_fUnk88);
    m_oRect3C.Set((TINT)m_fUnk18, (TINT)m_fUnk1C, m_iUnk74, m_iUnk6C);
    m_oRect4C.Set((TINT)m_fUnk18, (TINT)m_fUnk1C, m_iUnk78, m_iUnk70);
    pContext->DrawFilledRectangle(m_oRect3C, m_oColour8C);
    pContext->DrawFilledRectangle(m_oRect4C, m_oColour90);
    return TTRUE;
}

void ABarHudElement::Update(TFLOAT a_fDeltaTime)
{
    TFLOAT f = m_fUnkA4 + a_fDeltaTime;
    m_fUnkA4 = f;
    f = Unk7F0169D4();
    Unk7F016034(f);
    f = Unk7F016B0C();
    Unk7F01607C(f);
    Unk7F016C44();
    Unk7F016D54();
}

TFLOAT ABarHudElement::Unk7F0169D4()
{
    TVector4 vPos = m_pUnkAC->GetTranslation();
    TVector4 vDir = TVector4::VEC_NEGY * (m_pUnkAC->Unk7F084640()->y * 2.2f);
    TVector4 vOut;
    if (TUnk7F055728::ms_pSingleton->Unk7F056984(TUnk80195670::ms_pSingleton->GetUnk4(), &(vPos + vDir), &vOut) == 1)
        return vOut.x;
    return 0.0f;
}

TFLOAT ABarHudElement::Unk7F016B0C()
{
    TVector4 vPos = m_pUnkAC->GetTranslation();
    TVector4 vDir = TVector4::VEC_NEGY * (m_pUnkAC->Unk7F084640()->y * 2.2f);
    TVector4 vOut;
    if (TUnk7F055728::ms_pSingleton->Unk7F056984(TUnk80195670::ms_pSingleton->GetUnk4(), &(vPos + vDir), &vOut) == 1)
        return vOut.y;
    return 0.0f;
}

void ABarHudElement::Unk7F016C44()
{
    TFLOAT f = m_pUnkAC->Unk7F07E8F8();
    TMath::Clip(f, 1.0f, 10.0f);
    if (f < 1.5f)
        return;
    m_fUnkB0 = 5.0f / f;
    TFLOAT f2 = m_pUnkAC->GetUnk180() / m_pUnkAC->GetUnk17C();
    TMath::Clip(f2, 0.0f, 1.0f);
    Unk7F016084(m_fUnkB0);
    Unk7F01608C(m_fUnkB0 * f2);
    Unk7F016094(m_fUnkB0);
    Unk7F01609C(m_fUnkB0);
}

void ABarHudElement::Unk7F016D54()
{
    if (m_pUnkAC->m_iUnk180 < m_pUnkAC->m_iUnk17C / 2)
        Unk7F016218(1);
}
