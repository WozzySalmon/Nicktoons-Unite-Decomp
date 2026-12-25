// Unit 0x7F13CFA8-0x7F13E6EC (was game/AWorldPropAnimated.cpp): AWorldPropAnimated
// (include/game/AWorldPropAnimated.h), the animated sibling of
// AWorldPropStatic (game/AWorldPropStatic.cpp).
#include <new>
#include "toshi/TRenderName.h"
#include "game/AWorldPropAnimated.h"
#include "game/AAnimatableObject.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AModelInstance.h"
#include "game/ANamedAnimationSet.h"
#include "game/AApplication.h"
#include "game/ANamedAnimation.h"
#include "game/ACollisionObject.h"
#include "game/AEntityParams.h"
#include "game/AEntityHash.h"
#include "game/APlayerManager.h"
#include "game/AGameplayData.h"
#include "game/ANTCharEntity.h"
#include "game/APlayerEntity.h"
#include "toshi/TStringManager.h"

extern const TFLOAT g_fTwoPi; // 2 pi

TFLOAT cosf(TFLOAT a_fAngle) __asm__("cosf"); // cos

TDEFINE_CLASS(AWorldPropAnimated, ANTWorldEntityAnimated, 0x10000, 16);

// Two colours (no names are known): APropCrockerValve and APropGeneratorMain
// use the first; the glow of a phaseable prop is the second.
TVector4 g_vPropPulseColour(-0.25f, -0.25f, 1.0f, 0.0f);
TVector4 g_vGlowColour(0.0f, 1.0f, 0.0f, 0.0f);

AWorldPropAnimated::AWorldPropAnimated()
{
    m_fGlowTime = 0.0f;
    m_bPhaseable = TFALSE;
}

AWorldPropAnimated::AWorldPropAnimated(const TPString8 &a_rName)
    : ANTWorldEntityAnimated(a_rName)
{
    m_fGlowTime = 0.0f;
    m_bPhaseable = TFALSE;
}

AWorldPropAnimated::~AWorldPropAnimated()
{
    if (m_pCollision) {
        if (m_pCollision->m_pList)
            m_pCollision->m_pList->Destruct(3);
        delete m_pCollision;
    }
}

void AWorldPropAnimated::ProcessParams(AEntityParams *a_pProperties)
{
    ANTWorldEntityAnimated::ProcessParams(a_pProperties);
    ATriggerUtil::ProcessParams(a_pProperties);

    TVector4 oVec;
    if (a_pProperties->GetVector(oVec, "AABBDimensions")) {
        SetHalfSize(oVec);
        UpdateRadius();
    }

    if (m_pCollision == TNULL) {
        m_pCollision = new ACollisionObject(this, g_uiSolidCollisionFlags);
        ACollisionModelSet *pSet = m_pAnimatable->GetModelRef()->m_pModel->m_pCollision;
        if (pSet) {
            ACollisionModelInstance *pList = new ACollisionModelInstance();
            pList->Create(pSet, (AModelInstanceView *)m_pAnimatable->GetModelRef()->m_pSceneObject);
            m_pCollision->m_pList = pList;
        } else {
            m_pCollision->m_vHalfSize = oVec;
        }
    }

    m_bPhaseable = TFALSE;
    if (a_pProperties->GetIntAsBool(m_bPhaseable, "Phaseable")) {
        TINT iFlags = m_pCollision->m_iFlags;
        if (m_bPhaseable == TFALSE)
            iFlags |= 0x10;
        else
            iFlags &= ~0x10;
        m_pCollision->m_iFlags = iFlags;
    }

    m_pCollision->m_iFlags |= 0x200;
    TBOOL bSolid = TTRUE;
    a_pProperties->GetIntAsBool(bSolid, "Solid");
    if (bSolid == TFALSE)
        m_pCollision->m_iFlags = bSolid;
}

void AWorldPropAnimated::Create(const TMatrix44 *a_pTransform, const TVector4 *a_pAABB, const TCHAR *a_szName)
{
    TPString8 strName;
    strName = TPString8::Create(TStringPools::GetTPString8Pool(), a_szName, TNULL);
    AAnimatableObjectManager *pTable = AAnimatableObjectManager::ms_pSingleton;
    void *pFound = pTable->FindType(&strName);
    if (pFound == TNULL) {
        m_pAnimatable = pTable->CreateObjectFromModel(a_szName, (TINT)this, 0);
        if (m_pAnimatable) {
            TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
            m_oEventListener.Connect(&oModel->m_oEmitter8, this, ModelEventCallback, 0);
        }
    } else {
        m_pAnimatable = pTable->CreateObjectFromType(pFound, (TINT)this, 0);
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        m_oEventListener.Connect(&oModel->m_oEmitter8, this, ModelEventCallback, 0);
    }
    SetVisible(1);
    SetHalfSize(*a_pAABB);
    UpdateRadius();

    if (m_pCollision == TNULL) {
        m_pCollision = new ACollisionObject(this, g_uiSolidCollisionFlags);
        ACollisionModelSet *pSet = m_pAnimatable->GetModelRef()->m_pModel->m_pCollision;
        if (pSet) {
            ACollisionModelInstance *pList = new ACollisionModelInstance();
            pList->Create(pSet, (AModelInstanceView *)m_pAnimatable->GetModelRef()->m_pSceneObject);
            m_pCollision->m_pList = pList;
        } else {
            m_pCollision->m_vHalfSize = *a_pAABB;
        }
    }

    m_pCollision->m_iFlags &= ~0x10;
    SetMatrix(*a_pTransform);
}

// Shared by the slot-12 and slot-14 overrides: tells the entity hash the
// prop moved when it is hashed and its XZ position changed.
static inline void AWorldPropAnimated_HashCheck(AWorldPropAnimated *a_pThis, const TVector4 &a_rOld)
{
    if ((a_pThis->m_ucEntityBits & 4) != 0) {
        TFLOAT fDistSq = (a_pThis->m_vTranslation.x - a_rOld.x) * (a_pThis->m_vTranslation.x - a_rOld.x) +
                         (a_pThis->m_vTranslation.z - a_rOld.z) * (a_pThis->m_vTranslation.z - a_rOld.z);
        if (fDistSq <= 0.0f)
            return;
        AEntityHash::ms_pSingleton->InsertEntity(a_pThis, 0);
    }
}

void AWorldPropAnimated::SetMatrix(const TMatrix44 &a_rcTransform)
{
    TVector4 oOld = m_vTranslation;
    ANTWorldEntityAnimated::SetMatrix(a_rcTransform);
    if (m_pCollision)
        m_pCollision->SetCentre(GetCentre());
    m_pAnimatable->GetModelRef()->SetMatrix(GetTransform());
    AWorldPropAnimated_HashCheck(this, oOld);
}

void AWorldPropAnimated::SetPosition(const TVector4 &a_rcPosition)
{
    TVector4 oOld = m_vTranslation;
    ANTWorldEntityAnimated::SetPosition(a_rcPosition);
    if (m_pCollision)
        m_pCollision->SetCentre(GetCentre());
    m_pAnimatable->GetModelRef()->SetMatrix(GetTransform());
    AWorldPropAnimated_HashCheck(this, oOld);
}

TFLOAT AWorldPropAnimated::PlayNamedAnimation(const TPString8 &a_rName, TFLOAT a_fSpeed, TBOOL a_bLoop)
{
    if (((const TString8 *)a_rName)->Length() != 0) {
        ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();
        pSet->RemoveAnimation(m_pDefaultAnimation);
        ANamedAnimationSettings oVec;
        ANamedAnimation *pAnimation = m_pDefaultAnimation;
        oVec.m_iUnk10 = a_bLoop;
        oVec.m_oVec.w = a_fSpeed;
        TBOOL bResult = pAnimation->Create((TPString8 *)&a_rName, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec);
        if (bResult) {
            pSet->AddAnimation(m_pDefaultAnimation);
            AAnimatableObjectManager::ms_pSingleton->AddBreakpoints(m_pAnimatable);
            m_pAnimatable->KillAllAnimations();
            AToshiAnimationRef *pRef = m_pAnimatable->PlayAnimation(a_rName);
            if (pRef)
                return pRef->GetDuration();
        }
    }
    return -1.0f;
}

// The squared distance of two points on the XZ plane.
static inline TFLOAT AWorldPropAnimated_DistanceSqXZ(const TVector4 &a_rA, const TVector4 &a_rB)
{
    return (a_rA.x - a_rB.x) * (a_rA.x - a_rB.x) + (a_rA.z - a_rB.z) * (a_rA.z - a_rB.z);
}

void AWorldPropAnimated::Tick(TFLOAT a_fDeltaTime)
{
    ANTWorldEntityAnimated::Tick(a_fDeltaTime);
    if (IsPhaseable() == TTRUE) {
        TBOOL bNear = TFALSE;
        for (TINT i = 0; i <= 3; i++) {
            APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayer(i);
            if (pPlayer && pPlayer->IsPlayerControlled() == TTRUE) {
                if (AGameplayData::ms_pSingleton->m_pGeneral->m_fPlayerNearDistanceSq >=
                    AWorldPropAnimated_DistanceSqXZ(m_vTranslation, pPlayer->m_vTranslation)) {
                    bNear = TTRUE;
                    break;
                }
            }
        }
        if (bNear == TTRUE) {
            m_fGlowTime += a_fDeltaTime;
            TFLOAT fGlow = (1.0f - cosf(m_fGlowTime * g_fTwoPi)) * 0.5f;
            TVector4 vColour = g_vGlowColour * fGlow;
            m_pAnimatable->GetModelRef()->m_vHitColour = vColour;
        } else if (m_fGlowTime != 0.0f) {
            m_fGlowTime += a_fDeltaTime;
            TFLOAT fGlow = (1.0f - cosf(m_fGlowTime * g_fTwoPi)) * 0.5f;
            if (fGlow <= 0.1f) {
                m_fGlowTime = 0.0f;
                return;
            }
            TVector4 vColour = g_vGlowColour * fGlow;
            m_pAnimatable->GetModelRef()->m_vHitColour = vColour;
        } else {
            m_pAnimatable->GetModelRef()->m_vHitColour = TVector4::VEC_ZERO;
        }
    } else if (CanBeFrozen() == 0) {
        m_pAnimatable->GetModelRef()->m_vHitColour = TVector4::VEC_ZERO;
        m_fGlowTime = 0.0f;
    }
}

TINT AWorldPropAnimated::IsPhaseable()
{
    return m_bPhaseable;
}

ANamedAnimation *AWorldPropAnimated::CreateNamedAnimation(TPString8 a_strName, TFLOAT a_fSpeed, TINT a_bLoop)
{
    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();
    ANamedAnimation *pAnimation = new ANamedAnimation(&g_oGlobalAllocator);
    ANamedAnimationSettings oVec;
    oVec.m_oVec.w = a_fSpeed;
    oVec.m_iUnk10 = a_bLoop;
    TBOOL bResult = pAnimation->Create(&a_strName, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec);
    if (bResult == 1) {
        pSet->AddAnimation(pAnimation);
        AAnimatableObjectManager::ms_pSingleton->AddBreakpoints(m_pAnimatable);
    } else {
        delete pAnimation;
        pAnimation = TNULL;
    }
    return pAnimation;
}

TBOOL AWorldPropAnimated::DeleteNamedAnimation(ANamedAnimation *a_pAnimation)
{
    if (m_pAnimatable && a_pAnimation) {
        m_pAnimatable->m_oAnimations.GetNamedAnimationSet()->RemoveAnimation(a_pAnimation);
        delete a_pAnimation;
        return TTRUE;
    }
    return TFALSE;
}

// The original's last constant, -1.0f before the vtable, is read by no code:
// a constant of a function the linker removed (TSTRIPPED,
// include/toshi/Defines.h). This stand-in gives it; what the function was is
// unknown.
static TSTRIPPED TFLOAT AWorldPropAnimated_StrippedConstant()
{
    return -1.0f;
}
