// Unit 0x7F0848B4-0x7F086C64: ANTWorldEntityAnimated, the world entity
// with an animated model (the actors' and the characters' parent).
#include <new>

// The "[ERROR] %s is to long" text and the TTextureFactory HAL names in
// .rodata come from these two headers.
#include "toshi/TTextureFactory.h"
#include "toshi/TSkeleton.h"
#include "game/ANTWorldEntityAnimated.h"
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AApplication.h"
#include "game/AConsoleVar.h"
#include "game/AFreeCamera.h"
#include "game/AModelInstance.h"
#include "game/ANamedAnimationSet.h"
#include "game/ANTEntityManager.h"
#include "game/AParticleSystemGeneric.h"
#include "game/ASSeq.h"
#include "game/ANamedAnimation.h"
#include "game/AEntityParams.h"
#include "game/TModelSceneObjectView.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"

// The model instance's world position (GetModelPosition; AModelInstance.h
// declares it without the output vector).
extern void GetModelPosition(AModelInstance *a_pModel, TVector4 &a_rOut) __asm__("GetModelPosition__FP14AModelInstanceR8TVector4");

// The default parameters of a named animation (game/ANamedAnimation.h).
extern ANamedAnimationSettings g_oDefaultAnimationSettings;
// The animation played when a sequence animation ends ("idle", pooled).
extern TPString8 g_strIdleLp __asm__("g_strIdleLp");
extern const TFLOAT g_fPi __asm__("g_fPi");
extern const TFLOAT g_fHalfPi __asm__("g_fHalfPi");

TClass *ANTWorldEntityAnimated::GetClass() const { return &ms_oClass; }
TObject *ANTWorldEntityAnimated::CreateTObject() { return new ANTWorldEntityAnimated(); }
TObject *ANTWorldEntityAnimated::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ANTWorldEntityAnimated(); }
void ANTWorldEntityAnimated::InitialiseClass() {}
void ANTWorldEntityAnimated::DeinitialiseClass() {}

ANTWorldEntityAnimated::ANTWorldEntityAnimated(const TPString8 &a_rName)
    : m_pAnimatable(TNULL), m_pDefaultAnimation(TNULL), m_iSequenceLoops(0), m_iNumAttachments(0), m_iNumParticles(0)
{
    AAnimatableObjectManager *pTable = AAnimatableObjectManager::ms_pSingleton;
    void *pFound = pTable->FindType(&a_rName);
    if (pFound == TNULL) {
        m_pAnimatable = pTable->CreateObjectFromModel(a_rName.GetString(), (TINT)this, 0);
        if (m_pAnimatable) {
            TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
            m_oEventListener.Connect(&oModel->m_oEmitter8, this, ModelEventCallback, 0);
        }
    } else {
        m_pAnimatable = pTable->CreateObjectFromType(pFound, (TINT)this, 0);
        TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
        m_oEventListener.Connect(&oModel->m_oEmitter8, this, ModelEventCallback, 0);
    }
    m_pSequenceAnimation = new ANamedAnimation(&g_oGlobalAllocator);
    for (TINT i = 0; i < 2; i++) {
        m_aAttachments[i].m_iBone = -1;
        m_aAttachments[i].m_pEntity = TNULL;
    }
    for (TINT j = 0; j < 5; j++) {
        m_aParticles[j].m_iBone = -1;
        m_aParticles[j].m_pSystem = TNULL;
    }
    m_pDefaultAnimation = new ANamedAnimation(&g_oGlobalAllocator);
}

ANTWorldEntityAnimated::ANTWorldEntityAnimated()
    : m_pAnimatable(TNULL), m_pDefaultAnimation(TNULL), m_iSequenceEndless(0), m_iSequenceLoops(0), m_iNumAttachments(0), m_iNumParticles(0)
{
    m_pSequenceAnimation = new ANamedAnimation(&g_oGlobalAllocator);
    for (TINT i = 0; i < 2; i++) {
        m_aAttachments[i].m_iBone = -1;
        m_aAttachments[i].m_pEntity = TNULL;
    }
    for (TINT j = 0; j < 5; j++) {
        m_aParticles[j].m_iBone = -1;
        m_aParticles[j].m_pSystem = TNULL;
    }
    m_pDefaultAnimation = new ANamedAnimation(&g_oGlobalAllocator);
}

ANTWorldEntityAnimated::~ANTWorldEntityAnimated()
{
    if (m_pAnimatable) {
        m_pAnimatable->m_oAnimations.GetNamedAnimationSet()->RemoveAnimation(m_pSequenceAnimation);
        if (m_pDefaultAnimation)
            m_pAnimatable->m_oAnimations.GetNamedAnimationSet()->RemoveAnimation(m_pDefaultAnimation);
        m_oEventListener.Disconnect();
        AAnimatableObjectManager::ms_pSingleton->DestroyObject(m_pAnimatable);
    }
    if (m_pSequenceAnimation)
        delete m_pSequenceAnimation;
    if (m_pDefaultAnimation)
        delete m_pDefaultAnimation;
    m_pDefaultAnimation = TNULL;
}

void ANTWorldEntityAnimated::Tick(TFLOAT a_fDeltaTime)
{
    ANTWorldEntity::Tick(a_fDeltaTime);
}

TINT ANTWorldEntityAnimated::IsVisible()
{
    if (m_pAnimatable)
        return m_pAnimatable->GetModelInstance()->m_iFlags & 1;
    return 0;
}

void ANTWorldEntityAnimated::SetVisible(TINT a_iUnk)
{
    if (m_pAnimatable)
        m_pAnimatable->SetVisible(a_iUnk);
}

TBOOL ANTWorldEntityAnimated::OnModelEvent(void *a_pOwner, void *a_pData)
{
    switch (*(TINT *)a_pData) {
    case 0:
        OnVisibilityChanged(TTRUE);
        break;
    case 1:
        OnVisibilityChanged(TFALSE);
        break;
    }
    return TTRUE;
}

TBOOL ANTWorldEntityAnimated::ModelEventCallback(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return ((ANTWorldEntityAnimated *)a_pCaller)->OnModelEvent(a_pOwner, a_pData);
}

void ANTWorldEntityAnimated::SetMatrix(const TMatrix44 &a_rcTransform)
{
    ANTWorldEntity::SetMatrix(a_rcTransform);
    if (m_pAnimatable)
        m_pAnimatable->GetModelRef()->SetMatrix(GetTransform());
}

void ANTWorldEntityAnimated::SetPosition(const TVector4 &a_rcPosition)
{
    ANTWorldEntity::SetPosition(a_rcPosition);
    if (m_pAnimatable)
        m_pAnimatable->GetModelRef()->SetMatrix(GetTransform());
}

void ANTWorldEntityAnimated::SetFacingDirection(const TVector4 &a_rcDirection)
{
    ANTWorldEntity::SetFacing(a_rcDirection, TVector4::VEC_NEGY);
    if (m_pAnimatable)
        m_pAnimatable->GetModelRef()->SetDirection(a_rcDirection);
}

void ANTWorldEntityAnimated::ProcessParams(AEntityParams *a_pProperties)
{
    TPString8 strModel;
    if (a_pProperties->GetString(strModel, "Model") && ((const TString8 *)strModel)->Length() > 0 && m_pAnimatable == TNULL) {
        AAnimatableObjectManager *pTable = AAnimatableObjectManager::ms_pSingleton;
        void *pFound = pTable->FindType(&strModel);
        if (pFound == TNULL) {
            m_pAnimatable = pTable->CreateObjectFromModel(strModel.GetString(), (TINT)this, 0);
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
    }
    if (a_pProperties->GetString(m_strDefaultAnimation, "Animation") && ((const TString8 *)m_strDefaultAnimation)->Length() != 0) {
        ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();
        pSet->RemoveAnimation(m_pDefaultAnimation);
        ANamedAnimationSettings oParams;
        oParams.m_iUnk10 = 1;
        a_pProperties->GetFloat(oParams.m_oVec.w, "Speed");
        if (oParams.m_oVec.w < 0.0f)
            oParams.m_oVec.w = 1.0f;
        if (m_pDefaultAnimation->Create(&m_strDefaultAnimation, m_pAnimatable->GetModelRef()->GetSkeleton(), oParams)) {
            pSet->AddAnimation(m_pDefaultAnimation);
            AAnimatableObjectManager::ms_pSingleton->AddBreakpoints(m_pAnimatable);
            m_pAnimatable->PlayAnimation(m_strDefaultAnimation);
        }
    }
    ANTWorldEntity::ProcessParams(a_pProperties);
}

void ANTWorldEntityAnimated::PostCreate()
{
    if (m_pAnimatable)
        AAnimatableObjectManager::ms_pSingleton->AddBreakpoints(m_pAnimatable);
}

void ANTWorldEntityAnimated::UpdateVisibility(void *a_pPlanes, TINT a_iCount)
{
    if (m_pAnimatable == TNULL) {
        ANTWorldEntity::UpdateVisibility(a_pPlanes, a_iCount);
        return;
    }
    TVector4 vCentre;
    AModelInstance *pModel = m_pAnimatable->GetModelRef();
    GetModelPosition(pModel, vCentre);
    TBOOL bVisible = TTRUE;
    TModelSceneObjectView *pTransform = pModel->m_pSceneObject;
    // The model's bounding sphere, turned from the file's z-up axes.
    TSphere oSphere;
    oSphere = pTransform->m_pModelInstance->m_pModel->m_LODs[0].m_BoundingSphere;
    TFLOAT fZ = oSphere.m_Origin.z;
    oSphere.m_Origin.z = oSphere.m_Origin.y;
    oSphere.m_Origin.y = -fZ;
    const TVector4 &rCentre = TranslateCentre(vCentre, oSphere.m_Origin, pTransform->GetTranslation());

    const TVector4 *pPlanes = (const TVector4 *)a_pPlanes;
    for (TINT i = 0; i < a_iCount; i++) {
        if (pPlanes[i].x * rCentre.x + pPlanes[i].y * rCentre.y + pPlanes[i].z * rCentre.z - pPlanes[i].w < -oSphere.m_fRadius) {
            bVisible = TFALSE;
            break;
        }
    }

    // On screen: detail 0; off screen: 1 near the camera, 2 far from it.
    if (bVisible)
        SetEntityLOD(0);
    else if (TVector4::DistanceSq(ACameraManager::ms_pSingleton->GetCurrentCamera()->GetMatrix().GetTranslation(), vCentre) < 2500.0f)
        SetEntityLOD(1);
    else
        SetEntityLOD(2);

    pModel->SetCulled(bVisible);
    TUINT32 uiShown = 0;
    if (pModel->m_iFlags & 1)
        uiShown = (pModel->m_iFlags >> 1) & 1;
    pModel->m_pSceneObject->m_uiFlags = (pModel->m_pSceneObject->m_uiFlags & ~1) | uiShown;

    SetEntityBits(0x10, bVisible);

    if (IsVisible()) {
        if (m_ucEntityBits & 0x10)
            PreRenderUpdate();
        else
            UpdateAttachments();
    }
}

TBOOL ANTWorldEntityAnimated::SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor)
{
    for (TINT i = 0; i < 2; i++) {
        m_aAttachments[i].m_pEntity = TNULL;
        m_aAttachments[i].m_iBone = -1;
    }
    m_iNumAttachments = 0;
    for (TINT j = 0; j < 5; j++) {
        if (m_aParticles[j].m_pSystem)
            m_aParticles[j].m_pSystem->Kill();
        m_aParticles[j].m_pSystem = TNULL;
        m_aParticles[j].m_iBone = -1;
    }
    m_iNumParticles = 0;
    return ANTWorldEntity::SetInSequence(a_iStart, a_pSeq, a_iActor);
}

TBOOL ANTWorldEntityAnimated::StartSeqCommand(TINT a_iType, void *a_pCommand)
{
    if (!IsIdle())
        return TFALSE;

    switch (a_iType) {
    case ASSeq::COMMAND_PLAYANIM: {
        const ASSeq::PlayAnimCommand *pAnim = (const ASSeq::PlayAnimCommand *)a_pCommand;
        TPString8 strName = TPString8::Create(TStringPools::GetTPString8Pool(), pAnim->m_szAnimName);
        ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();
        TBOOL bFound = TFALSE;
        TINT iCount = pSet->GetNumLoaded();
        for (TINT i = 0; i < iCount; i++) {
            if (pSet->GetLoaded(i)->m_oName == strName)
                bFound = TTRUE;
        }
        if (!bFound) {
            pSet->RemoveAnimation(m_pSequenceAnimation);
            m_pSequenceAnimation->Create(&strName, m_pAnimatable->GetModelRef()->GetSkeleton(), g_oDefaultAnimationSettings);
            m_pSequenceAnimation->m_iLoop = pAnim->m_iLoop == -1;
            pSet->AddAnimation(m_pSequenceAnimation);
        }
        m_pAnimatable->KillAllAnimations();
        if (m_pAnimatable->PlayAnimation(strName)) {
            m_iSequenceLoops = pAnim->m_iLoop;
            m_iSequenceEndless = pAnim->m_iLoop == -1;
            m_iSeqAction = SEQACTION_ANIM;
            SetState(4, -1.0f);
        }
        break;
    }
    case ASSeq::COMMAND_CUSTOM: {
        const ASSeq::CustomCommand *pCommand = (const ASSeq::CustomCommand *)a_pCommand;
        if (TStringManager::String8CompareNoCase(pCommand->m_szCommand, "particleStart") == 0) {
            StartParticleEffect(pCommand->m_szData1, pCommand->m_szData2);
        } else if (TStringManager::String8CompareNoCase(pCommand->m_szCommand, "particleStop") == 0) {
            StopParticleEffect(pCommand->m_szData1);
        } else if (TStringManager::String8CompareNoCase(pCommand->m_szCommand, "Hide") == 0) {
            SetVisible(0);
        } else if (TStringManager::String8CompareNoCase(pCommand->m_szCommand, "show") == 0) {
            SetVisible(1);
        } else if (TStringManager::String8CompareNoCase(pCommand->m_szCommand, "attachToParentNode") == 0) {
            ANTWorldEntityAnimated *pParent = static_cast<ANTWorldEntityAnimated *>(
                ANTEntityManager::ms_pSingleton->FindByName(TString8(pCommand->m_szData1)));
            if (pParent)
                pParent->AttachEntity(pCommand->m_szData2, this);
        }
        break;
    }
    default:
        return ANTWorldEntity::StartSeqCommand(a_iType, a_pCommand);
    }
    return TTRUE;
}

TBOOL ANTWorldEntityAnimated::UpdateSeqCommand(TINT a_iType, void *a_pCommand, TFLOAT a_fDeltaTime)
{
    if (m_iSeqAction == SEQACTION_ANIM)
        return UpdateSequenceAnimation(a_pCommand);
    return ANTWorldEntity::UpdateSeqCommand(a_iType, a_pCommand, a_fDeltaTime);
}

TBOOL ANTWorldEntityAnimated::UpdateSequenceAnimation(void *a_pEvent)
{
    const ASSeq::PlayAnimCommand *pAnim = (const ASSeq::PlayAnimCommand *)a_pEvent;
    TBOOL bDone = TFALSE;
    TPString8 strName = TPString8::Create(TStringPools::GetTPString8Pool(), pAnim->m_szAnimName);
    if (m_pAnimatable->IsPlayingAnimation(strName)) {
        AToshiAnimationRef *pRef = m_pAnimatable->m_oAnimations.FindAnimationRef(strName);
        TFLOAT fEnd = pRef->GetDuration();
        if (pRef->GetTime() > fEnd - 0.1f) {
            if (m_iSequenceLoops > 0) {
                if (--m_iSequenceLoops > 0) {
                    pRef->SetTime(0.0f);
                } else {
                    if (!m_pAnimatable->PlayAnimation(g_strIdleLp))
                        m_pAnimatable->PlayAnimation(TPString8::Create(TStringPools::GetTPString8Pool(), "idle"));
                    bDone = TTRUE;
                }
            } else {
                if (m_iSequenceEndless == 0) {
                    m_pAnimatable->StopAnimation(pRef->m_pNamedAnimation->m_oName);
                    if (!m_pAnimatable->PlayAnimation(g_strIdleLp))
                        m_pAnimatable->PlayAnimation(TPString8::Create(TStringPools::GetTPString8Pool(), "idle"));
                }
                bDone = TTRUE;
            }
        }
    } else {
        bDone = TTRUE;
    }
    if (bDone)
        m_iSeqAction = SEQACTION_NONE;
    return bDone;
}

TBOOL ANTWorldEntityAnimated::AttachEntity(const TCHAR *a_szBone, ANTWorldEntity *a_pEntity)
{
    TINT iBone = m_pAnimatable->GetModelRef()->GetBone(TString8(a_szBone));
    if (m_iNumAttachments > 1 || iBone == -1 || a_pEntity == TNULL)
        return TFALSE;
    for (TINT i = 0; i < 2; i++) {
        if (m_aAttachments[i].m_pEntity == TNULL) {
            m_aAttachments[i].m_pEntity = a_pEntity;
            m_aAttachments[i].m_iBone = iBone;
            m_iNumAttachments++;
            return TTRUE;
        }
    }
    return TFALSE;
}

void ANTWorldEntityAnimated::DetachEntity(ANTWorldEntity *a_pEntity)
{
    for (TINT i = 0; i < 2; i++) {
        if (m_aAttachments[i].m_pEntity == a_pEntity) {
            m_aAttachments[i].m_pEntity = TNULL;
            m_aAttachments[i].m_iBone = -1;
            m_iNumAttachments--;
            return;
        }
    }
}

void ANTWorldEntityAnimated::MoveAttachments()
{
    if (m_iNumAttachments > 0) {
        for (TINT i = 0; i < 2; i++) {
            if (m_aAttachments[i].m_pEntity) {
                TMatrix44 mBone;
                m_pAnimatable->GetModelRef()->GetBoneMatrix(m_aAttachments[i].m_iBone, mBone);
                mBone.RotateX2(-g_fHalfPi);
                mBone.RotateY2(g_fPi);
                m_aAttachments[i].m_pEntity->SetMatrix(mBone);
            }
        }
    }
    if (m_iNumParticles > 0) {
        for (TINT j = 0; j < 5; j++) {
            if (m_aParticles[j].m_pSystem) {
                TMatrix44 mBone;
                m_pAnimatable->GetModelRef()->GetBoneMatrix(m_aParticles[j].m_iBone, mBone);
                TVector4 vPosition = mBone.GetTranslation();
                TVector4 vDirection = mBone.AsBasisVector4(BASISVECTOR_UP);
                m_aParticles[j].m_pSystem->SetPosition(vPosition);
                m_aParticles[j].m_pSystem->SetDirection(vDirection);
            }
        }
    }
}

void ANTWorldEntityAnimated::UpdateAttachments()
{
    MoveAttachments();
}

TBOOL ANTWorldEntityAnimated::StartParticleEffect(const TCHAR *a_szName, const TCHAR *a_szBone)
{
    if (m_iNumParticles > 4)
        return TFALSE;
    AModelInstance *pModel = m_pAnimatable->GetModelRef();
    TINT iBone = pModel->GetSkeletonInstance()->GetBoneID(a_szBone);
    TVector4 vPosition;
    TVector4 vDirection;
    if (iBone == -1) {
        vPosition = m_vTranslation;
        TMatrix44 mTransform = GetTransform();
        vDirection = mTransform.AsBasisVector3(BASISVECTOR_UP);
    } else {
        TMatrix44 mBone;
        pModel->GetBoneMatrix(iBone, mBone);
        mBone.GetTranslation(vPosition);
        mBone.GetBasisVector4(BASISVECTOR_UP, vDirection);
    }
    TPString8 strName = TPString8::Create(TStringPools::GetTPString8Pool(), a_szName);
    AParticleSystemGeneric *pSystem = AParticleManager::ms_pSingleton->StartEffect(strName, vPosition, vDirection, TTRUE);
    if (pSystem) {
        for (TINT i = 0; i < 5; i++) {
            if (m_aParticles[i].m_pSystem == TNULL) {
                m_aParticles[i].m_uiName = TStringManager::String8Hash(a_szName);
                m_aParticles[i].m_iBone = iBone;
                m_aParticles[i].m_pSystem = pSystem;
                m_iNumParticles++;
                return TTRUE;
            }
        }
    }
    if (pSystem)
        pSystem->Kill();
    return TFALSE;
}

void ANTWorldEntityAnimated::StopParticleEffect(const TCHAR *a_szName)
{
    if (m_iNumParticles != 0) {
        TUINT32 uiName = TStringManager::String8Hash(a_szName);
        for (TINT i = 0; i < 5; i++) {
            if (m_aParticles[i].m_uiName == uiName) {
                m_aParticles[i].m_pSystem->Kill();
                m_aParticles[i].m_pSystem = TNULL;
                m_iNumParticles--;
            }
        }
    }
}

void ANTWorldEntityAnimated::SetOpacity(TFLOAT a_fUnk)
{
    if (m_pAnimatable)
        m_pAnimatable->GetModelRef()->SetOpacity(a_fUnk);
}

void ANTWorldEntityAnimated::PreRenderUpdate()
{
    ANTWorldEntity::PreRenderUpdate();
    if (m_pAnimatable)
        m_pAnimatable->GetModelRef()->UpdateBillboard();
}

void ANTWorldEntityAnimated::ConnectModelEvents()
{
    m_oEventListener.Disconnect();
    TRef<AModelInstance> oModel(m_pAnimatable->GetModelRef());
    m_oEventListener.Connect(&oModel->m_oEmitter8, this, ModelEventCallback, 0);
}

TClass ANTWorldEntityAnimated::ms_oClass("ANTWorldEntityAnimated", &ANTWorldEntity::ms_oClass,
                                         ANTWorldEntityAnimated::CreateTObject,
                                         ANTWorldEntityAnimated::CreateTObjectInPlace,
                                         ANTWorldEntityAnimated::InitialiseClass,
                                         ANTWorldEntityAnimated::DeinitialiseClass, 0x10000,
                                         sizeof(ANTWorldEntityAnimated), 16);

AConsoleVar ANTWorldEntityAnimated::cvShowAnims("entity_show_anims", false);
AConsoleVar ANTWorldEntityAnimated::cvRenderSkel("entity_render_skel", false);
