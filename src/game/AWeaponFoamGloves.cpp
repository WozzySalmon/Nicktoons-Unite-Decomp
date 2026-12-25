// Unit 0x7F18FBD8-0x7F191D90 (was game/AWeaponFoamGloves.cpp): AWeaponFoamGloves
// (include/game/AWeaponFoamGloves.h).

#include <new>
// TRenderName's inline SetName emits the "" before TSkeleton's "[ERROR]"
// message when it is read first; the remaining unused strings are supplied
// by TSTRIPPED functions in AWeaponFoamGloves.h.
#include "toshi/TRenderName.h"
#include "game/AAnimatableObject.h"
#include "game/AApplication.h"
#include "game/AWeaponFoamGloves.h"

// Strings of functions the linker removed (TSTRIPPED, include/toshi/Defines.h):
// the original's .rodata has them here; defined in this unit only, so they
// don't land in the units that include the header.
static TSTRIPPED const TCHAR *AWeaponFoamGloves_StrippedHAL1() { return "TTextureFactoryHAL"; }
static TSTRIPPED const TCHAR *AWeaponFoamGloves_StrippedHAL2() { return "TTextureResourceHAL"; }
static TSTRIPPED const TCHAR *AWeaponFoamGloves_StrippedRibbon1() { return "ribbon_particles"; }
static TSTRIPPED const TCHAR *AWeaponFoamGloves_StrippedRibbon2() { return "interp_ribbon_particles"; }
static TSTRIPPED const TCHAR *AWeaponFoamGloves_StrippedRibbon3() { return "bone_ribbon_particles"; }
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ANTWorldEntityAnimated.h"
#include "toshi/TString8.h"

TDEFINE_CLASS(AWeaponFoamGloves, AWeapon, 0x10000, 4);

// The glove's scale vector. Its four identical components are written from
// one constant in the static initialiser.
TVector4 s_oFoamGloveScale(1.0f, 1.0f, 1.0f, 1.0f);
TFLOAT s_fFoamGlovesAimCache;
TINT s_iFoamGlovesAimInitialised;

AWeaponFoamGloves::AWeaponFoamGloves()
    : m_fGloveScale(1.0f), m_iPunching(0), m_iInflating(0), m_pRightRibbon(TNULL), m_pLeftRibbon(TNULL), m_pEmitter(TNULL),
      m_fLeftScale(1.0f), m_fRightScale(1.0f), m_iMainLocatorBone(-1), m_iEffectsActive(0), m_fScaleSpeed(1.0f)
{
    void *pBuffer = TMalloc(0x800, TNULL, TNULL, -1);
    for (TINT i = 0; i < 32; i++)
        new (&((TMatrix44 *)pBuffer)[i]) TMatrix44();
    m_pMatrixBuffer = pBuffer;
    m_pRightGlove = AModelManager::ms_pSingleton->CreateInstance(TString8("bob_glove_R", 0));
    m_pRightGlove->SetVisible(0);
    m_pRightGlove->DisableMultiTexture();
    m_pLeftGlove = AModelManager::ms_pSingleton->CreateInstance(TString8("bob_glove_L", 0));
    m_pLeftGlove->SetVisible(0);
    m_pLeftGlove->DisableMultiTexture();
    TFLOAT *pTimers = m_afTrailTimes;
    m_iRightBone = m_pRightGlove->GetBone(TString8("trail", 0));
    m_iLeftBone = m_pLeftGlove->GetBone(TString8("trail", 0));
    for (TINT i = 0; i < 2; i++) {
        m_apTrailModels[i] = AModelManager::ms_pSingleton->CreateInstance(TString8("fx_sbtrail", 0));
        if (m_apTrailModels[i] != TNULL) {
            m_apTrailModels[i]->SetBlendModeAlpha();
            m_apTrailModels[i]->SetFXMaterialFlag(0);
            m_apTrailModels[i]->SetOpacity(0.0f);
            m_apTrailModels[i]->SetVisible(0);
        }
        pTimers[i] = 0.0f;
    }
}

AWeaponFoamGloves::~AWeaponFoamGloves()
{
    if (m_pRightRibbon)
        delete m_pRightRibbon;
    if (m_pLeftRibbon)
        delete m_pLeftRibbon;
    {
        AModelInstance *pModel = m_pRightGlove.Get();
        m_pRightGlove = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    {
        AModelInstance *pModel = m_pLeftGlove.Get();
        m_pLeftGlove = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_pEmitter) {
        TNodeList<AParticle> *pList = &m_pEmitter->m_oParticleList;
        TNodeList<AParticle>::Iterator it = TNULL;
        for (it = pList->Begin(); it != pList->End(); it++)
            it->m_iUnk6C = 0;
    }
    if (m_pMatrixBuffer) {
        TFree(m_pMatrixBuffer);
        m_pMatrixBuffer = TNULL;
    }
    for (TINT i = 0; i < 2; i++) {
        if (m_apTrailModels[i]) {
            AModelInstance *pModel = m_apTrailModels[i].Get();
            m_apTrailModels[i] = TNULL;
            AModelManager::ms_pSingleton->DestroyInstance(pModel);
        }
    }
}
void AWeaponFoamGloves::SetOwner(void *a_pEntity)
{
    ANTWorldEntityAnimated *pEntity = static_cast<ANTWorldEntityAnimated *>(a_pEntity);
    {
        TRef<AModelInstance> oRef(pEntity->m_pAnimatable->GetModelRef());
        m_iRightHandBone = oRef.Get()->GetBone(TString8("c_r_hand", 0));
    }
    {
        TRef<AModelInstance> oRef(pEntity->m_pAnimatable->GetModelRef());
        m_iLeftHandBone = oRef.Get()->GetBone(TString8("ch_l_locator", 0));
    }
    {
        TRef<AModelInstance> oRef(pEntity->m_pAnimatable->GetModelRef());
        m_iMainLocatorBone = oRef.Get()->GetBone(TString8("ch_main_locator", 0));
    }
    m_iRightGloveBone = m_pRightGlove->GetBone(TString8("karateglove_r_locator", 0));
    m_iLeftGloveBone = m_pLeftGlove->GetBone(TString8("karateglove_l_locator", 0));
    m_pRightRibbon = new AMissileEffect(a_pEntity, 0x26, &g_strJumpSlamBob, &g_strDustRing, -0xB1, 1.0f);
    m_pLeftRibbon = new AMissileEffect(a_pEntity, 0x26, &g_strJumpSlamBob, &g_strDustRing, -0xB1, 1.0f);
    m_pEntity = a_pEntity;
}

void AWeaponFoamGloves::SetVisible(TBOOL a_bVisible)
{
    if (m_pLeftGlove)
        m_pLeftGlove->SetVisible(a_bVisible);
    if (m_pRightGlove)
        m_pRightGlove->SetVisible(a_bVisible);
}

void AWeaponFoamGloves::SetGloveScale(TFLOAT a_fScale)
{
    AModelInstance *pModel = m_pLeftGlove;
    if (pModel) {
        TVector4 *pVec = &pModel->m_vScale;
        TFLOAT fValue = m_fLeftScale * a_fScale;
        pVec->x = fValue;
        pVec->y = fValue;
        pVec->z = fValue;
        pVec->w = 1.0f;
    }
    pModel = m_pRightGlove;
    if (pModel) {
        TVector4 *pVec = &pModel->m_vScale;
        TFLOAT fValue = m_fRightScale * a_fScale;
        pVec->x = fValue;
        pVec->y = fValue;
        pVec->z = fValue;
        pVec->w = 1.0f;
    }
}

void AWeaponFoamGloves::Fire(const TVector4 &a_rVec, TBOOL a_bCharged)
{
    // The aim limit: cosf of the tuning angle (degrees to radians), worked out once.
    if (s_iFoamGlovesAimInitialised == 0) {
        s_fFoamGlovesAimCache = cosf(AGameplayData::ms_pSingleton->m_pAiming->m_fGlovesAngle * 0.017453294f);
        s_iFoamGlovesAimInitialised = 1;
    }
    TINT iEquipped = AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(7), 7);
    TINT iKind = iEquipped == 2 ? 0x25 : 0x24;
    HitEntitiesInFront(a_rVec, AGameplayData::ms_pSingleton->m_pAiming->m_fGlovesReach, iKind, s_fFoamGlovesAimCache);
    ReleaseGloves();
    m_iPunching = 0;
}

void AWeaponFoamGloves::Update(TFLOAT a_fDeltaTime)
{
    if (m_iInflating == 1) {
        if (m_afTrailTimes[0] > 0.0f) {
            m_fRightScale = m_fScaleSpeed * a_fDeltaTime + m_fRightScale;
            if (m_fRightScale > 2.5f)
                m_fRightScale = 2.5f;
        }
        if (m_afTrailTimes[1] > 0.0f) {
            m_fLeftScale = m_fScaleSpeed * a_fDeltaTime + m_fLeftScale;
            if (m_fLeftScale > 2.5f)
                m_fLeftScale = 2.5f;
        }
    } else if (m_fLeftScale != 1.0f || m_fRightScale != 1.0f) {
        m_fRightScale -= a_fDeltaTime * m_fScaleSpeed;
        if (m_fRightScale < 1.0f)
            m_fRightScale = 1.0f;
        m_fLeftScale -= a_fDeltaTime * m_fScaleSpeed;
        if (m_fLeftScale < 1.0f)
            m_fLeftScale = 1.0f;
    }
    if (m_iPunching != 0) {
        m_fGloveScale += a_fDeltaTime;
        if (m_fGloveScale > 2.0f)
            m_fGloveScale = 2.0f;
        m_pLeftGlove->m_vScale = s_oFoamGloveScale * m_fGloveScale * m_fLeftScale;
        m_pRightGlove->m_vScale = s_oFoamGloveScale * m_fGloveScale * m_fRightScale;
    } else if (m_fGloveScale != 1.0f) {
        m_fGloveScale -= a_fDeltaTime * 3.0f;
        if (m_fGloveScale < 1.0f)
            m_fGloveScale = 1.0f;
        m_pLeftGlove->m_vScale = s_oFoamGloveScale * m_fGloveScale * m_fLeftScale;
        m_pRightGlove->m_vScale = s_oFoamGloveScale * m_fGloveScale * m_fRightScale;
    } else {
        m_pLeftGlove->m_vScale = s_oFoamGloveScale * m_fLeftScale;
        m_pRightGlove->m_vScale = s_oFoamGloveScale * m_fRightScale;
    }
    m_pRightRibbon->Update(a_fDeltaTime);
    m_pLeftRibbon->Update(a_fDeltaTime);
    UpdateInflateEffects(a_fDeltaTime);
    if (m_pEmitter) {
        AParticleSystemGeneric *pObj = m_pEmitter->m_pData->m_pSystem;
        if (pObj->m_pEmitter->GetNumParticles() == 0) {
            TNodeList<AParticle>::Iterator it;
            TNodeList<AParticle> &rList = m_pEmitter->m_oParticleList;
            for (it = rList.Begin(); it != rList.End(); it++)
                it->m_iUnk6C = 0;
            pObj->Kill();
            m_pEmitter = TNULL;
        } else {
            TNodeList<AParticle>::Iterator it;
            TINT i = 0;
            TNodeList<AParticle> &rList = m_pEmitter->m_oParticleList;
            for (it = rList.Begin(); it != rList.End(); it++, i++)
                it->m_iUnk6C = i * 0x40 + (TUINT32)m_pMatrixBuffer;
            m_pEmitter->FaceCamera();
        }
    }
}

void AWeaponFoamGloves::UpdateGloves()
{
    TMatrix44 oBone, oLocal, oOut;
    TMatrix44 oBase = TMatrix44::IDENTITY;
    {
        TRef<AModelInstance> oRef(((ANTWorldEntityAnimated *)m_pEntity)->m_pAnimatable->GetModelRef());
        oRef.Get()->GetBoneLocalMatrix(m_iRightHandBone, oBone);
    }
    {
        oBase.Translate(0.026f, 0.048f, 0.002f);
    }
    oBase.Rotate(-0.0069f, -0.0151f, -3.1378f);
    {
        TRef<AModelInstance> oRef(((ANTWorldEntityAnimated *)m_pEntity)->m_pAnimatable->GetModelRef());
        oRef.Get()->m_pSceneObject->m_TransformObject.GetLocalMatrixImp(oLocal);
    }
    oOut = oLocal * oBone * oBase;
    m_pRightGlove->SetMatrix(oOut);
    {
        TRef<AModelInstance> oRef(((ANTWorldEntityAnimated *)m_pEntity)->m_pAnimatable->GetModelRef());
        oRef.Get()->GetBoneLocalMatrix(m_iLeftHandBone, oBone);
    }
    {
        TRef<AModelInstance> oRef(((ANTWorldEntityAnimated *)m_pEntity)->m_pAnimatable->GetModelRef());
        oRef.Get()->m_pSceneObject->m_TransformObject.GetLocalMatrixImp(oLocal);
    }
    oOut = oLocal * oBone;
    m_pLeftGlove->SetMatrix(oOut);
}

void AWeaponFoamGloves::StartInflating(TBOOL a_bUnk1, TBOOL a_bUnk2, TFLOAT a_fScaleSpeed)
{
    m_iInflating = 1;
    if (a_bUnk2)
        InflateGlove(0);
    if (a_bUnk1)
        InflateGlove(1);
    m_fScaleSpeed = a_fScaleSpeed;
    m_iEffectsActive = 1;
}

void AWeaponFoamGloves::InflateGlove(TINT a_iIndex)
{
    m_afTrailTimes[a_iIndex] = 0.33f;
    if (m_apTrailModels[a_iIndex]) {
        m_apTrailModels[a_iIndex]->SetVisible(1);
        m_apTrailModels[a_iIndex]->SetOpacity(0.0f);
    }
}

void AWeaponFoamGloves::UpdateInflateEffects(TFLOAT a_fDeltaTime)
{
    ANTWorldEntityAnimated *pEntity = (ANTWorldEntityAnimated *)m_pEntity;
    TMatrix44 oBone;
    {
        TRef<AModelInstance> oRef(pEntity->m_pAnimatable->GetModelRef());
        oRef.Get()->GetBoneMatrix(m_iMainLocatorBone, oBone);
    }
    for (TINT i = 0; i <= 1; i++) {
        if (m_afTrailTimes[i] > 0.0f) {
            TFLOAT fTimer = m_afTrailTimes[i] -= a_fDeltaTime;
            if (fTimer <= 0.0f) {
                m_apTrailModels[i]->SetVisible(0);
                m_afTrailTimes[i] = 0.0f;
            } else {
                TFLOAT fValue = 0.33f - fTimer;
                if (fValue <= 0.1f)
                    m_apTrailModels[i]->SetOpacity(fValue * 10.0f);
                else if (fValue >= 0.18f)
                    m_apTrailModels[i]->SetOpacity(fTimer * 6.6666665f);
                else
                    m_apTrailModels[i]->SetOpacity(1.0f);
                if (m_iEffectsActive == 1 && m_apTrailModels[i]) {
                    if (i == 1) {
                        TMatrix44 oMatrix = TMatrix44::IDENTITY;
                        MirrorMatrix(oBone, oMatrix);
                        m_apTrailModels[i]->SetMatrix(oMatrix);
                    } else {
                        m_apTrailModels[i]->SetMatrix(oBone);
                    }
                }
            }
        }
    }
}

void AWeaponFoamGloves::ReleaseGloves()
{
    m_iEffectsActive = 0;
    if (m_iInflating == 0)
        return;
    m_iInflating = 0;
    if (m_iPunching == 0)
        return;

    AWeaponManager *pWeapons = AWeaponManager::ms_pSingleton;
    TINT iWeapon = GetWeaponType();
    TINT iType;
    TFLOAT fSpeed;
    if (pWeapons->GetLevel(AWeaponManager::GetWeaponOwner(iWeapon), iWeapon) == 2) {
        iType = 0x27;
        fSpeed = AGameplayData::ms_pSingleton->m_pWeapons->m_fGloveEffectSpeed2;
    } else {
        iType = 0x26;
        fSpeed = AGameplayData::ms_pSingleton->m_pWeapons->m_fGloveEffectSpeed;
    }
    void *pEffect = AParticleManager::ms_pSingleton->StartEffect(g_strSoakSlamImpact, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
    if (pEffect)
        m_pEmitter = (static_cast<AParticleSystemGeneric *>(pEffect))->GetEmitter(g_strSoakSlamImpact);

    TVector4 vLeft;
    TVector4 vRight;
    TMatrix44 oMatrix;
    m_pRightGlove->GetBoneMatrix(m_iRightBone, oMatrix);
    oMatrix.GetTranslation(vLeft);
    vLeft.y = (static_cast<ANTWorldEntity *>(m_pEntity))->m_vTranslation.y;
    m_pLeftRibbon->StartRibbon(vLeft, fSpeed, iType, 0);
    if (m_pEmitter) {
        m_pEmitter->m_pData->m_pSystem->m_vPosition = vLeft;
        m_pEmitter->EmitCount(0x10);
    }
    m_pLeftGlove->GetBoneMatrix(m_iLeftBone, oMatrix);
    oMatrix.GetTranslation(vRight);
    vRight.y = (static_cast<ANTWorldEntity *>(m_pEntity))->m_vTranslation.y;
    m_pRightRibbon->StartRibbon(vRight, fSpeed, iType, 0);
    if (m_pEmitter) {
        m_pEmitter->m_pData->m_pSystem->SetPosition(vRight);
        m_pEmitter->EmitCount(0x10);
        if (m_pEmitter) {
            TNodeList<AParticle>::Iterator it;
            TINT i = 0;
            TNodeList<AParticle> &rList = m_pEmitter->m_oParticleList;
            for (it = rList.Begin(); it != rList.End(); it++, i++)
                it->m_iUnk6C = i * 0x40 + (TUINT32)m_pMatrixBuffer;
            m_pEmitter->FaceCamera();
        }
    }
    GetShotCost(1, 1);
    Rumble(1, 2, 4);
}

void AWeaponFoamGloves::MirrorMatrix(const TMatrix44 &a_rcIn, TMatrix44 &a_rMatrix)
{
    a_rMatrix.Identity();
    TVector4 vScaled;
    TMatrix44 oEntity = static_cast<ANTWorldEntity *>(m_pEntity)->GetTransform();
    // Reflects each row (and then the position, relative to the holder)
    // across the plane through the holder with the holder's right vector as
    // its normal: v - 2 * (v . n) * n.
    for (TINT i = 0; i < 3; i++) {
        vScaled = oEntity.AsBasisVector4(BASISVECTOR_RIGHT);
        vScaled.Multiply(vScaled.DotProduct3(a_rcIn.AsBasisVector4((BASISVECTOR)i)) * -2.0f);
        a_rMatrix.SetBasisVector4((BASISVECTOR)i, vScaled + a_rcIn.AsBasisVector4((BASISVECTOR)i));
    }
    TVector4 vDelta = a_rcIn.GetTranslation() - oEntity.GetTranslation();
    vScaled = oEntity.AsBasisVector4(BASISVECTOR_RIGHT);
    vScaled.Multiply(TVector4::DotProduct3(vScaled, vDelta) * -2.0f);
    vDelta.Add(vScaled);
    vDelta.Add(oEntity.GetTranslation());
    vDelta.w = 1.0f;
    a_rMatrix.SetTranslation(vDelta);
}
