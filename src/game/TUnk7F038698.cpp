// Unit 0x7F038698-0x7F038B90: TUnk7F038698.
#include <new>
#include "toshi/TRenderName.h"
#include "game/TUnk7F038698.h"

extern const TCHAR *lbl_800A5004[] __asm__("lbl_800A5004");

TUnk7F038698::TUnk7F038698(TUINT32 a_uiColour, TINT a_iUnk)
    : TUnk7F21A4EC(a_iUnk, a_uiColour, 1, 0, lbl_800A5004), m_pUnkB4(TNULL), m_pUnkB8(TNULL), m_iUnkBC(0)
{
}

TUnk7F038698::~TUnk7F038698()
{
}

void TUnk7F038698::Unk7F038730(TUnk7F038B90 *a_pEntry)
{
    if (m_pUnkB4 != TNULL)
        a_pEntry->Unk7F038C40(m_pUnkB4);
    else
        m_pUnkB4 = a_pEntry;
    AddChildTail(a_pEntry);
}

void TUnk7F038698::Unk7F038784(TFLOAT a_fUnk, TFLOAT a_fTop, TFLOAT a_fWidth)
{
    TFLOAT fY = a_fTop;
    m_fUnk34 = 0.0f;
    TUnk7F038B90 *pEntry = m_pUnkB4;
    m_fUnk38 = 0.0f;
    if (pEntry != TNULL) {
        do {
            TFLOAT fWidth, fHeight;
            pEntry->GetDimensions(fWidth, fHeight);
            fY += fHeight * 0.5f + pEntry->Unk17();
            pEntry->m_oTransform.SetTranslation(0.0f, fY);
            pEntry->m_iUnk2C = 1;
            pEntry->m_iUnk30 = 1;
            TFLOAT fMax = m_fUnk34;
            if (!(fMax >= fWidth))
                fMax = fWidth;
            m_fUnk34 = fMax;
            fY += fHeight * 0.5f + pEntry->Unk18();
            pEntry = pEntry->m_pUnk50;
        } while (pEntry != m_pUnkB4);
        Unk7F038AAC(pEntry);
    }
    if (a_fWidth != -1.0f)
        m_fUnk34 = a_fWidth;
    m_fUnk38 = fY + a_fUnk + a_fTop;
}

TINT TUnk7F038698::Unk7F0388EC(TFLOAT a_fDeltaTime, TINT *a_piButtons)
{
    TUnk7F038B90 *pEntry = m_pUnkB4;
    if (pEntry != TNULL) {
        do {
            pEntry->Unk13(a_fDeltaTime);
            pEntry = pEntry->m_pUnk50;
        } while (pEntry != m_pUnkB4);
        TINT iResult;
        if (m_pUnkB8 != TNULL && a_piButtons != TNULL) {
            if (*a_piButtons & 0x40) {
                T2GUITransform oTransform;
                TVector2 vPoint;
                pEntry = m_pUnkB4;
                do {
                    pEntry->Unk7F2ACF88(oTransform);
                    oTransform.Transform(vPoint, *(const TVector2 *)(a_piButtons + 1));
                    if (pEntry->Unk10(&vPoint.x)) {
                        Unk7F038AAC(pEntry);
                        break;
                    }
                    pEntry = pEntry->m_pUnk50;
                } while (pEntry != m_pUnkB4);
            }
            iResult = m_pUnkB8->Unk14((const TUINT32 *)a_piButtons);
            if (iResult == 0) {
                if (*a_piButtons & 1) {
                    TUnk7F038B90 *pSelected = m_pUnkB8;
                    TUnk7F038B90 *pNext = pSelected->m_pUnk4C;
                    while (pNext->m_pUnk4C != TNULL && !pNext->m_bEnabled) {
                        pNext = pNext->m_pUnk4C;
                        if (pNext == pSelected)
                            break;
                    }
                    if (pSelected != pNext)
                        Unk7F038AAC(pNext);
                } else if (*a_piButtons & 2) {
                    TUnk7F038B90 *pSelected = m_pUnkB8;
                    TUnk7F038B90 *pNext = pSelected->m_pUnk50;
                    while (pNext->m_pUnk50 != TNULL && !pNext->m_bEnabled) {
                        pNext = pNext->m_pUnk50;
                        if (pNext == pSelected)
                            break;
                    }
                    if (pSelected != pNext)
                        Unk7F038AAC(pNext);
                }
            }
        } else {
            iResult = 0;
        }
        return iResult;
    }
    return 0;
}

void TUnk7F038698::Unk7F038AAC(TUnk7F038B90 *a_pEntry)
{
    if (m_pUnkB8 != TNULL)
        m_pUnkB8->Unk12();
    m_pUnkB8 = a_pEntry;
    if (a_pEntry != TNULL) {
        if (m_iUnkBC == 1) {
            a_pEntry->RemoveFromParent();
            AddChildTail(m_pUnkB8);
        }
        m_pUnkB8->Unk11();
    }
}

TINT TUnk7F038698::Unk7F038B4C()
{
    if (m_pUnkB8 == TNULL)
        return -1;
    TINT i = 0;
    TUnk7F038B90 *pEntry = m_pUnkB4;
    do {
        if (m_pUnkB8 == pEntry)
            break;
        pEntry = pEntry->m_pUnk50;
        i++;
    } while (pEntry != m_pUnkB4);
    return i;
}
