// Unit 0x7F138780-0x7F139F50: APropStamper (constructor, setup, sound, collision, stamper logic).
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/ACollisionObject.h"
#include "game/APropStamper.h"
#include "game/AEntityParams.h"
#include "game/ACollisionManager2.h"
#include "game/AProjectileManager.h"
#include "game/APropTransporter.h"
#include "game/AModelInstance.h"
#include "game/TModelSceneObjectView.h"
#include "game/ANamedAnimationSet.h"
#include "game/APlayerEntity.h"
#include "game/ATimmyWeapon.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAnimatableObject.h"
#include "toshi/TString8.h"
#include "toshi/TRef.h"
#include "toshi/TStringManager.h"
#include "toshi/T2Allocator.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "toshi/TMatrix44.h"
#include "toshi/TTransformObject.h"

TDEFINE_CLASS(APropStamper, AWorldPropAnimated, 0x10000, 16);

extern T2GlobalAllocator g_oGlobalAllocator;
extern TPString8 g_strAnimIdle;
extern TPString8 g_strAnimStamp;


APropStamper::APropStamper()
    : m_iStamperState(0),
      m_iStamperType(3),
      m_fStampDelay(0.0f),
      m_fStampTime(0.0f),
      m_pStampAnimation1(TNULL),
      m_pStampAnimation2(TNULL),
      m_vUnk190(TVector4::VEC_ZERO),
      m_oHitEntities(&g_oGlobalAllocator, 8, 8),
      m_oRespawning(&g_oGlobalAllocator, 8, 8)
{
    m_iStamperBone = -1;
    m_vRespawnPoint = TVector4::VEC_ZERO;
    m_fRespawnDelay = 0.0f;
    m_iSound = -1;
    m_fStampSoundDelay = 0.0f;
    m_fSkippedTime = 0.0f;
}

APropStamper::~APropStamper()
{
    if (m_pAnimatable) {
        if (m_pStampAnimation1) {
            TRef<ANamedAnimationSet> oRef;
            oRef = m_pAnimatable->m_oAnimations.m_pNamedAnimationSet;
            oRef->RemoveAnimation(m_pStampAnimation1);
        }
        if (m_pStampAnimation1) {
            delete m_pStampAnimation1;
        }
        if (m_pStampAnimation2) {
            TRef<ANamedAnimationSet> oRef;
            oRef = m_pAnimatable->m_oAnimations.m_pNamedAnimationSet;
            oRef->RemoveAnimation(m_pStampAnimation2);
        }
        if (m_pStampAnimation2) {
            delete m_pStampAnimation2;
        }
    }

    m_oHitEntities.Clear();
    m_oRespawning.Clear();
}

void APropStamper::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);

    m_pAnimatable->GetModelRef()->SetMatrix(GetTransform());

    if (m_iStamperType == 0) {
        UpdateCycle(a_fDeltaTime);
        UpdateStampBox();
    }
    else if (m_iStamperState != 0) {
        if (m_iStamperState == 1) {
            UpdateCycle(a_fDeltaTime);
            UpdateStampBox();
        }
    }

    for (TINT i = 0; i < m_oRespawning.Size(); i++) {
        if (m_oRespawning.At(i).m_fDelay > 0.0f) {
            m_oRespawning.At(i).m_fDelay -= a_fDeltaTime;
        }
        else if (APropTransporter::MoveEntityTo(m_oRespawning.At(i).m_pEntity, &m_oRespawning.At(i).m_vTargetPosition) == 1) {
            if (m_oRespawning.At(i).m_pEntity->IsA(&APlayerEntity::ms_oClass)) {
                static_cast<APlayerEntity *>(m_oRespawning.At(i).m_pEntity)->SetAIControlled(0);
            }
            m_oRespawning.Erase(m_oRespawning.Find(m_oRespawning[i]));
        }
        else {
            m_oRespawning.At(i).m_fDelay = 0.5f;
        }
    }
}

void APropStamper::ProcessParams(AEntityParams *a_pProperties)
{
    AWorldPropAnimated::ProcessParams(a_pProperties);

    TPString8 oStr;
    a_pProperties->GetString(oStr, "StamperType");
    m_iStamperType = GetStamperType(oStr.GetString());

    a_pProperties->GetFloat(m_fStampDelay, "StampDelay");

    TINT iSound = -1;
    a_pProperties->GetInt(iSound, "StampSound");
    m_iSound = iSound;

    a_pProperties->GetFloat(m_fStampSoundDelay, "StampSoundDelay");

    CreateAnimations();

    TVector4 vAABB;
    a_pProperties->GetValue(vAABB, "AABBDimensions");
    SetHalfSize(vAABB);

    {
        TRef<AModelInstance> oRef(m_pAnimatable->GetModelRef());
        m_iStamperBone = oRef->GetBone(TString8("stamper_bone", TNULL));
    }

    a_pProperties->GetValue(m_vRespawnPoint, "RespawnPoint");
    a_pProperties->GetValue(m_fRespawnDelay, "RespawnDelay");
    a_pProperties->GetFloat(m_fStampAnimSpeed, "StampAnimSpeed");
}

void APropStamper::CreateAnimations()
{
    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();

    m_pStampAnimation1 = new ANamedAnimation(&g_oGlobalAllocator);
    m_pStampAnimation2 = new ANamedAnimation(&g_oGlobalAllocator);

    ANamedAnimationSettings oUnk;

    TBOOL bUnk = m_pStampAnimation1->Create(&g_strAnimIdle, m_pAnimatable->GetModelRef()->GetSkeleton(), oUnk);
    if (bUnk == 1) {
        pSet->AddAnimation(m_pStampAnimation1);
    }

    TBOOL bUnk2 = m_pStampAnimation2->Create(&g_strAnimStamp, m_pAnimatable->GetModelRef()->GetSkeleton(), oUnk);
    if (bUnk2 == 1) {
        pSet->AddAnimation(m_pStampAnimation2);
    }
}

const char *g_aStamperTypeNames[2] = { "constant_stamping", "trigger_stamping" };

TINT APropStamper::GetStamperType(const char *a_pName)
{
    for (TINT i = 0; i < 2; i++) {
        if (TStringManager::String8CompareNoCase(g_aStamperTypeNames[i], a_pName, -1) == 0) {
            return i;
        }
    }
    return 3;
}

void APropStamper::UpdateCycle(TFLOAT a_fDeltaTime)
{
    if (m_iLOD != 0 && m_fSkippedTime < 1.0f) {
        m_fSkippedTime += a_fDeltaTime;
        return;
    }

    TFLOAT fTime = m_fSkippedTime + a_fDeltaTime;
    m_fSkippedTime = 0.0f;

    ANamedAnimation *pAnim = (ANamedAnimation *)m_pAnimatable->m_oAnimations.GetMainAnimation();
    TFLOAT fVar;
    if (pAnim != TNULL) {
        fVar = pAnim->GetDuration() - pAnim->GetTime();
    } else {
        fVar = 0.0f;
    }

    if (fVar != 0.0f) {
        return;
    }

    if (m_fStampTime > 0.0f) {
        m_fStampTime -= fTime;
        return;
    }

    m_pAnimatable->PlayAnimation(g_strAnimStamp);
    ANamedAnimation *pAnim2 = (ANamedAnimation *)m_pAnimatable->m_oAnimations.GetMainAnimation();
    if (pAnim2 != TNULL) {
        pAnim2->SetSpeed(m_fStampAnimSpeed);
    }
    m_fStampTime = m_fStampDelay;
    m_oHitEntities.Clear();
}

void APropStamper::OnTriggered(ANTWorldEntity *a_pEntity, void *a_pUnk)
{
    ToggleState();
}

void APropStamper::ToggleState()
{
    switch (m_iStamperState) {
    case 0:
        m_iStamperState = 1;
        break;
    case 1:
        m_iStamperState = 0;
        break;
    }
}

void APropStamper::UpdateStampBox()
{
    TMatrix44 oBone;
    TMatrix44 oLocal;
    TMatrix44 oWorld;
    TVector4 vPosition;
    m_pAnimatable->GetModelRef()->GetBoneLocalMatrix(m_iStamperBone, oBone);
    m_pAnimatable->GetModelRef()->m_pSceneObject->GetLocalMatrixImp(oLocal);
    oWorld = oLocal * oBone;
    // The getter and the setter: the copy into vPosition stores through r1
    // and the setter's copy reuses its four words (a plain assignment goes
    // through an address register and reloads them).
    oWorld.GetTranslation(vPosition);
    m_pCollision->SetCentre(vPosition);

    m_oHitPool.ReturnOwners();

    TVector4 vCentre;
    TVector4 vExtents;
    vExtents = *GetHalfSize();
    vCentre = m_pCollision->m_vCentre;
    vExtents.Abs4();

    ACollisionManager2BoxQuery oQuery;
    oQuery.m_pUnk40 = TNULL;
    oQuery.m_iUnk00 = 2;
    oQuery.m_vCentre = vCentre;
    oQuery.m_vExtents = vExtents;
    oQuery.m_iMask = m_iCollisionFlags;
    oQuery.m_iFlags = 0;
    oQuery.m_pIgnored = m_pCollision;
    ACollisionManager2::ms_pSingleton->CollectInBox(&m_oHitPool, &oQuery, 0x27);

    for (TINT i = 0; i < m_oHitPool.m_oInUse.Count(); i++) {
        ACollisionObject *pObject = (ACollisionObject *)m_oHitPool.m_oInUse.AtUnsafe(i)->m_iUnk00;
        if (pObject && (TUINT32)(pObject->m_iOwnerKind - 1) <= 1U) {
            ANTWorldEntity *pEntity = (ANTWorldEntity *)((TUINT8 *)pObject->m_pOwner - 0x18);
            if (m_oHitEntities.End() == m_oHitEntities.Find(pEntity)) {
                m_oHitEntities.PushBack(pEntity);
                const TVector4 &rPosition = m_pCollision->m_vCentre;
                TVector4 vHit = rPosition - TVector4::VEC_NEGY * GetHalfSize()->y;
                pEntity->HandleMessage(static_cast<TObject *>(this), 0x59, &vHit);
            }
        }
    }
}

void APropStamper::SetHalfSize(const TVector4 &a_rcColour)
{
    if (m_pCollision) {
        m_pCollision->m_vHalfSize = a_rcColour;
    }
    ANTWorldEntity::SetHalfSize(a_rcColour);
    m_fEntityRadius = a_rcColour.Magnitude();
}

// A stripped function's constant (-1.0) after UpdateStampBox's.
static TSTRIPPED TFLOAT APropStamper_StrippedMinusOne() { return -1.0f; }
