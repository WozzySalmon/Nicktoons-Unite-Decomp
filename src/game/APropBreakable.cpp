// Unit 0x7F1605DC-0x7F1617F0: APropBreakable, a prop that takes damage
// from particular attack kinds and spawns debris/pickups when it breaks.
#include <new>
#include "game/APropBreakable.h"
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AModelInstance.h"
#include "game/AProjectileDebris.h"
#include "game/ANTWorldEntity.h"
#include "game/APlayerEntity.h"
#include "game/TUnk7F069E78.h"
#include "game/Unk7F1AA84C.h"
#include "game/ARandom.h"
#include "game/ASoundManager.h"
#include "game/TUnk7F14A874.h"
#include "game/TUnk80195C20.h"
#include "game/ANTEntityManager.h"
#include "toshi/TTextureFactory.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMatrix44.h"
#include "toshi/TUtil.h"

extern T2GlobalAllocator lbl_80197624 __asm__("lbl_80197624");
extern TPString8 lbl_80196E78 __asm__("lbl_80196E78");
extern TPooledString8 *lbl_80196F5C __asm__("lbl_80196F5C");

TINT Unk7F16C240() __asm__("fn_7F16C240");
TINT Unk7F16C368(const TCHAR *a_szName) __asm__("fn_7F16C368");
TINT Unk7F16C3D8(const TCHAR *a_szName) __asm__("fn_7F16C3D8");
TINT Unk7F16C440(TINT a_iUnk) __asm__("fn_7F16C440");
TINT Unk7F0768D4(TINT a_iUnk) __asm__("fn_7F0768D4");
TDEFINE_CLASS(APropBreakable, APropPickupable, 0x10000, 16);

APropBreakable::APropBreakable()
    : APropPickupable(1, 1),
      m_fUnk250(4.0f),
      m_fUnk254(7.0f),
      m_str258(),
      m_iUnk264(1),
      m_pUnk26C(TNULL),
      m_oVec270(&lbl_80197624, 4, 4),
      m_pUnk288(TNULL),
      m_iUnk28C(0),
      m_iUnk290(0),
      m_bUnk294(TTRUE)
{
    m_iUnk298 = 0x11D;
    m_ucUnkB8 |= 0x80;
    m_iUnk25C = 0xC;
    m_iUnk268 = m_iUnk264;
}

APropBreakable::~APropBreakable()
{
    m_oVec270.Clear();
    if (m_pAnimD0 != TNULL && m_pUnk288 != 0) {
        {
            ANamedAnimationSet *pSet = m_pAnimD0->m_oUnk18.m_pNamedAnimationSet;
        TRef<ANamedAnimationSet> oRef(pSet);
            oRef->Unk7F023B6C(m_pUnk288);
        }
        delete m_pUnk288;
    }
}

void APropBreakable::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    APropPickupable::Unk7F0828CC(a_pProperties);

    TPString8 oString;
    a_pProperties->Unk7F069F8C(oString, "Type");
    Unk7F16C368(oString.GetString8().m_pBuffer);
    m_iUnk260 = Unk7F16C240();
    a_pProperties->Unk7F069F8C(oString, "DebrisType");
    m_iUnk25C = Unk7F16C3D8(oString.GetString8().m_pBuffer);

    a_pProperties->Unk7F069AA8(m_iUnk264, "HitPoints");
    m_iUnk268 = m_iUnk264;
    a_pProperties->Unk7F069CC4(m_bUnk294, "Pickupable");
}

void APropBreakable::Unk92(const TMatrix44 &a_rcMatrix, const TVector4 &a_rcVec, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3, TINT a_iUnk4)
{
    TMatrix44 oMatrix = a_rcMatrix;
    TVector4 oVec = a_rcVec;
    APropPickupable::Unk88(&oMatrix.AsBasisVector4(BASISVECTOR_RIGHT), &oVec, (const TCHAR *)a_iUnk1, 1, 1);

    Unk7F16C368("empty");
    Unk7F16C240();
    m_iUnk260 = 2;
    m_iUnk298 = 0x11C;
    m_iUnk268 = a_iUnk2;
    m_iUnk264 = a_iUnk2;
    if (m_str258.m_pPtr != lbl_80196F5C)
        m_str258 = lbl_80196F5C;
    m_bUnk294 = TTRUE;
}

TBOOL APropBreakable::Unk7F0846A4(ANTWorldEntity *)
{
    TBOOL bResult = TFALSE;
    if (m_bUnk294 && Unk86() != 1)
        bResult = TTRUE;
    return bResult;
}

void APropBreakable::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    // The shared slot's first argument is main's void * to a TObject; the
    // entity's TObject base sits at 0x18.
    TObject &rObject = *static_cast<TObject *>(a_pUnk);
    ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
    if (Unk7F0846C4() != 0 && a_iUnk != 0x89 && a_iUnk != 0x8A)
        return;

    TUnk7F1615ECEntry oKey;
    oKey.m_iUnk0 = a_iUnk;
    TUnk7F1615ECEntry oEntry(a_iUnk, 0.75f);
    T2DynamicVector<TUnk7F1615ECEntry>::Iterator oFound = m_oVec270.Find(oKey);
    T2DynamicVector<TUnk7F1615ECEntry>::Iterator oEnd = m_oVec270.End();
    if (oFound == oEnd) {
        m_oVec270.PushBack(oEntry);
        m_iUnk268 -= Unk7F0768D4(a_iUnk);
    }

    if (a_iUnk > 0x6C) {
        if (a_iUnk >= 0x88 && a_iUnk <= 0x8A) {
            APropPickupable::Unk7F084650(&rObject, a_iUnk, a_pOut);
            return;
        }
    } else if (a_iUnk < 0x6A) {
        if (a_iUnk >= 0x1A && a_iUnk <= 0x1C) {
            TINT iResult = Unk7F0846C4();
            if (iResult == 1)
                m_iUnk28C = iResult;
        }
    } else {
        ANTCharEntity &rChar = static_cast<ANTCharEntity &>(rEntity);
        m_iUnk268 -= rChar.Unk7F08045C();
    }
    if (m_iUnk268 <= 0 && m_iUnk264 > 0) {
        if (Unk7F0846C4() == 0) {
            m_iUnk28C = 1;
            Unk7F160F98(&rEntity, a_iUnk, a_pOut);
        }
    }
}

void APropBreakable::Unk96()
{
    if (m_iUnk298 != -1)
        ASoundManager::ms_pSingleton->Unk7F03CE84(m_iUnk298, m_vTranslation.AsVector3(), -1.0f);

    Unk7F08461C(0);
    TVector4 vPos = m_vTranslation;
    const TString8 *pString = &TPString8::ms_sEmpty;
    if (m_str258.m_pPtr)
        pString = &m_str258.m_pPtr->m_oString;
    if (pString->m_iExcessLen != 0)
        TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(m_str258, vPos, TVector4::VEC_NEGY, TTRUE);

    if (m_iUnk25C != 0xC) {
        AProjectileDebris *aDebris[10];
        TINT iCount = 0;
        TINT iIndex = 0;
        for (;;) {
            TVector4 vDir;
            Unk7F1AAA8C(vDir, 2, 4, m_fUnk250, m_fUnk254);
            TVector4 vDirCopy = vDir;
            aDebris[iIndex] = (AProjectileDebris *)TUnk80195C20::ms_pSingleton->Unk7F16D5C4(7, m_vTranslation, vDirCopy);
            if (aDebris[iIndex]) {
                TVector4 vScale(1.0f, 1.0f, 1.0f, 1.0f);
                aDebris[iIndex]->Unk7F17B148(m_iUnk25C, vScale);
                aDebris[iIndex]->m_pUnk40 = this;
            }
            if (Unk7F16C440(m_iUnk25C) - 1 > iCount) {
                iCount++;
                iIndex++;
                if (iCount <= 9)
                    continue;
            }
            break;
        }
    }

    TUnk7F13ED24 *pList = this;
    if (pList->Unk7F13F218() != TNULL) {
        ANTWorldEntity *pEntity = pList->Unk7F13F218();
        pEntity->Unk7F08467C(this, 0);
    }
    ANTEntityManager::ms_pSingleton->Unk7F0807D8(this);
}

void APropBreakable::Unk7F160F98(ANTWorldEntity *a_pEntity, TINT a_iUnk, TVector4 *a_pUnk)
{
    if (m_pUnk26C) {
        m_pUnk26C->Unk179(a_pEntity, a_iUnk, 0);
        Unk94(0);
    }
}

void APropBreakable::Unk7F161004()
{
    TVector4 vUnk;
    Unk7F1AAA8C(vUnk, 2, 4, 3.0f, 6.0f);
    ANTWorldEntity *pPickup = TUnk7F14A874::ms_pSingleton->Unk7F14AA28(m_iUnk260);
    if (pPickup) {
        ANTWorldEntityAnimated *pAnimated = static_cast<ANTWorldEntityAnimated *>(pPickup);
        TMatrix44 m = Unk7F083F24();
        TMatrix44 *pMatrix = &m;
        pAnimated->Unk7F083FF4(*pMatrix);
        pAnimated->Unk7F084118(m_vTranslation);
        pAnimated->Unk7F0860B8();
    }
}

TBOOL APropBreakable::Unk94(TUnk7F1610D0 *a_pTarget)
{
    if (m_pUnk26C != TNULL)
        return TFALSE;
    m_pUnk26C = a_pTarget;
    return TTRUE;
}

void APropBreakable::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    APropPickupable::Unk7F082B5C(a_fDeltaTime);
    TINT iState = m_iUnk28C;
    if (iState == 1) {
        if (m_pUnk288 != 0) {
            if (m_iUnk290 == 0) {
                m_pAnimD0->PlayAnimation(lbl_80196E78);
                m_iUnk290 = iState;
            }
            TBOOL bReady = m_pAnimD0->m_oUnk18.Unk7F024BC8() != TNULL;
            if (!bReady) {
                Unk7F084654();
                Unk7F161004();
            }
        } else {
            Unk7F084654();
            Unk7F161004();
        }
    }
    for (TINT i = 0; i < m_oVec270.Size(); i++) {
        TUnk7F1615ECEntry *pEntry = &m_oVec270[i];
        pEntry->m_fUnk4 -= a_fDeltaTime;
        if (!(pEntry->m_fUnk4 > 0.0f)) {
            m_oVec270.Erase(m_oVec270.Find(*pEntry));
        }
    }
}

TFLOAT APropBreakable::UnkStrippedZero2() { return 0.0f; }

void APropBreakable::Unk91()
{
    m_iUnk290 = 0;
    m_iUnk28C = 0;
    Unk95();
    APropPickupable::Unk91();
}

void APropBreakable::Unk7F084654()
{
    ANamedAnimationSet *pSet;
    {
        ANamedAnimationSet *pOld = m_pAnimD0->m_oUnk18.m_pNamedAnimationSet;
        TRef<ANamedAnimationSet> oOld(pOld);
        pSet = oOld.Get();
    }
    m_pUnk288 = new TUnk7F022F6C(&lbl_80197624);
    TUnk7F023748 oVec;
    oVec.Initialise();
    TBOOL bSuccess;
    {
        TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
        bSuccess = m_pUnk288->Unk7F02322C(&lbl_80196E78, oModel->Unk7F05BBAC(), oVec);
    }
    if (bSuccess) {
        pSet->Unk7F023B34(m_pUnk288);
    } else {
        delete m_pUnk288;
        m_pUnk288 = TNULL;
    }
    APropPickupable::Unk7F084654();
}

inline TINT APropBreakable::Unk7F084694() { return 1; }
inline TUnk7F1610D0 *APropBreakable::Unk93() { return m_pUnk26C; }
inline void APropBreakable::Unk95() { m_iUnk268 = m_iUnk264; }
inline TINT APropBreakable::Unk7F084688() { return m_iUnk268 <= 0 ? 1 : 0; }
