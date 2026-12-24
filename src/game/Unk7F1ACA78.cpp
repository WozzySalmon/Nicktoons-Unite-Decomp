// game/Unk7F1ACA78.cpp (0x7F1ACA78-0x7F1AD0C0): a box with a list of names
// and the trajectory helper TUnk7F1ACC00. AIMoveGoal_t's reset after it is
// in game/Unk7F1AD0C0.cpp.

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc" (TRenderName.h's "" and "[ERROR]" message, then the two HAL
// names), so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/TUnk7F1ACA78.h"
#include "game/TUnk7F1ACC00.h"
#include "toshi/TMemory.h"
#include "toshi/TRenderContext.h"

TFLOAT Unk7F312088(TFLOAT a_fValue) __asm__("fn_7F312088");

void TUnk7F1ACA78::Init(const TVector3 *a_pCentre, const TVector3 *a_pHalfExtents, const TCHAR *const *a_ppNames,
                        TINT a_iNumNames)
{
    m_oCentre = *a_pCentre;
    m_oHalfExtents = *a_pHalfExtents;
    m_oNames.Clear();
    for (TINT i = 0; i < a_iNumNames; i++) {
        TString8 oName(a_ppNames[i], TNULL);
        m_oNames.PushBack(oName);
    }
}

TBOOL TUnk7F1ACA78::Unk7F1ACB20(const TVector3 *a_pPoint)
{
    TBOOL bResult = TFALSE;
    if (ContainsPoint(*a_pPoint) || IntersectsSphere(*(const TSphere *)a_pPoint))
        bResult = TTRUE;
    return bResult;
}

TUnk7F1ACBStack *TUnk7F1ACA78::GetNames()
{
    return &m_oNames;
}

void *TUnk7F1ACBStack::Back()
{
    return (TUINT8 *)Blocks()[(m_iCount - 1) / m_iBlockItems] + ((m_iCount - 1) % m_iBlockItems) * m_iItemSize;
}

void TUnk7F1ACBStack::PushBack(const TString8 &a_rString)
{
    Push();
    void *pSlot = Back();
    if (pSlot != TNULL)
        new (pSlot) TString8(a_rString, TNULL);
}

TUnk7F1ACC00::TUnk7F1ACC00()
{
    m_vUnk00 = TVector4::VEC_ZERO;
    m_vUnk10 = TVector4::VEC_ZERO;
    m_vUnk20 = TVector4::VEC_ZERO;
    m_fUnk34 = 0.0f;
    m_fUnk38 = 1.0f;
    m_iUnk3C = 0;
}

TUnk7F1ACC00::TUnk7F1ACC00(TVector4 &a_rOut, const TVector4 &a_rStart, const TVector4 &a_rEnd, TFLOAT a_fValue)
{
    m_vUnk00 = TVector4::VEC_ZERO;
    m_vUnk10 = TVector4::VEC_ZERO;
    m_vUnk20 = TVector4::VEC_ZERO;
    m_fUnk34 = 0.0f;
    m_fUnk38 = 1.0f;
    m_iUnk3C = 0;
    Unk7F1ACD90(a_rOut, a_rStart, a_rEnd, a_fValue);
}

TUnk7F1ACC00::~TUnk7F1ACC00()
{
}

TBOOL TUnk7F1ACC00::Unk7F1ACD90(TVector4 &a_rOut, const TVector4 &a_rStart, const TVector4 &a_rEnd, TFLOAT a_fValue)
{
    m_fUnk30 = 0.0f;
    TFLOAT fA = a_rOut.y * (a_rStart.y - a_fValue);
    TFLOAT fB = a_rOut.y * (a_rEnd.y - a_fValue);
    TFLOAT fUp = Unk7F312088(fA);
    TFLOAT fDown = Unk7F312088(fB);
    m_fUnk34 = (1.0f / a_rOut.y) * (fUp + fDown);
    m_vUnk00.y = a_rOut.y;
    m_vUnk10.y = Unk7F312088(a_rOut.y * (a_rStart.y - a_fValue)) * -2.0f;
    TFLOAT fInvTime = 1.0f / m_fUnk34;
    m_vUnk10.x = fInvTime * (a_rEnd.x - a_rStart.x);
    m_vUnk10.z = fInvTime * (a_rEnd.z - a_rStart.z);
    m_vUnk20 = a_rStart;
    m_fUnk30 = m_fUnk34;
    TVector4 vPos;
    Unk7F1ACF3C(vPos, 0.0f);
    vPos.Substract(a_rEnd);
    m_fUnk30 = 0.0f;
    m_iUnk3C = 1;
    // The original returns nothing here either (see the header).
}

TBOOL TUnk7F1ACC00::Unk7F1ACF14(TFLOAT a_fDeltaTime)
{
    m_fUnk30 = m_fUnk30 + a_fDeltaTime * m_fUnk38;
    return m_fUnk30 <= m_fUnk34;
}

void TUnk7F1ACC00::Unk7F1ACF3C(TVector4 &a_rOut, TFLOAT a_fValue)
{
    TFLOAT fTime = m_fUnk30 + a_fValue;
    if (fTime > m_fUnk34)
        fTime = m_fUnk34;
    a_rOut = m_vUnk00 * (fTime * fTime) + m_vUnk10 * fTime + m_vUnk20;
}
