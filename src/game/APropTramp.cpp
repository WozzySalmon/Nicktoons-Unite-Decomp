// Unit 0x7F15C208-0x7F15D3E0 (was game/Unk7F15C208.cpp): APropTramp
// (include/game/APropTramp.h), a trampoline world prop.
#include <new>
// The original's .rodata has these strings after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "game/APropTramp.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/ACameraCollisionEdge.h"
#include "game/APlayerEntity.h"
#include "game/APlayerInputComponent.h"
#include "game/AMotorComponent.h"
#include "game/AEntityParams.h"
#include "game/TModelSceneObjectView.h"
#include "game/AToshiAnimationRef.h"
#include "game/ASoundManager.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TRef.h"

extern T2GlobalAllocator g_oGlobalAllocator;

extern TPString8 g_strAnimBounce __asm__("g_strAnimBounce");

extern TPString8 g_strMat __asm__("g_strMat");

// A helper in the named-animation unit; the matrix is built from the prop's
// transform and the model is taken from its animatable object.

TDEFINE_CLASS(APropTramp, AWorldPropAnimated, 0x10000, 16);

APropTramp::APropTramp()
    : AWorldPropAnimated(), m_iBouncing(0), m_aCharacters(&g_oGlobalAllocator, 4, 4), m_fBounceSpeed(3.5f), m_pBounceAnimation(TNULL), m_pPlatform(TNULL), m_iBounceSound(0x46)
{
    m_ucEntityBits |= 0x80;
}

APropTramp::APropTramp(const TPString8 &a_rName, APropPlatform *a_pOwner)
    : AWorldPropAnimated(a_rName), m_iBouncing(0), m_aCharacters(&g_oGlobalAllocator, 4, 4), m_fBounceSpeed(3.5f),
      m_pBounceAnimation(TNULL), m_pPlatform(a_pOwner), m_iBounceSound(0x46)
{
    m_ucEntityBits |= 0x80;
    m_pCollision = new ACollisionObject(this, -1);
    ACollisionModelSet *pSet = m_pAnimatable->GetModelRef()->m_pModel->m_pCollision;
    if (pSet) {
        ACollisionModelInstance *pList = new ACollisionModelInstance();
        pList->Create(pSet, (AModelInstanceView *)m_pAnimatable->GetModelRef()->m_pSceneObject);
        m_pCollision->m_pList = pList;
    }
    SetVisible(1);
    ResetComponents();
    CreateAnimations();
}

APropTramp::~APropTramp()
{
    if (m_pAnimatable != TNULL && m_pBounceAnimation != TNULL) {
        TRef<ANamedAnimationSet> oSet;
        oSet = m_pAnimatable->m_oAnimations.m_pNamedAnimationSet;
        oSet->RemoveAnimation(m_pBounceAnimation);
    }
    if (m_pBounceAnimation != TNULL)
        delete m_pBounceAnimation;
}

void APropTramp::SetMatrix(const TMatrix44 &a_rcTransform)
{
    AWorldPropAnimated::SetMatrix(a_rcTransform);
    TVector4 v = GetCentre();
    m_pCollision->m_vCentre = v;
}

void APropTramp::SetPosition(const TVector4 &a_rcPosition)
{
    AWorldPropAnimated::SetPosition(a_rcPosition);
    TVector4 v = GetCentre();
    m_pCollision->m_vCentre = v;
}

void APropTramp::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);

    m_pAnimatable->GetModelRef()->SetMatrix(GetTransform());

    // Bounces every character that landed on the trampoline this frame.
    for (TINT i = 0; i < m_aCharacters.Size(); i++) {
        ANTCharEntity *pEntity = m_aCharacters.At(i);
        AMotorComponent *pMotor = pEntity->m_oComponents.m_pMotor;
        TBOOL bBounce = TTRUE;
        if (pEntity->IsA(&APlayerEntity::ms_oClass)) {
            if (m_aCharacters.At(i)->GetState() == 0x85 || m_aCharacters.At(i)->GetState() == 0x86)
                bBounce = TFALSE;
        } else {
            bBounce = pMotor->CanJump();
        }
        if (!bBounce)
            continue;

        if (m_aCharacters.At(i)->IsA(&APlayerEntity::ms_oClass))
            ((APlayerEntity *)(ANTCharEntity *)m_aCharacters.At(i))->StopAttack();

        TVector4 vPos;
        // DEADLOCAL: 16 bytes of the original's frame that no instruction
        // touches; the function matches only with an unused local here. Its
        // type and name are guesses.
        // AGiantClam::Tick has the same gap before the same
        // bounce calls, so an inline both use may be the real source.
        TVector3 vUnused;
        pMotor->GetVelocity(vPos);
        TFLOAT fUp = -13.0f - vPos.y;

        if (m_aCharacters.At(i)->IsPlayerControlled()) {
            APlayerInputComponent *pInput = m_aCharacters.At(i)->FindComponent<APlayerInputComponent>();
            if (pInput && pInput->m_vMovement.Magnitude() / (TFLOAT)pInput->m_iNumMovements > 0.0f) {
                // Steering: straight up.
                pMotor->Push(TVector4(0.0f, fUp, 0.0f, 1.0f), 0.0f, -15.0f);
            } else {
                pMotor->Push(TVector4(-vPos.x, fUp, -vPos.z, 1.0f), 0.0f, -15.0f);
            }
        } else {
            pMotor->Push(TVector4(-vPos.x, fUp, -vPos.z, 1.0f), 0.0f, -15.0f);
        }
        m_aCharacters.At(i)->SetState(0x14, -1.0f);
    }
    m_aCharacters.Clear();
    if (m_pAnimatable->IsAnimationDone(g_strAnimBounce) != TFALSE && m_iBouncing != 0)
        m_iBouncing = 0;
}

void APropTramp::OnTouched(TObject &a_rObject, TVector4 *a_pUnk,
                             void *a_pUnk2, void *a_pUnk3)
{
    TPString8 *pName = static_cast<TPString8 *>(a_pUnk3);
    TBOOL bMaterial = g_strMat != *pName;
    if (bMaterial)
        return;
    if (a_rObject.IsA(&ANTCharEntity::ms_oClass) == TFALSE)
        return;
    T2DynamicVector<ANTCharEntity *>::Iterator it = m_aCharacters.Begin();
    T2DynamicVector<ANTCharEntity *>::Iterator itEnd = m_aCharacters.End();
    for (; it != itEnd; ++it) {
        if (a_rObject.GetClass()->operator==(*it.Value()->GetClass()))
            return;
    }
    ANTCharEntity *pEntity = static_cast<ANTCharEntity *>(&a_rObject);
    const TVector4 &rPosition = m_vTranslation;
    if (!(static_cast<ANTCharEntity &>(a_rObject).m_vTranslation.y > rPosition.y)
        && !(static_cast<TVector4 *>(a_pUnk2)->DotProduct3(TVector4::VEC_NEGY) <= 0.0f)) {
        m_aCharacters.PushBack(pEntity);
        if (m_pPlatform != TNULL) {
            if (m_pPlatform->IsA(&APropPlatform::ms_oClass))
                m_pPlatform->Bounce();
            ASoundManager::ms_pSingleton->PlayCue3D(m_iBounceSound, rPosition.AsVector3(), -1.0f);
        }
        if (m_pBounceAnimation != TNULL) {
            m_pAnimatable->PlayAnimation(g_strAnimBounce);
            AToshiAnimationRef *pAnim = m_pAnimatable->m_oAnimations.GetMainAnimation();
            if (pAnim != TNULL)
                pAnim->SetSpeed(m_fBounceSpeed);
        }
        m_iBouncing = 1;
    }
}

void APropTramp::ProcessParams(AEntityParams *a_pProperties)
{
    AWorldPropAnimated::ProcessParams(a_pProperties);

    TINT iSound = -1;
    a_pProperties->GetInt(iSound, "BounceSound");
    m_iBounceSound = iSound;
    if (iSound == -1)
        m_iBounceSound = 0x46;
    CreateAnimations();
    TVector4 v;
    const TCHAR *szDims = "AABBDimensions";
    AEntityParams *pProps = a_pProperties;
    pProps->GetValue(v, szDims);
    SetHalfSize(v);
    m_pCollision->m_iFlags = g_uiSolidCollisionFlags | 0x10;
}

void APropTramp::Create(const TMatrix44 *a_pTransform, const TVector4 *a_pAABB,
                             const TCHAR *a_szName)
{
    TMatrix44 oMatrix = *a_pTransform;
    TVector4 oVec = *a_pAABB;
    AWorldPropAnimated::Create(&oMatrix, &oVec, a_szName);
    m_pCollision->m_iFlags = g_uiSolidCollisionFlags | 0x10;
    m_iBounceSound = 0x46;
    CreateAnimations();
}

void APropTramp::CreateAnimations()
{
    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();

    m_pBounceAnimation = new ANamedAnimation(&g_oGlobalAllocator);
    ANamedAnimationSettings vec;
    if (m_pBounceAnimation->Create(&g_strAnimBounce, m_pAnimatable->GetModelRef()->GetSkeleton(), vec) == 1) {
        pSet->AddAnimation(m_pBounceAnimation);
    } else {
        delete m_pBounceAnimation;
        m_pBounceAnimation = TNULL;
    }
}

void APropTramp::SetHalfSize(const TVector4 &a_rcColour)
{
    if (m_pCollision != TNULL)
        m_pCollision->m_vHalfSize = a_rcColour;
    ANTWorldEntity::SetHalfSize(a_rcColour);
    m_fEntityRadius = a_rcColour.Magnitude();
}

// Stand-in for the constant of a function stripped from the retail build.
static TSTRIPPED TFLOAT APropTramp_StrippedMinusOne() { return -1.0f; }
