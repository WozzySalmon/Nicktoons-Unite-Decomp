// Unit 0x7F1684F4-0x7F16A238 (was game/Unk7F1684F4.cpp): APropPickupable.
#include <new>
// Nothing here calls them, but the original's .rodata has TRenderName.h's
// "[ERROR] %s is to long..." and TTextureFactory.h's two HAL names after
// "bad_alloc", so the file includes them or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/APropPickupable.h"
#include "game/AModelInstance.h"
#include "game/AAnimatableObject.h"
#include "game/ANTWorldEntity.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk80197CFC.h"
#include "game/AWeaponShrinkGunTargets.h"
#include "game/TUnk7F168320.h"
#include "game/APropSnapTo.h"
#include "game/TUnk7F068444.h"
#include "game/TUnk7F0A7C68.h"
#include "game/ANTEntityManager.h"
#include "game/ACameraCollisionEdge.h"
#include "game/TUnk801958E8.h"
#include "game/AEntityHash.h"
#include "toshi/TMath.h"
#include "toshi/TQuaternion.h"

TDEFINE_CLASS(APropPickupable, AWorldPropAnimated, 0x10000, 16);

extern TQuaternion lbl_8012EEC0;

extern TFLOAT Unk7F312088(TFLOAT a_fValue) __asm__("fn_7F312088");

// The static initialiser builds this search volume from (4, -8, 4, 1).
static TVector4 s_vAPropPickupable(4.0f, -8.0f, 4.0f, 1.0f);

APropPickupable::APropPickupable(TINT a_i188, TINT a_i18C)
    : TUnk7F168064()
{
    m_vUnk170 = TVector4::VEC_ZERO;
    m_fUnk184 = 18.0f;
    m_iUnk188 = a_i188;
    m_iUnk18C = a_i18C;
    m_fUnk190 = 1.0f;
    m_iUnk180 = 0;
    m_pUnk194 = TNULL;
    m_iUnk198 = 0;
    m_iUnk19C = 0;
    m_iUnk1A0 = 0;
    m_iUnk1A4 = 0;
    m_iUnk1A8 = 0;
    m_oMat1B0 = TMatrix44::IDENTITY;
    m_fUnk1F4 = 5.0f;
    m_fUnk1F8 = 0.4f;
    m_iUnk1F0 = 0;
    m_iUnk1FC = 1;
    m_iUnk204 = 1;
    m_fUnk200 = 0.1f;
    m_pUnk208 = TNULL;
    m_iUnk20C = 0;
    m_qUnk220 = lbl_8012EEC0;
    m_qUnk230 = lbl_8012EEC0;
    m_fUnk240 = 1.0f;
    m_fUnk244 = 0.0f;
    m_iUnk248 = 0;
}

APropPickupable::APropPickupable(TFLOAT a_f190, TINT a_i188, TINT a_i18C, TFLOAT a_f1F8, TFLOAT a_f200)
    : TUnk7F168064()
{
    m_vUnk170 = TVector4::VEC_ZERO;
    m_fUnk184 = 18.0f;
    m_iUnk188 = a_i188;
    m_iUnk18C = a_i18C;
    m_fUnk190 = a_f190;
    m_iUnk180 = 0;
    m_pUnk194 = TNULL;
    m_iUnk198 = 0;
    m_iUnk19C = 0;
    m_iUnk1A0 = 0;
    m_iUnk1A4 = 0;
    m_iUnk1A8 = 0;
    m_oMat1B0 = TMatrix44::IDENTITY;
    m_iUnk1F0 = 0;
    m_iUnk1FC = 1;
    m_fUnk1F4 = 5.0f;
    m_fUnk1F8 = a_f1F8;
    m_fUnk200 = a_f200;
    m_iUnk204 = 1;
    m_pUnk208 = TNULL;
    m_iUnk20C = 0;
    m_qUnk220 = lbl_8012EEC0;
    m_qUnk230 = lbl_8012EEC0;
    m_fUnk240 = 1.0f;
    m_fUnk244 = 0.0f;
    m_iUnk248 = 0;
}

APropPickupable::~APropPickupable()
{
}

void APropPickupable::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    AWorldPropAnimated::Unk7F0828CC(a_pProperties);

    TFLOAT fWeight;
    if (a_pProperties->Unk7F069C10(fWeight, "ObjectWeight"))
        m_fUnk190 = fWeight;
    TINT iBreakOnThrow;
    if (a_pProperties->Unk7F069CC4(iBreakOnThrow, "BreakOnThrow"))
        m_iUnk18C = iBreakOnThrow;
    TINT iDamageEnemies;
    if (a_pProperties->Unk7F069CC4(iDamageEnemies, "DamageEnemies"))
        m_iUnk188 = iDamageEnemies;
    TINT iRespawn;
    if (a_pProperties->Unk7F069CC4(iRespawn, "Respawn"))
        m_iUnk1A4 = iRespawn;
    TINT iRespawnOnBreak;
    if (a_pProperties->Unk7F069CC4(iRespawnOnBreak, "RespawnOnBreak"))
        m_iUnk1A8 = iRespawnOnBreak;
    TINT iCanBeThrown;
    if (a_pProperties->Unk7F069CC4(iCanBeThrown, "CanBeThrown"))
        m_iUnk1FC = iCanBeThrown;
}

void APropPickupable::Unk88(TVector4 *a_pVectors, TVector4 *a_pVector,
                            const TCHAR *a_szName, TINT a_iUnk18C, TINT a_iUnk1FC)
{
    TMatrix44 oMatrix = *reinterpret_cast<const TMatrix44 *>(a_pVectors);
    TVector4 oVec = *a_pVector;
    AWorldPropAnimated::Unk7F13D4A4(&oMatrix, &oVec, a_szName, (void *)a_iUnk18C);
    m_iUnk18C = a_iUnk18C;
    m_iUnk1FC = a_iUnk1FC;
    Unk7F084654();
}

void APropPickupable::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Unk7F082B5C(a_fDeltaTime);

    if (m_iUnk1A4 == 1 || (m_iUnk248 == 1 && m_iUnk1A8 == 1)) {
        switch (m_iUnk1F0) {
        case 1:
            m_fUnk1F4 -= a_fDeltaTime;
            if (m_fUnk1F4 <= 0.0f) {
                Unk7F08461C(0);
                m_iUnk1F0 = 2;
                m_fUnk1F4 = 3.0f;
            }
            break;
        case 2:
            m_fUnk1F4 -= a_fDeltaTime;
            if (m_fUnk1F4 <= 0.0f) {
                Unk7F08461C(1);
                m_iUnk1F0 = 0;
                Unk7F083FF4(m_oMat1B0);
                m_iUnk248 = 0;
                m_ucUnkB8 &= ~0x40;
            }
            break;
        }
    }

    if (m_iUnk198 == 1)
        return;
    if ((m_ucUnkB8 & 0x10) == 0 && m_iUnk204 == 1)
        return;
    if (m_vTranslation.y > 200.0f)
        return;

    if (m_iUnk20C == 1) {
        m_fUnk244 += a_fDeltaTime;
        if (m_fUnk244 * m_fUnk240 <= 1.0f) {
            TFLOAT fProgress = m_fUnk244 * m_fUnk240;
            TQuaternion oQuat;
            TQuaternion::Slerp(oQuat, m_qUnk230, m_qUnk220, fProgress > 1.0f ? 1.0f : fProgress);
            TMatrix44 oMatrix;
            oMatrix.SetFromQuaternion(oQuat);
            TVector4 oPos(m_vTranslation.x, m_vTranslation.y, m_vTranslation.z, m_vTranslation.w);
            Unk7F084118(oPos);
        }
    }

    m_vUnk170.w += m_fUnk184 * a_fDeltaTime;
    if (m_vUnk170.w > 18.0f)
        m_vUnk170.w = 18.0f;
    if (m_vUnk170.MagnitudeSq() <= 0.0f)
        return;

    TVector4 oDir(m_vUnk170);
    oDir.Multiply(a_fDeltaTime);
    TFLOAT fMag = oDir.Magnitude();
    oDir.Divide(fMag);
    TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
    TUnk7F168320 oCallback(this);
    if (m_iUnk19C)
        oCallback.m_pUnk8 = m_pUnk194;

    TVector4 oStart = m_vTranslation;
    TVector4 oEnd = oStart;
    oEnd.Add(oDir);
    TVector4 oHitPos;
    TFLOAT fDelta = fMag;
    TINT iOut = 0;
    TUnk7F068444 *pHit = static_cast<TUnk7F068444 *>(TUnk801958E8::ms_pSingleton->Unk7F063110(
        oStart, oEnd, oDir, &fDelta, &oHitPos, 0.0f, &iOut, m_pUnk20, 0, 0, 0, 0));
    if (m_iUnk19C == 1 && oCallback.m_iUnkC == 0)
        m_iUnk19C = oCallback.m_iUnkC;

    if (pHit == TNULL) {
        TVector4 oOffset(oDir);
        oOffset.Multiply(fMag * 0.95f);
        TVector4 oPos(m_vTranslation.x + oOffset.x, m_vTranslation.y + oOffset.y,
                      m_vTranslation.z + oOffset.z, m_vTranslation.w);
        Unk7F084118(oPos);
        if (m_iUnk20C == 1 && m_pUnk210) {
            ANTWorldEntity *pTarget = m_pUnk210;
            if ((m_vTranslation.z - pTarget->m_vTranslation.z) * (m_vTranslation.z - pTarget->m_vTranslation.z) +
                    (m_vTranslation.x - pTarget->m_vTranslation.x) * (m_vTranslation.x - pTarget->m_vTranslation.x) <= 0.01f) {
            m_vUnk170 = TVector4::VEC_ZERO;
            m_vUnk170.w = 0.0f;
            pTarget->Unk7F08467C(this, 0);
            m_iUnk20C = 0;
            m_pUnk210 = TNULL;
        }
        }
    } else {
        if (m_iUnk180 == 1) {
            if (m_iUnk18C == 1) {
                Unk7F169F20(*pHit->m_pUnk34);
                m_iUnk248 = 1;
            }
            if (m_iUnk188 == 1)
                Unk7F169F7C();
        } else if (Unk90() == 1) {
            Unk7F169F20(*pHit->m_pUnk34);
            m_iUnk248 = 1;
            if (m_iUnk188 == 1)
                Unk7F169F7C();
        }

        TObject *pObject = pHit->m_pUnk34;
        if (pObject->GetClass()->IsA(&ANTWorldEntity::ms_oClass) != 0) {
            TVector4 oVec;
            TPooledString8 *pOldName = TNULL;
            ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(*pObject);
            rEntity.Unk7F0836B8(*pObject, &pHit->m_vUnk10, &oVec, &pOldName);
            delete pOldName;
        }
        if (m_vUnk170.Magnitude() <= m_fUnk184 * a_fDeltaTime) {
            m_vUnk170 = TVector4::VEC_ZERO;
            m_iUnk204 = 1;
        } else {
            TFLOAT fDot = 2.0f * m_vUnk170.Unk7F299154(oDir);
            TVector4 oScaled(oDir);
            oScaled.Multiply(fDot);
            m_vUnk170.x -= oScaled.x;
            m_vUnk170.y -= oScaled.y;
            m_vUnk170.z -= oScaled.z;
            m_vUnk170.Multiply(m_fUnk1F8);
            TFLOAT fDot2 = TMath::Abs(oDir.Unk7F299154(TVector4::VEC_NEGY));
            if (!(fDot2 < 1.0f)) {
                m_vUnk170.x -= m_vUnk170.x * m_fUnk200 * fDot2;
                m_vUnk170.w -= m_vUnk170.w * m_fUnk200 * fDot2;
            }
        }
    }
}

void APropPickupable::Unk7F084650(void *a_pObject, TINT a_iId, TVector4 *a_pOut)
{
    if (a_iId == 0x88) {
        m_pUnk194 = static_cast<ANTWorldEntity *>(static_cast<TObject *>(a_pObject));
        m_iUnk198 = 1;
        return;
    }
    if (a_iId < 0x68 || a_iId > 0x8A)
        return;

    if (a_iId == 0x68) {
        Unk7F08461C(0);
        m_iUnk248 = 1;
        return;
    }

    ANTWorldEntity *pEntity = Unk7F169D44();
    if (pEntity != TNULL) {
        TVector4 oDiff = pEntity->m_vTranslation - m_vTranslation;
        TVector4 oDir = oDiff;
        oDir.NormaliseXZ();
        TVector4 oUp = Unk7F084050();
        TBOOL bFound = 0;
        if (oDir.Unk7F299154(oUp) + oDir.Unk7F299154(oDiff) > 0.0f ||
            TVector4::DistanceXZ(pEntity->m_vTranslation, m_vTranslation) <= 0.25f)
            bFound = 1;
        if (bFound) {
            TFLOAT fScale = Unk7F312088(2.0f * TMath::Abs(oUp.y - pEntity->m_vTranslation.y) / m_fUnk184);
            m_vUnk170 = oDiff;
            m_vUnk170.w = 0.0f;
            m_vUnk170.Divide(fScale);
            TFLOAT fMag = m_vUnk170.Magnitude();
            if (fMag > 5.0f || fMag < 0.5f) {
                TMath::Clip(fMag, 0.5f, 5.0f);
                TVector4 oStep = oDiff;
                oStep.Divide(TVector4::DistanceXZ(m_vTranslation, pEntity->m_vTranslation) / fMag);
                m_vUnk170 = oStep;
                m_vUnk170.w = 0.0f;
                m_vUnk170.w = TMath::Abs(oUp.y - pEntity->m_vTranslation.y) / fMag - fMag * 9.0f;
            }
            m_iUnk20C = 1;
            m_pUnk210 = pEntity;
            if (fScale > 0.3f) {
                m_vUnk170.x = pEntity->m_vTranslation.x - m_vTranslation.x;
                m_vUnk170.y = pEntity->m_vTranslation.y - m_vTranslation.y;
                m_vUnk170.z = pEntity->m_vTranslation.z - m_vTranslation.z;
                Unk7F083FF4(pEntity->Unk7F083F24());
            } else {
                TMatrix44 oMatrix = pEntity->Unk7F083F24();
                m_vTranslation = Unk7F084050();
                TQuaternion oQuat;
                oQuat.Unk7F293890(oMatrix);
                m_qUnk230 = oQuat;
                m_qUnk220.Unk7F293890(pEntity->Unk7F083F24());
                m_fUnk244 = 0.0f;
                m_fUnk240 = 1.0f / fScale;
            }
        } else {
            m_pUnk210 = TNULL;
            m_iUnk20C = 0;
            TVector4 oDir = Unk7F084050();
            m_vUnk170 = oDir;
            m_vUnk170.w = 1.0f;
            m_vUnk170.NormaliseXZ();
            if (a_iId == 0x89) {
                m_vUnk170.x *= 1.5f;
                m_vUnk170.y *= 1.5f;
                m_vUnk170.w = -1.5f;
            } else {
                m_vUnk170.x *= s_vAPropPickupable.x / m_fUnk190;
                m_vUnk170.y *= s_vAPropPickupable.z / m_fUnk190;
                m_vUnk170.w = s_vAPropPickupable.y / m_fUnk190;
            }
        }
    } else {
        m_pUnk210 = TNULL;
        m_iUnk20C = 0;
        TVector4 oDir = Unk7F084050();
        m_vUnk170 = oDir;
        m_vUnk170.w = 1.0f;
        m_vUnk170.NormaliseXZ();
        if (a_iId == 0x89) {
            m_vUnk170.x *= 1.5f;
            m_vUnk170.y *= 1.5f;
            m_vUnk170.w = -1.5f;
        } else {
            m_vUnk170.x *= s_vAPropPickupable.x / m_fUnk190;
            m_vUnk170.y *= s_vAPropPickupable.z / m_fUnk190;
            m_vUnk170.w = s_vAPropPickupable.y / m_fUnk190;
        }
    }

    m_iUnk198 = 0;
    m_ucUnkB8 |= 0x40;
    m_iUnk180 = (a_iId > 0x8A) ? 1 : 0;
    m_fUnk1F4 = 5.0f;
    m_iUnk1F0 = 1;
    m_iUnk204 = 0;
    m_iUnk19C = 1;
}

void APropPickupable::Unk84(TINT a_iUnk)
{
    m_iUnk1A0 = a_iUnk;
    TINT iFlag = a_iUnk;
    if (iFlag != 0) {
        TBOOL bPlain;
        {
            TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
            bPlain = oModel->Unk7F05C628() ^ 1;
        }
        if (bPlain)
            iFlag = 0;
    }
    {
        TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
        AModelInstance *pModel = oModel;
        if (iFlag)
            pModel->m_uiUnk14 |= 8;
        else
            pModel->m_uiUnk14 &= ~8;
    }
    if (a_iUnk == 1) {
        m_pUnk20->m_iUnk38 = 0x10;
        m_iUnk24 = 0x50;
    } else {
        m_pUnk20->m_iUnk38 = lbl_80197CF8 & ~0x10;
        m_iUnk24 = TUnk80197CFC::ms_iFlags & ~0x10;
    }
}

void APropPickupable::Unk7F084654()
{
    if (Unk7F0846A4(TNULL)) {
        TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
        oModel->Unk7F05C628();
    }
    {
        TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
        oModel->Unk7F05D870();
    }
    {
        TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
        oModel->m_uiUnk14 &= ~8;
    }
    m_oMat1B0 = Unk7F083F24();
    AWorldPropAnimated::Unk7F084654();
}

void APropPickupable::Unk7F169CE0(TObject &a_rObject)
{
    TClass *pClass = &ANTWorldEntity::ms_oClass;
    if (a_rObject.GetClass()->IsA(pClass) == 1)
        m_pUnk208 = &static_cast<ANTWorldEntity &>(a_rObject);
}

ANTWorldEntity *APropPickupable::Unk7F169D44()
{
    TUnk7F0A7C68 oFilter;
    TUINT32 uiCount;
    TFLOAT fRadius; // passed unset, as in the original
    AEntityHashResult *pResults =
        AEntityHash::ms_pSingleton->Unk7F07596C(this, &uiCount, &oFilter, 1, 0x1F4, fRadius);
    ANTWorldEntity *pFound = TNULL;
    TFLOAT fMaxDistSq = lbl_801984EC;
    for (TUINT32 i = 0; i < uiCount; i++) {
        if (static_cast<APropSnapTo *>(pResults[i].m_pEntity)->CanSnap() != TTRUE)
            continue;
        if (TVector4::DistanceSq(m_pUnk194->m_vTranslation, pResults[i].m_pEntity->m_vTranslation) >= fMaxDistSq)
            continue;
        TVector4 vA = m_pUnk194->Unk7F0847A8();
        TVector4 vB = pResults[i].m_pEntity->Unk7F0847A8();
        if (Unk7F169EA4(&vA, &vB, pResults[i].m_pEntity->Unk7F084640()))
            pFound = pResults[i].m_pEntity;
    }
    return pFound;
}

TBOOL APropPickupable::Unk7F169EA4(TVector4 *a_pA, TVector4 *a_pB, TVector4 *a_pC)
{
    TBOOL bResult = TFALSE;
    if (!(a_pA->x < a_pB->x - a_pC->x || a_pA->x > a_pB->x + a_pC->x ||
          a_pA->y < a_pB->y - a_pC->y || a_pA->y > a_pB->y + a_pC->y ||
          a_pA->z < a_pB->z - a_pC->z))
        bResult = a_pA->z <= a_pB->z + a_pC->z;
    return bResult;
}

void APropPickupable::Unk7F169F20(TObject &a_rObject)
{
    Unk7F169CE0(*((TUnk7F068444 *)&a_rObject)->m_pUnk34);
    Unk7F084650(static_cast<TObject *>(this), 0x6E, TNULL);
    m_pUnk208 = TNULL;
}

void APropPickupable::Unk7F169F7C()
{
    TUINT32 uiCount = 0;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Unk7F075B94(
        &m_vTranslation, &uiCount, TNULL, 0, 0x1F4, 0, 1.0f);
    // The original tests the first result on every pass (a game bug).
    for (TUINT32 i = 0; i < uiCount; i++) {
        if (pResults->m_pEntity != this)
            pResults[i].m_pEntity->Unk7F084650(static_cast<TObject *>(this), 0x6F, &m_vTranslation);
    }
}

void APropPickupable::Unk91()
{
    m_iUnk1FC = 1;
    m_iUnk1F0 = 0;
    m_iUnk198 = 0;
    m_iUnk180 = 0;
    m_iUnk20C = 0;
}

inline TBOOL APropPickupable::Unk7F0846A4(ANTWorldEntity *)
{
    return Unk86() ^ 1;
}

inline TBOOL APropPickupable::Unk7F08469C()
{
    return Unk7F0846A4(TNULL);
}

inline TBOOL APropPickupable::Unk85()
{
    return m_iUnk1FC;
}

inline TBOOL APropPickupable::Unk86()
{
    return m_iUnk198;
}

inline TINT APropPickupable::Unk89()
{
    return m_iUnk180;
}

inline TBOOL APropPickupable::Unk90()
{
    return TFALSE;
}

inline void APropPickupable::Unk87()
{
    Unk91();
}

// Stand-in for a stripped function: its -1.0f sits after Unk7F169F7C's
// constants, before the vtables.
static TSTRIPPED void APropPickupable_Stripped01(TFLOAT *a_pOut) { a_pOut[0] = -1.0f; }
