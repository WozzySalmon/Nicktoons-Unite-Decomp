// Unit 0x7F16B3A8-0x7F16BF6C (was game/Unk7F16B3A8.cpp): APropShrinkable
// (include/game/APropShrinkable.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's inline
// SetName strings after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TPString8.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"
#include "toshi/TMath.h"
#include "game/APropShrinkable.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk80195870.h"
#include "game/AModelInstance.h"
#include "game/ATimmyWeapon.h"
#include "game/ASoundManager.h"
#include "game/TUnk801958E8.h"

TDEFINE_CLASS(APropShrinkable, AWorldPropStatic, 0x10000, 16);

APropShrinkable::APropShrinkable()
    : m_oUnk110(&m_qRotation, &m_vTranslation)
{
    m_vUnk150 = TVector4::VEC_ZERO;
    m_iUnk160 = 0;
    m_fUnk164 = 0.0f;
    m_fUnk168 = 20.0f;
    TVector4 *pScale = &m_vUnk170;
    pScale->x = 0.5f;
    pScale->y = 0.5f;
    pScale->z = 0.5f;
    pScale->w = 1.0f;
    m_iUnk180 = 0;
    m_fUnk184 = 0.0f;
    m_pFilter = new TUnk7F068444(this, -1);
    m_pUnk144 = m_pUnk20;
}

APropShrinkable::~APropShrinkable()
{
    m_pUnk20 = m_pUnk144;

    if (m_oUnk110.Unk2C())
        TUnk80195870::ms_pSingleton->Unk7F059FB8(&m_oUnk110);

    if (m_pFilter->m_pList != TNULL)
        m_pFilter->m_pList->Unk7F067DFC(3);

    delete m_pFilter;
}

void APropShrinkable::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    AWorldPropStatic::Unk7F0828CC(a_pProperties);

    TPString8 strModel;
    a_pProperties->Unk7F06A0D4(strModel, "ShrukenModel");
    TUnk80195870 *pManager = TUnk80195870::ms_pSingleton;
    {
        TString8 strName(strModel.GetString8().m_pBuffer);
        pManager->Unk7F059F60(&strName, &m_oUnk110);
    }

    m_oUnk110.m_iUnk20 = 0;
    TUnk7F067434 *pSet = m_oUnk110.GetModel()->m_pUnk18->m_pCollision;
    TUnk7F067DE0 *pList = new TUnk7F067DE0();
    pList->Unk7F067E24(pSet, (TUnk7F0674F8 *)m_oUnk110.GetModel()->m_pUnk04);
    m_pFilter->m_pList = pList;

    a_pProperties->Unk7F069E78(m_fUnk168, "ShrinkTime");

    TFLOAT fScale;
    if (a_pProperties->Unk7F069C10(fScale, "ShrinkScale") == TTRUE && !(fScale <= 0.0f)) {
        m_vUnk170.z = fScale * 0.01f;
        m_vUnk170.y = fScale * 0.01f;
        m_vUnk170.x = fScale * 0.01f;
    } else {
        a_pProperties->Unk7F069C10(m_vUnk170.x, "ShrinkScaleX");
        a_pProperties->Unk7F069C10(m_vUnk170.y, "ShrinkScaleY");
        a_pProperties->Unk7F069C10(m_vUnk170.z, "ShrinkScaleZ");
        m_vUnk170.x *= 0.01f;
        m_vUnk170.y *= 0.01f;
        m_vUnk170.z *= 0.01f;
    }
    if (m_fUnk168 == 0.0f)
        m_iUnk180 = 1;
}

void APropShrinkable::Unk7F082B04(const TVector4 &a_rcColour)
{
    AWorldPropStatic::Unk7F082B04(a_rcColour);
    m_vUnk150 = a_rcColour;
}

void APropShrinkable::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    switch (m_iUnk160) {
    case 1:
        if (!(m_fUnk184 >= 1.0f)) {
            m_fUnk184 += a_fDeltaTime;
            TFLOAT fTime = m_fUnk184;
            TFLOAT fScale = TMath::Min(fTime, 1.0f);
            TVector4 vScaled;
            TVector4 vDelta;
            vDelta = ms_vUnk - m_vUnk170;
            vScaled.Multiply(vDelta, fScale);
            m_oUnkD0.m_vUnk10 = ms_vUnk - vScaled;
            TVector4 vColour;
            vColour.Multiply(m_vUnk150, m_oUnkD0.m_vUnk10);
            AWorldPropStatic::Unk7F082B04(vColour);
        } else {
            m_iUnk160 = 3;
            m_oUnk110.m_iUnk20 = m_iUnk160;
            m_oUnkD0.m_iUnk20 = 0;
            m_fUnk184 = 1.0f;
        }
        break;
    case 2:
        if (!(2.0f * m_fUnk184 >= 1.0f)) {
            m_fUnk184 += a_fDeltaTime;
            TFLOAT fTime = 2.0f * m_fUnk184;
            TFLOAT fScale = TMath::Min(fTime, 1.0f);
            TVector4 vScaled;
            TVector4 vDelta;
            vDelta = ms_vUnk - m_vUnk170;
            vScaled.Multiply(vDelta, fScale);
            m_oUnkD0.m_vUnk10 = m_vUnk170 + vScaled;
        } else {
            m_iUnk160 = 0;
        }
        // fall through
    case 3:
        if (m_iUnk180 == 0) {
            m_fUnk164 -= a_fDeltaTime;
            if (!(m_fUnk164 > 0.0f)) {
                if (Unk7F16BDA4() != 0) {
                    m_oUnk110.m_iUnk20 = m_iUnk180;
                    m_oUnkD0.m_iUnk20 = 1;
                    m_iUnk160 = 2;
                    m_pUnk20 = m_pUnk144;
                    AWorldPropStatic::Unk7F082B04(m_vUnk150);
                    ASoundManager::ms_pSingleton->Unk7F03CE84(0x49, m_vTranslation.AsVector3(), -1.0f);
                } else {
                    m_fUnk164 = 0.5f;
                }
            }
        }
        break;
    }
    AWorldPropStatic::Unk7F082B5C(a_fDeltaTime);
}

void APropShrinkable::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    switch (a_iUnk) {
    case 4:
    case 5:
        if (m_iUnk160 == 0) {
            TUnk7F068444 *pFilter = m_pFilter;
            m_fUnk164 = m_fUnk168;
            m_iUnk160 = 1;
            m_pUnk20 = pFilter;
            ASoundManager::ms_pSingleton->Unk7F03CE84(0x48, m_vTranslation.AsVector3(), -1.0f);
            m_fUnk184 = 0.0f;
        }
        break;
    }
}

void APropShrinkable::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    AWorldPropStatic::Unk7F083FF4(a_rcTransform);
    m_pFilter->m_vUnk10 = m_vTranslation;
}

void APropShrinkable::Unk7F084118(const TVector4 &a_rcPosition)
{
    AWorldPropStatic::Unk7F084118(a_rcPosition);
    m_pFilter->m_vUnk10 = m_vTranslation;
}

TBOOL APropShrinkable::Unk7F16BDA4()
{
    TVector4 vStart = m_vTranslation;
    vStart.y -= m_vUnk150.y;
    return TUnk801958E8::ms_pSingleton->Unk7F062DA0(vStart, &m_vUnk150, m_pUnk20, TNULL, 2, 1, 0x27) == 0;
}

TVector4 APropShrinkable::ms_vUnk(1.0f, 1.0f, 1.0f, 1.0f);

// The original's last function constant, -1.0f, belongs to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT APropShrinkable_StrippedMinusOne() { return -1.0f; }
