// Unit 0x7F124A04-0x7F1277E8 (will be game/APropBomb.cpp): APropBomb, the
// bubble bomb thrown by the bubble wand.
#include <new>
// These headers' inline functions leave strings in this unit's .rodata.
#include "toshi/TRenderName.h"
#include "game/APropBombStripped.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TString8.h"
#include "toshi/TPString8Static.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMath.h"
#include "toshi/TRef.h"
#include "toshi/TArray.h"
#include "game/APropBomb.h"
#include "game/ATimmyWeapon.h"
#include "game/AAnimatableObject.h"
#include "game/APlankton.h"
#include "game/AMotorComponent.h"
#include "game/AModelManager.h"
#include "game/ACollisionManager2.h"
#include "game/ASoundManager.h"
#include "game/AVibrationManager.h"
#include "game/AGameplayData.h"
#include "game/AEntityHash.h"
#include "game/APlayerManager.h"
#include "game/ABombManager.h"
#include "game/ADefaultCollisionFlags.h"
#include "game/ABombTargetCallback.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/APlayerEntity.h"
#include "game/ANTCharEntity.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AEnemy.h"
#include "game/AIceCube.h"
#include "game/APropInteractable.h"

extern TPString8 g_strBubbleBomb __asm__("g_strBubbleBomb");

extern AModelManager *g_pModelManager __asm__("g_pModelManager");

extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");

extern TFLOAT sinf(TFLOAT a_fUnk) __asm__("sinf");

extern TPString8 g_strBubbleBombCharged __asm__("g_strBubbleBombCharged");

extern TPString8 g_strBubbleBombExplosion __asm__("g_strBubbleBombExplosion");

static const TFLOAT s_fPickupScale0 = 0.9f;

static const TFLOAT s_fPickupScale1 = 0.65f;

static const TFLOAT s_fPickupScale2 = 0.05f;

TDEFINE_CLASS(APropBomb, APropPickupable, 0x10000, 16);

APropBomb::APropBomb()
    : APropPickupable(s_fPickupScale0, 0, 1, s_fPickupScale1, s_fPickupScale2)
    , m_iBombIndex(-1)
    , m_iBombState(0)
{
    m_iFuseKind = 0;
    m_fBombScale = 0.0f;
    m_fSplashOpacity = 1.0f;
    m_vBombHalfSize.Set(0.2f, 0.2f, 0.2f, 1.0f);
    SetHalfSize(m_vBombHalfSize);
    CreateModel(g_strBubbleBomb);
    CreateCollision();

    m_oRef260 = g_pModelManager->CreateInstance(TString8("bubblebombglow", 0));
    m_oRef260->SetMatrix(TMatrix44::IDENTITY);
    m_oRef260->SetVisible(0);
    m_oRef260->SetBlendModeAlpha();
    m_oRef260->m_iFlags |= 0x10;
    m_oRef264 = g_pModelManager->CreateInstance(TString8("bubblebomboff", 0));
    m_oRef264->SetMatrix(TMatrix44::IDENTITY);
    m_oRef264->SetVisible(0);
    m_oRef264->SetBlendModeAlpha();
    m_oRef264->m_iFlags |= 0x10;
    m_aRefs268[0] = g_pModelManager->CreateInstance(TString8("fx_bubblebombwave", 0));
    m_aRefs268[0]->SetMatrix(TMatrix44::IDENTITY);
    m_aRefs268[0]->SetVisible(0);
    m_aRefs268[0]->SetBlendModeAlpha();
    m_aRefs268[1] = g_pModelManager->CreateInstance(TString8("fx_bubblebombwave", 0));
    m_aRefs268[1]->SetMatrix(TMatrix44::IDENTITY);
    m_aRefs268[1]->SetVisible(0);
    m_aRefs268[1]->SetBlendModeAlpha();
    SetInHash(TFALSE);
}

APropBomb::~APropBomb()
{
    if (m_pAnimatable) {
        AAnimatableObjectManagerView::ms_pSingleton->DestroyObject(m_pAnimatable);
        m_pAnimatable = TNULL;
    }
    if (m_oRef260) {
        AModelInstance *pModel = m_oRef260.Get();
        m_oRef260 = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
    if (m_oRef264) {
        AModelInstance *pModel = m_oRef264.Get();
        m_oRef264 = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
    if (m_aRefs268[0]) {
        AModelInstance *pModel = m_aRefs268[0].Get();
        m_aRefs268[0] = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
    if (m_aRefs268[1]) {
        AModelInstance *pModel = m_aRefs268[1].Get();
        m_aRefs268[1] = TNULL;
        g_pModelManager->DestroyInstance(pModel);
    }
}

void APropBomb::StartFuse(TINT a_iUnk)
{
    m_iFuseKind = a_iUnk;
    m_fFuseTime = AGameplayData::ms_pSingleton->m_pWeapons->m_fBombPickupTime;
    if (a_iUnk == 1) {
        m_iBombState = 2;
        m_fFuseTime += 2.0f;
    } else {
        m_iBombState = 1;
    }
    m_vPropVelocity = TVector4::VEC_ZERO;
    m_iOnGround = 0;
    m_iPickupState = 1;
    SetInHash(TTRUE);
    SetHalfSize(m_vBombHalfSize);
    m_pCollision->m_vHalfSize = m_vBombHalfSize;
}

void APropBomb::Deactivate()
{
    m_iBombState = 0;
    SetVisible(0);
    m_pCollision->m_iFlags = 0;
    m_oRef260->SetVisible(0);
    m_oRef264->SetVisible(0);
    SetInHash(TFALSE);
}

void APropBomb::PickUp()
{
    if (m_iBombState == 2)
        m_iFuseKind = 0;
    m_iBombState = 4;
    m_iPickupState = 0;
    m_pCollision->m_iFlags = ADefaultCollisionFlags::ms_iFlags;
}

// The bomb's update. States 1 and 2 grow the bomb (2 is the big bomb, 1.8
// times the size) until it is armed; 4 and 5 tick and pulse the glow; 6
// explodes (effects, the scorch decal under it, the players' rumble and the
// sound); 7 fades the scorch rings; 8 hands the bomb back to its manager.
void APropBomb::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iBombState != 0)
        APropPickupable::Tick(a_fDeltaTime);
    if (m_iBombState != 3)
        m_fFuseTime -= a_fDeltaTime;

    switch (m_iBombState) {
    case 1: {
        if (m_fFuseTime > 7.8f) {
            TFLOAT fScale = 1.0f;
            TFLOAT fAnim = 1.0f;
            if (m_fFuseTime < 8.0f) {
                fScale = (8.0f - m_fFuseTime) * 5.000005f;
                if (m_fFuseTime > 7.9f)
                    fAnim = (8.0f - m_fFuseTime) * 10.00001f;
            }
            m_fBombScale = fScale * 0.75f + 0.25f;
            if (m_fBombScale > 0.0f) {
                SetVisible(1);
                m_oRef260->SetVisible(1);
                m_pAnimatable->GetModelRef()->SetScale(TVector4(m_fBombScale, m_fBombScale, m_fBombScale, 1.0f));
                m_pAnimatable->GetModelRef()->SetOpacity(fAnim);
                m_oRef260->m_vScale = TVector4(m_fBombScale, m_fBombScale, m_fBombScale, 1.0f);
                SetHalfSize(m_vBombHalfSize * m_fBombScale);
                m_pCollision->m_vHalfSize = m_vBombHalfSize * m_fBombScale;
            } else {
                SetVisible(0);
            }
        } else {
            SetVisible(1);
            m_pAnimatable->GetModelRef()->SetScale(TVector4(1.0f, 1.0f, 1.0f, 1.0f));
            m_pAnimatable->GetModelRef()->SetOpacity(1.0f);
            m_oRef260->m_vScale = TVector4(1.0f, 1.0f, 1.0f, 1.0f);
            m_pCollision->m_iFlags = ADefaultCollisionFlags::ms_iFlags;
            m_iBombState = 4;
            m_iPickupState = 0;
            m_fBombScale = 1.0f;
        }
        break;
    }
    case 2: {
        if (m_fFuseTime > 7.8f) {
            TFLOAT fScale = 1.0f;
            TFLOAT fAnim = 1.0f;
            if (m_fFuseTime < 10.0f) {
                fScale = (10.0f - m_fFuseTime) * 0.4545455f;
                if (m_fFuseTime > 8.9f)
                    fAnim = (10.0f - m_fFuseTime) * 0.9090906f;
            }
            m_fBombScale = (fScale * 0.75f + 0.25f) * 1.8f;
            if (m_fBombScale > 0.0f) {
                SetVisible(1);
                m_oRef260->SetVisible(1);
                m_pAnimatable->GetModelRef()->SetScale(TVector4(m_fBombScale, m_fBombScale, m_fBombScale, 1.0f));
                m_pAnimatable->GetModelRef()->SetOpacity(fAnim);
                m_oRef260->m_vScale = TVector4(m_fBombScale, m_fBombScale, m_fBombScale, 1.0f);
                SetHalfSize(m_vBombHalfSize * m_fBombScale);
                m_pCollision->m_vHalfSize = m_vBombHalfSize * m_fBombScale;
            } else {
                SetVisible(0);
            }
        } else {
            SetVisible(1);
            m_pAnimatable->GetModelRef()->SetScale(TVector4(1.8f, 1.8f, 1.8f, 1.0f));
            m_pAnimatable->GetModelRef()->SetOpacity(1.0f);
            m_oRef260->m_vScale = TVector4(1.8f, 1.8f, 1.8f, 1.0f);
            SetHalfSize(m_vBombHalfSize * 1.8f);
            m_pCollision->m_vHalfSize = m_vBombHalfSize * 1.8f;
            m_iBombState = 3;
            m_fBombScale = 1.8f;
        }
        break;
    }
    case 4:
        HitEntitiesInFlight();
        if (m_fFuseTime < 2.0f)
            m_iBombState = 5;
        break;
    case 5:
        HitEntitiesInFlight();
        if (m_fFuseTime > 0.0f) {
            TFLOAT fAnim = 1.0f;
            TFLOAT fScale;
            if (m_fFuseTime > 1.0f) {
                fAnim = 2.0f - m_fFuseTime;
                fScale = fAnim * 0.39999998f + 0.5f;
            } else {
                TFLOAT fPulse = 0.9f;
                fScale = (sinf(m_fFuseTime * 4.0f * g_fTwoPi) * 0.1f + fPulse) * fPulse;
            }
            if (m_iFuseKind == 1)
                fScale *= 1.8f;
            if (fScale > 0.0f) {
                m_oRef264->SetVisible(1);
                m_oRef264->m_vScale = TVector4(fScale, 0.13f, fScale, 1.0f);
                m_oRef264->SetOpacity(fAnim);
            } else {
                m_oRef264->SetVisible(0);
            }
        } else {
            m_iBombState = 6;
        }
        break;
    case 6: {
        if (m_iFuseKind == 1) {
            AParticleManager::ms_pSingleton->StartEffect(g_strBubbleBombExplosion, m_vTranslation, TVector4::VEC_NEGY, 1);
            AParticleManager::ms_pSingleton->StartEffect(g_strBubbleBombCharged, m_vTranslation + TVector4::VEC_NEGY * 1.8f * 0.2f,
                                                     TVector4::VEC_NEGY, 1);
        } else {
            AParticleManager::ms_pSingleton->StartEffect(g_strBubbleBombExplosion, m_vTranslation, TVector4::VEC_NEGY, 1);
        }
        TVector4 vPos;
        TVector4 vNormal;
        TFLOAT fDistance = 3.0f;
        void *pFilter = m_pCollision;
        TVector4 vStart = m_vTranslation + TVector4::VEC_NEGY;
        if (ACollisionManager2::ms_pSingleton->CollideRayUp(fDistance, pFilter, &vStart, &vPos, &vNormal) == 1) {
            if (TMath::Abs(vNormal.DotProduct3(TVector4::VEC_POSZ)) < 0.9f) {
                vNormal.Negate3(vNormal);
                TMatrix44 oMatrix = TMatrix44::IDENTITY;
                oMatrix.LookAtDirection(vNormal, TVector4::VEC_POSZ);
                TVector4 vUp = oMatrix.AsBasisVector4(BASISVECTOR_UP);
                oMatrix.AsBasisVector4(BASISVECTOR_UP) = oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
                vUp.Negate3(vUp);
                oMatrix.SetBasisVector4(BASISVECTOR_FORWARD, vUp);
                vPos.y += -0.02f;
                oMatrix.GetTranslation() = vPos;
                m_aRefs268[0]->SetMatrix(oMatrix);
                m_aRefs268[0]->SetOpacity(0.0f);
                m_aRefs268[0]->SetVisible(1);
                if (m_iFuseKind == 1) {
                    m_aRefs268[1]->SetMatrix(oMatrix);
                    m_aRefs268[1]->SetOpacity(0.0f);
                    m_aRefs268[1]->SetVisible(1);
                }
                m_fSplashOpacity = 1.0f - fDistance * 0.33333334f;
            } else {
                m_aRefs268[0]->SetVisible(0);
                m_aRefs268[1]->SetVisible(0);
            }
        } else {
            m_aRefs268[0]->SetVisible(0);
            m_aRefs268[1]->SetVisible(0);
        }
        SetVisible(0);
        m_pCollision->m_iFlags = 0;
        m_oRef264->SetVisible(0);
        m_oRef260->SetVisible(0);
        m_iPickupState = 0;
        m_iBombState = 7;
        HitEntitiesInBlast();
        if (APlayerManager::IsSingletonCreated() == TTRUE) {
            APlayerManager *pManager = APlayerManager::ms_pSingleton;
            for (TINT i = 0; i < 4; i++) {
                APlayerEntity *pPlayer = pManager->m_apPlayers[i];
                if (pPlayer)
                    AVibrationManager::ms_pSingleton->PlayByStrength(pPlayer->m_iPlayerIndex, 0, 2, 1, 0);
            }
        }
        // A cast, not AsVector3: through the inline the address goes into a
        // register that GCSE then sets on the paths that skip the decal too.
        ASoundManager::ms_pSingleton->PlayCue3D(0x99, *(const TVector3 *)&vPos, -1.0f);
        break;
    }
    case 7: {
        TFLOAT fStart = -0.5f;
        TFLOAT fEnd = -0.15f;
        TFLOAT fStart2 = -0.125f;
        TFLOAT fEnd2 = -0.248f;
        if (m_iFuseKind == 1) {
            fStart *= 2.0f;
            fEnd *= 2.0f;
            fEnd2 *= 2.0f;
            fStart2 *= 2.0f;
        }
        if (m_fFuseTime > fStart) {
            TFLOAT fTime = m_fFuseTime - fStart;
            if (m_fFuseTime < fEnd)
                m_aRefs268[0]->SetOpacity(fTime / (fEnd - fStart) * m_fSplashOpacity);
            else
                m_aRefs268[0]->SetOpacity(1.0f);
            TFLOAT fRatio = fTime / -fStart;
            TFLOAT fScale = (1.0f - fRatio) * 2.9f + 0.1f;
            if (m_iFuseKind == 1)
                fScale *= 1.8f;
            m_aRefs268[0]->m_vScale = TVector4(fScale, fScale, fScale, 1.0f);
            if (m_iFuseKind != 0 && m_fFuseTime < fStart2) {
                if (m_fFuseTime < fEnd2)
                    m_aRefs268[1]->SetOpacity(fTime / (fEnd2 - fStart) * m_fSplashOpacity);
                else
                    m_aRefs268[1]->SetOpacity(1.0f);
                fRatio = fTime / (fStart2 - fStart);
                TFLOAT fScale2 = (1.0f - fRatio) * 2.9f + 0.1f;
                if (m_iFuseKind == 1)
                    fScale2 *= 1.8f;
                m_aRefs268[1]->m_vScale = TVector4(fScale2, fScale2, fScale2, 1.0f);
            }
        } else {
            m_aRefs268[0]->SetVisible(0);
            m_aRefs268[1]->SetVisible(0);
            m_iBombState = 8;
        }
        break;
    }
    case 8:
        ABombManagerBase::ms_pSingleton->ReturnBomb(this);
        break;
    }
    UpdateFuseSpark();
}

void APropBomb::HitEntitiesInFlight()
{
    if (m_iThrown == 0)
        return;
    if (m_vPropVelocity.MagnitudeSq() <= 0.01f)
        return;
    TUINT32 iCount;
    AEntityHashResult *aResults = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, AGameplayData::ms_pSingleton->m_pWeapons->m_fBombPlanktonRadius,
            &iCount, TNULL, 0, 500, 0);
    for (TUINT32 i = 0; i < iCount; i++) {
        ANTWorldEntity *pEntity = AEntityHashResultAt(aResults, i).m_pEntity;
        if (pEntity->IsHostile() && !pEntity->IsDead()) {
            if (pEntity->IsA(&APlankton::ms_oClass) == TTRUE && pEntity->GetState() == 0x77)
                pEntity->OnTouched(*static_cast<TObject *>(this), &m_vTranslation, TNULL, TNULL);
            else if (((ANTCharEntity *)pEntity)->m_iPossessed == 0) {
                m_fFuseTime = 0.0f;
                m_iBombState = 6;
            }
        }
    }
}

void APropBomb::CreateCollision()
{
    if (!m_pCollision) {
        m_pCollision = new ACollisionObject(static_cast<TObject *>(this), ADefaultCollisionFlags::ms_iFlags);
        TUINT32 iSet = (TUINT32)m_pAnimatable->GetModelRef()->m_pModel->m_pCollision;
        if (iSet != 0) {
            ACollisionModelInstance *pList = new ACollisionModelInstance();
            pList->Create((ACollisionModelSet *)iSet, (AModelInstanceView *)m_pAnimatable->GetModelRef()->m_pSceneObject);
            m_pCollision->m_pList = pList;
        } else {
            m_pCollision->m_vHalfSize = *GetHalfSize();
        }
    }
    m_pCollision->m_iFlags = 0;
}

void APropBomb::CreateModel(TPString8 &a_rName)
{
    AAnimatableObjectManagerView *pTable = AAnimatableObjectManagerView::ms_pSingleton;
    void *pFound = pTable->FindType(&a_rName);
    if (pFound == TNULL)
        m_pAnimatable = (AAnimatableObject *)pTable->CreateObjectFromModel(a_rName.GetString8().m_pBuffer, m_iUnk25C, 0);
    else
        m_pAnimatable = (AAnimatableObject *)pTable->CreateObjectFromType(pFound, m_iUnk25C, 0);
    SetAnimatable(m_pAnimatable);
    m_pAnimatable->GetModelRef()->SetBlendModeAlpha();
}

void APropBomb::SetMatrix(const TMatrix44 &a_rcTransform)
{
    AWorldPropAnimated::SetMatrix(a_rcTransform);
    UpdateFuseSpark();
}

void APropBomb::SetPosition(const TVector4 &a_rcPosition)
{
    AWorldPropAnimated::SetPosition(a_rcPosition);
    UpdateFuseSpark();
}

void APropBomb::SetVisible(TINT a_iUnk)
{
    ANTWorldEntityAnimated::SetVisible(a_iUnk);
    if (m_pAnimatable)
        m_pAnimatable->SetVisible(a_iUnk);
}

void APropBomb::PreRenderUpdate()
{
    ANTWorldEntityAnimated::PreRenderUpdate();
    m_oRef260->UpdateBillboard();
    m_oRef264->UpdateBillboard();
}

void APropBomb::UpdateFuseSpark()
{
    TVector4 vPosition = GetTransform().AsBasisVector4(BASISVECTOR_UP);
    vPosition.Multiply(m_fBombScale * -0.2f);
    vPosition = GetTranslation() + vPosition;
    m_oRef260->SetPosition(vPosition);
    m_oRef264->SetPosition(vPosition);
}

// A function the original linker dropped left 0.0f, -0.5f and 1.0f here.
static TSTRIPPED TFLOAT APropBomb_StrippedConstants(TFLOAT a_fValue)
{
    if (a_fValue > 0.0f)
        return -0.5f;
    return 1.0f;
}

void APropBomb::HitEntitiesInBlast()
{
    TINT iUnk;
    TINT iType;
    TFLOAT fRadius;
    if (m_iFuseKind == 0) {
        iUnk = 0x20;
        iType = 0x6B;
        fRadius = AGameplayData::ms_pSingleton->m_pWeapons->m_fBombSearchRadius;
    } else {
        iUnk = 0x21;
        iType = 0x6C;
        fRadius = AGameplayData::ms_pSingleton->m_pWeapons->m_fBombThrownRadius;
    }
    ABombTargetCallback oCallback(this);
    TUINT32 iCount;
    AEntityHashResult *aResults = AEntityHash::ms_pSingleton->FindInRadius(&m_vTranslation, fRadius, &iCount,
                                                                          &oCallback, 0, 500, 0);
    TArray<ANTWorldEntity *> oEntities(iCount, iCount);
    oEntities.SetNumElements(iCount);
    for (TUINT32 i = 0; i < iCount; i++)
        oEntities[i] = aResults[i].m_pEntity;
    if (iCount != 0) {
        for (TUINT32 i = 0; i < iCount; i++) {
            ANTWorldEntity *pEntity = oEntities[i];
            TObject &rObject = *pEntity;
            if (pEntity->IsVisible() == 1) {
                if (rObject.IsA(&AEnemy::ms_oClass) == TTRUE || rObject.IsA(&APropInteractable::ms_oClass) == TTRUE)
                    pEntity->HandleMessage(static_cast<TObject *>(this), iUnk, &m_vTranslation);
                else if (rObject.IsA(&APlayerEntity::ms_oClass) == TTRUE && pEntity == m_pThrower) {
                    pEntity->HandleMessage(static_cast<TObject *>(this), 0x6D, &m_vTranslation);
                    ((APlayerEntity *)pEntity)->ClearCarried();
                } else
                    pEntity->HandleMessage(static_cast<TObject *>(this), iType, &m_vTranslation);
            }
        }
    }
}

void APropBomb::SetCollisionEnabled(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        m_pCollision->m_iFlags = ADefaultCollisionFlags::ms_iFlags & ~0x10;
    } else {
        m_pCollision->m_iFlags = 0;
    }
}

TBOOL APropBomb::IsExplodedBy(ANTWorldEntity *a_pEntity) const
{
    TBOOL bResult = TFALSE;
    if (a_pEntity->IsA(&AEnemy::ms_oClass) == TTRUE || a_pEntity->IsA(&APropInteractable::ms_oClass) == TTRUE)
        bResult = TTRUE;
    return bResult;
}

void APropBomb::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    ANTWorldEntity *pOther = m_pHitEntity;
    if (pOther && !pOther->IsA(&APlankton::ms_oClass)) {
        if (!IsExplodedBy(pOther) || IsExploding() == TTRUE)
            return;
        if (a_iUnk == 0x6E) {
            m_iBombState = 6;
            m_fFuseTime = 0.0f;
        }
    }
    APropPickupable::HandleMessage(a_pUnk, a_iUnk, a_pOut);
}

TBOOL APropBomb::CanBePickedUpBy(ANTWorldEntity *)
{
    switch (m_iBombState) {
    case 1:
    case 4:
    case 5:
        return IsHeld() ^ 1;
    default:
        return TFALSE;
    }
}

TBOOL APropBomb::IsExploding() const
{
    switch (m_iBombState) {
    case 6:
    case 7:
    case 8:
        return TTRUE;
    }
    return TFALSE;
}

void APropBomb::Hide()
{
    m_fFuseTime = 1.0f;
    m_iBombState = 4;
    SetVisible(0);
    m_oRef260->SetVisible(0);
    m_oRef264->SetVisible(0);
    m_aRefs268[0]->SetVisible(0);
    m_aRefs268[1]->SetVisible(0);
}

void APropBomb::StartExplosion()
{
    m_fFuseTime = 0.0f;
    m_iBombState = 6;
    m_pCollision->m_iFlags = 0;
}

TVector4 APropBomb::GetReactionForce(const TVector4 &a_rcVec, AMotorComponent *a_pMotor)
{
    if (a_rcVec.y > 0.0f) {
        TVector4 vDir = ((ANTWorldEntity *)a_pMotor->m_pOwner)->GetTranslation() - GetTranslation();
        vDir.NormaliseXZ();
        return vDir;
    }
    return TVector4::VEC_ZERO;
}

// Another dropped function left -1.0f here.
static TSTRIPPED TFLOAT APropBomb_StrippedMinusOne() { return -1.0f; }

inline TBOOL APropBomb::IsBomb() { return TTRUE; }

inline void APropBomb::SetHeldLook(TINT) { }

inline TBOOL ABombTargetCallback::Accept(ANTWorldEntity *a_pEntity)
{
    if (m_pBomb == a_pEntity)
        return TFALSE;
    if (a_pEntity->IsA(&APlayerEntity::ms_oClass) == TTRUE) {
        if (((APlayerEntity *)a_pEntity)->m_pHeldProp == m_pBomb)
            return TTRUE;
    } else if (a_pEntity->IsA(&AEnemy::ms_oClass) == TTRUE || a_pEntity->IsA(&AIceCube::ms_oClass) ||
               a_pEntity->IsA(&APropInteractable::ms_oClass)) {
        return TTRUE;
    }
    return TFALSE;
}
