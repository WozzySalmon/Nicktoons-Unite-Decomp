// Unit 0x7F1EF3F8-0x7F1F0074: AShieldTimmy (include/game/AShieldTimmy.h),
// Timmy's shield. Its three impact effects are the class constructed by
// fn_7F1EE95C in the unit before this one.

#include <new>
#include "toshi/TTextureFactory.h" // its inline functions write this unit's first strings
#include "game/AAnimationBreakpointParticles.h"
#include "game/ARandom.h"
#include "game/AShieldTimmy.h"

TDEFINE_CLASS_NORUNTIME(AShieldTimmy, AShield, 0x10000, 1);

TUnk7F1EF680List g_oShieldTimmyFreeList;

AShieldTimmy::AShieldTimmy(void *a_pOwner)
    : AShield(lbl_80197028, TString8("fx_ttshieldglow"), a_pOwner, 1.0f),
      m_pUnk180(TNULL)
{
    TUnk7F1ED53C **pp = m_apUnk150;
    TINT i = 3;
    do {
        *pp = new TUnk7F1EE95C;
        ++pp;
    } while (--i);
    m_iUnk170 = 0x66;
}

AShieldTimmy::~AShieldTimmy()
{
    TUnk7F1ED53C **pp = m_apUnk150;
    TINT i = 3;
    do {
        TUnk7F1ED53C *p = *pp++;
        if (p)
            delete p;
    } while (--i);
    Unk7F1EF680();
}

void AShieldTimmy::Unk7F1ECAC4()
{
    AShield::Unk7F1ECAC4();
    TFLOAT fMin = 0.25f;
    TFLOAT fMax = 0.45f;
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    m_fUnk184 = fMin + (fMax - fMin) * pRandom->GetFloat();
    void *pEffect = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_80197258, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
    if (pEffect != TNULL)
        m_pUnk180 = ((AParticleSystemGeneric *)pEffect)->Unk7F22CE88(lbl_80197258);
}

void AShieldTimmy::Unk7F1EF680()
{
    while (!m_oList.IsEmpty()) {
        TUnk7F1EF680List::Iterator it = m_oList.Begin();
        T2GenericDList::Node *pNode = it.m_pNode;
        TUnk7F1EF680List::Iterator itCopy(pNode);
        TUnk7F1EF680List::Iterator itNext = m_oList.Erase(itCopy);
        g_oShieldTimmyFreeList.PushBack((TUnk7F1EFFE8 *)pNode);
    }
}

void AShieldTimmy::Unk7F1ECBF8()
{
    if (m_iUnk15C != 0) {
        AShield::Unk7F1ECBF8();
        Unk7F1EF680();
        if (m_pUnk180 != TNULL) {
            m_pUnk180->m_pUnkC->m_pUnk0->Unk7F22CF48(0, 1);
            m_pUnk180 = TNULL;
        }
    }
}

void AShieldTimmy::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk15C != 0) {
        AShield::Unk7F082B5C(a_fDeltaTime);
        m_fUnk184 -= a_fDeltaTime;
        if (!(m_fUnk184 > 0.0f)) {
            TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
            TFLOAT fMin = 0.25f;
            TFLOAT fMax = 0.45f;
            m_fUnk184 = fMin + (fMax - fMin) * pRandom->GetFloat();
            if (g_oShieldTimmyFreeList.IsEmpty() == 0 && m_pUnk180 != TNULL) {
                AParticle *pParticle = m_pUnk180->Unk7F233D80();
                if (pParticle != TNULL) {
                    TFLOAT fMinusX = -1.0f;
                    TFLOAT fX = 2.0f * pRandom->GetFloat() + fMinusX;
                    TFLOAT fMinusY = -1.0f;
                    TFLOAT fY = 2.0f * pRandom->GetFloat() + fMinusY;
                    TFLOAT fMinusZ = -1.0f;
                    TFLOAT fZ = 2.0f * pRandom->GetFloat() + fMinusZ;
                    TVector4 vDirection(fX, fY, fZ, 1.0f);
                    vDirection.Normalise();

                    TVector4 vPosition = m_vTranslation;
                    vPosition.y += lbl_80198384;
                    TVector4 vOffset;
                    vOffset.Multiply(vDirection, lbl_80198388);
                    pParticle->m_vUnk10 = vPosition + vOffset;

                    TUnk7F1EFFE8 *pEntry = g_oShieldTimmyFreeList.PopBack();
                    pEntry->m_pUnk8 = pParticle;
                    pEntry->m_vUnk10 = vOffset;
                    m_oList.PushBack(pEntry);
                }
            }
        }
    }
}

void AShieldTimmy::Unk7F084118(const TVector4 &a_rcPosition)
{
    AShield::Unk7F084118(a_rcPosition);

    TVector4 vPosition = a_rcPosition;
    vPosition.y += lbl_80198384;
    TUnk7F1EF680List::Iterator it = m_oList.Begin();
    for (;;) {
        TUnk7F1EFFE8 *pEntry = (TUnk7F1EFFE8 *)it.m_pNode;
        AParticle *pParticle = pEntry->m_pUnk8;
        TINT iExpired = pParticle->m_fLifeTime != -1.0f
            ? (TINT)(pParticle->m_fAge >= pParticle->m_fLifeTime) : 0;
        if (iExpired != 0 || pParticle->m_pUnk50 != m_pUnk180) {
            TUnk7F1EF680List::Iterator itCopy(it);
            m_oList.Erase(itCopy);
            g_oShieldTimmyFreeList.PushBack((TUnk7F1EFFE8 *)it.m_pNode);
        } else {
            TVector4 vNew = vPosition + pEntry->m_vUnk10;
            pParticle->m_vUnk10 = vNew;
            pEntry->m_vUnk10 = vNew;
            it++;
        }
        TUnk7F1EF680List::Iterator end = m_oList.End();
        if (it.m_pNode == end.m_pNode)
            break;
    }
}

void AShieldTimmy::Unk7F1ECD24(const TVector4 &a_rPosition, const TVector4 &a_rDirection)
{
    AShield::Unk7F1ECD24(a_rPosition, a_rDirection);
    void *pEffect = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
        lbl_80197208, a_rPosition, a_rDirection, 1);
    AParticleEmitter *pObj = ((AParticleSystemGeneric *)pEffect)->Unk7F22CE88(lbl_80197208);
    pObj->Unk7F233DBC(pObj->m_pUnkC->m_pUnk4->m_iUnkA8);
}

void TUnk7F1EF680List::Unk7F1EFD44()
{
    for (TINT i = 4; i != 0; i--) {
        TUnk7F1EFFE8 *p = new TUnk7F1EFFE8;
        g_oShieldTimmyFreeList.PushBack(p);
    }
}

void TUnk7F1EF680List::Unk7F1EFDAC()
{
    g_oShieldTimmyFreeList.DeleteAll();
}

