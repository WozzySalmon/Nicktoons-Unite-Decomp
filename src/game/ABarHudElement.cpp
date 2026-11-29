// Unit 0x7F015BD8-0x7F016E88: ABarHudElement, the health bar HUD element,
// and the destructors of two containers used by the HUD. The class is in
// include/game/ABarHudElement.h.

#include <new>
#include "game/ABarHudElement.h"
#include "game/TUnk7F015BD8.h"

TDEFINE_CLASS_NORUNTIME(ABarHudElement, AHudElement, 0x10000, 1);


TUnk7F015BD8::~TUnk7F015BD8()
{
    m_oRecords.Unk7F015D04();
}

void TUnk7F015BD850::Unk7F015D04()
{
    TUnk7F015BD860 oRecord;
    for (TINT i = 0; i < m_iCount; i++)
        m_aRecords[i] = oRecord;
    m_iCount = 0;
}

void TUnk7F015DB0::Unk7F015DB4(const TUnk7F015DB0 &a_rOther)
{
    T2GenericDList::Node *pNode = this;
    pNode->m_pNext = a_rOther.m_pNext;
}

void TUnk7F015DB0::Unk7F015DC4(void *a_pNode)
{
    m_pNext = (T2GenericDList::Node *)a_pNode;
}

TBOOL TUnk7F015DB0::Unk7F015DCC() const
{
    return m_pNext == static_cast<const T2GenericDList::Node *>(this);
}

void TUnk7F015C24::Unk7F015C28()
{
    TUnk7F015DB0 oCurrent;
    TUnk7F015DB0 oHead;
    oCurrent.Unk7F015DB4(*this);
    void *pNext = oCurrent.m_pNext;
    do {
        oHead.Unk7F015DC4(m_pNext);
        if (pNext == oHead.m_pNext)
            break;
        TUnk7F015C28Node *pObject = static_cast<TUnk7F015C28Node *>(static_cast<T2GenericDList::Node *>(pNext));
        pObject->Unk04();
        pNext = ((T2GenericDList::Node *)pNext)->m_pNext;
    } while (TTRUE);
    Unk7F015CE4();
}

void TUnk7F015C24::Unk7F015CE4()
{
    Unk7F015E24();
}

TUnk7F015C28Node *TUnk7F015DB0::Unk7F015DE0()
{
    void *pNode = m_pNext;
    T2GenericDList::Node *pNodeT = static_cast<T2GenericDList::Node *>(pNode);
    TUnk7F015C28Node *pObject = TNULL;
    if (pNode != TNULL)
        pObject = static_cast<TUnk7F015C28Node *>(pNodeT);
    pObject->GetNode()->Remove();
    return pObject;
}

void TUnk7F015C24::Unk7F015E24()
{
    while (Unk7F015DCC() == TFALSE) {
        TUnk7F015C28Node *pObject = Unk7F015DE0();
        if (pObject != TNULL)
            delete pObject;
    }
}

TUnk7F015E8C::~TUnk7F015E8C()
{
    Unk7F015F14();
    delete[] m_pItems;
}

void TUnk7F015E8C::Unk7F015F14()
{
    for (TINT i = 0; i < 16; i++) {
        TUnk7F015C24 *pList = m_apNodes[i];
        pList->Unk7F015C28();
        if (pList != TNULL) {
            TUnk7F015BD8 *pObject = static_cast<TUnk7F015BD8 *>(static_cast<TStubBase5A4 *>(static_cast<T2GenericDList::Node *>(pList)));
            delete pObject;
        }
    }
}

ABarHudElement::~ABarHudElement()
{
}

TBOOL ABarHudElement::OnAttach()
{
    Unk7F016034(m_fUnk18);
    Unk7F01607C(m_fUnk1C);
    return TTRUE;
}

void ABarHudElement::Unk7F016034(TFLOAT a_fValue)
{
    m_fUnk18 = a_fValue - (TFLOAT)m_iUnk74 * 0.5f;
}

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
    TGUIColour *pColour = &m_oColour90;
    TFLOAT f = (TFLOAT)pColour->m_uiAlpha * 0.00392156886f;
    if (!(f > 0.0f)) {
        f = 0.0f;
        TUnk80195668::ms_iValue = 1;
    }
    TFLOAT f1 = (TFLOAT)pColour->m_uiRed * 0.00392156886f;
    TFLOAT f2 = (TFLOAT)pColour->m_uiGreen * 0.00392156886f;
    TFLOAT f3 = (TFLOAT)pColour->m_uiBlue * 0.00392156886f;
    TFLOAT fLow = (TFLOAT)m_oColour8C.m_uiAlpha * 0.00392156886f;
    if (f < fLow) {
        f = fLow;
        TUnk80195668::ms_iValue = 0;
    }
    if (TUnk80195668::ms_iValue == 1)
        f = f + 0.2f;
    else
        f = f - 0.2f;
    TMath::Unk7F28FC74(f, 0.0f, fLow);
    Unk7F016118(f1, f2, f3, f);
}

void ABarHudElement::Unk7F0163E8()
{
    TFLOAT f = (TFLOAT)m_oColour90.m_uiAlpha * 0.00392156886f;
    TFLOAT f1 = (TFLOAT)m_oColour90.m_uiRed * 0.00392156886f;
    TFLOAT f2 = (TFLOAT)m_oColour90.m_uiGreen * 0.00392156886f;
    TFLOAT f3 = (TFLOAT)m_oColour90.m_uiBlue * 0.00392156886f;
    TFLOAT fLow = (TFLOAT)m_oColour8C.m_uiAlpha * 0.00392156886f;
    TFLOAT fLow1 = (TFLOAT)m_oColour8C.m_uiRed * 0.00392156886f;
    TFLOAT fLow2 = (TFLOAT)m_oColour8C.m_uiGreen * 0.00392156886f;
    TFLOAT fLow3 = (TFLOAT)m_oColour8C.m_uiBlue * 0.00392156886f;
    if (m_fUnkA4 < m_fUnkA0) {
        f = f - 0.02f;
        fLow = fLow - 0.02f;
        TMath::Unk7F28FC74(f, 0.0f, 1.0f);
        TMath::Unk7F28FC74(fLow, 0.0f, 1.0f);
        if (!(fLow > 1.0f)) {
            f = 1.0f;
            fLow = 1.0f;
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
        TGUIColour *pColour8C = &m_oColour8C;
        TGUIColour *pColour90 = &m_oColour90;
        TINT *p9C = &m_iUnk9C;
        pColour8C->m_uiAlpha = 0;
        m_iUnk20 = 0;
        pColour90->m_uiAlpha = 0;
        *p9C = 0;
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
    TGUIRectangle *pRect1 = &m_oRect3C;
    TGUIRectangle *pRect2 = &m_oRect4C;
    m_iUnk74 = (TINT)((TFLOAT)m_iUnk64 * m_fUnk7C);
    m_iUnk6C = (TINT)((TFLOAT)m_iUnk5C * m_fUnk84);
    m_iUnk78 = (TINT)((TFLOAT)m_iUnk68 * m_fUnk80);
    m_iUnk70 = (TINT)((TFLOAT)m_iUnk60 * m_fUnk88);
    pRect1->m_iX = (TINT)m_fUnk18;
    pRect1->m_iY = (TINT)m_fUnk1C;
    pRect1->m_iWidth = m_iUnk70;
    pRect1->m_iHeight = m_iUnk78;
    pRect2->m_iX = (TINT)m_fUnk18;
    pRect2->m_iY = (TINT)m_fUnk1C;
    pRect2->m_iWidth = m_iUnk74;
    pRect2->m_iHeight = m_iUnk6C;
    pContext->Imp_DrawFilledRectangle(pRect1->m_iX, pRect1->m_iY, pRect1->m_iX + pRect1->m_iWidth,
                                      pRect1->m_iY + pRect1->m_iHeight, m_oColour8C);
    pContext->Imp_DrawFilledRectangle(pRect2->m_iX, pRect2->m_iY, pRect2->m_iX + pRect2->m_iWidth,
                                      pRect2->m_iY + pRect2->m_iHeight, m_oColour90);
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
    TVector4 vPos = m_pUnkAC->m_vTranslation;
    TVector4 vDirCopy;
    TVector4 vDir;
    vDir.Multiply(TVector4::VEC_NEGY, m_pUnkAC->Unk7F084640()->y * 2.2f);
    vDirCopy = vDir;
    TVector4 vTarget;
    TVector4 vSum;
    vSum.x = vPos.x + vDirCopy.x;
    vSum.y = vPos.y + vDirCopy.y;
    vSum.z = vPos.z + vDirCopy.z;
    vSum.w = vPos.w;
    vTarget.x = vSum.x;
    vTarget.y = vSum.y;
    vTarget.z = vSum.z;
    vTarget.w = vSum.w;
    if (TUnk7F055728::ms_pSingleton->Unk7F056984(TUnk80195670::ms_pSingleton->GetUnk4(), &vTarget, &vDir) != 1)
        return 0.0f;
    return vDir.x;
}

TFLOAT ABarHudElement::Unk7F016B0C()
{
    TVector4 vPos = m_pUnkAC->m_vTranslation;
    TVector4 vDirCopy;
    TVector4 vDir;
    vDir.Multiply(TVector4::VEC_NEGY, m_pUnkAC->Unk7F084640()->y * 2.2f);
    vDirCopy = vDir;
    TVector4 vTarget;
    TVector4 vSum;
    vSum.x = vPos.x + vDirCopy.x;
    vSum.y = vPos.y + vDirCopy.y;
    vSum.z = vPos.z + vDirCopy.z;
    vSum.w = vPos.w;
    vTarget.x = vSum.x;
    vTarget.y = vSum.y;
    vTarget.z = vSum.z;
    vTarget.w = vSum.w;
    if (TUnk7F055728::ms_pSingleton->Unk7F056984(TUnk80195670::ms_pSingleton->GetUnk4(), &vTarget, &vDir) != 1)
        return 0.0f;
    return vDir.y;
}

void ABarHudElement::Unk7F016C44()
{
    TFLOAT f = m_pUnkAC->Unk7F07E8F8();
    TMath::Unk7F28FC74(f, 1.0f, 10.0f);
    if (f < 1.5f)
        return;
    m_fUnkB0 = 5.0f / f;
    TFLOAT f2 = (TFLOAT)m_pUnkAC->m_iUnk180 / (TFLOAT)m_pUnkAC->m_iUnk17C;
    TMath::Unk7F28FC74(f2, 0.0f, 10.0f);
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
