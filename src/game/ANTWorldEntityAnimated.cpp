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
#include "game/TUnk7F022F6C.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F2A7624.h"
#include "toshi/TMatrix44.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"

// The model instance's world position (fn_7F05BF24; AModelInstance.h
// declares it without the output vector).
extern void Unk7F05BF24(AModelInstance *a_pModel, TVector4 &a_rOut) __asm__("fn_7F05BF24");

// The default parameters of a named animation (game/TUnk7F022F6C.h).
extern TUnk7F023748 lbl_800E8B40;
// The animation played when a sequence animation ends ("idle", pooled).
extern TPString8 lbl_801970A8 __asm__("lbl_801970A8");
extern const TFLOAT g_fPi __asm__("lbl_801984C8");
extern const TFLOAT g_fHalfPi __asm__("lbl_801984CC");

TClass *ANTWorldEntityAnimated::GetClass() const { return &ms_oClass; }
TObject *ANTWorldEntityAnimated::CreateTObject() { return new ANTWorldEntityAnimated(); }
TObject *ANTWorldEntityAnimated::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ANTWorldEntityAnimated(); }
void ANTWorldEntityAnimated::InitialiseClass() {}
void ANTWorldEntityAnimated::DeinitialiseClass() {}

ANTWorldEntityAnimated::ANTWorldEntityAnimated(const TPString8 &a_rName)
    : m_pAnimD0(TNULL), m_pUnkE8(TNULL), m_iUnkF4(0), m_iNumAttachments(0), m_iNumParticles(0)
{
    TUnk7F02132C *pTable = TUnk7F02132C::ms_pSingleton;
    void *pFound = pTable->Unk7F021938(&a_rName);
    if (pFound == TNULL) {
        m_pAnimD0 = pTable->Unk7F021524(a_rName.GetString(), (TINT)this, 0);
        if (m_pAnimD0) {
            TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
            m_oListenerD4.Connect(&oModel->m_oEmitter8, this, Unk7F084F6C, 0);
        }
    } else {
        m_pAnimD0 = pTable->Unk7F02149C(pFound, (TINT)this, 0);
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        m_oListenerD4.Connect(&oModel->m_oEmitter8, this, Unk7F084F6C, 0);
    }
    m_pUnkF8 = new TUnk7F022F6C(&lbl_80197624);
    for (TINT i = 0; i < 2; i++) {
        m_aAttachments[i].m_iBone = -1;
        m_aAttachments[i].m_pEntity = TNULL;
    }
    for (TINT j = 0; j < 5; j++) {
        m_aParticles[j].m_iBone = -1;
        m_aParticles[j].m_pSystem = TNULL;
    }
    m_pUnkE8 = new TUnk7F022F6C(&lbl_80197624);
}

ANTWorldEntityAnimated::ANTWorldEntityAnimated()
    : m_pAnimD0(TNULL), m_pUnkE8(TNULL), m_iUnkF0(0), m_iUnkF4(0), m_iNumAttachments(0), m_iNumParticles(0)
{
    m_pUnkF8 = new TUnk7F022F6C(&lbl_80197624);
    for (TINT i = 0; i < 2; i++) {
        m_aAttachments[i].m_iBone = -1;
        m_aAttachments[i].m_pEntity = TNULL;
    }
    for (TINT j = 0; j < 5; j++) {
        m_aParticles[j].m_iBone = -1;
        m_aParticles[j].m_pSystem = TNULL;
    }
    m_pUnkE8 = new TUnk7F022F6C(&lbl_80197624);
}

ANTWorldEntityAnimated::~ANTWorldEntityAnimated()
{
    if (m_pAnimD0) {
        m_pAnimD0->m_oUnk18.GetNamedAnimationSet()->Unk7F023B6C(m_pUnkF8);
        if (m_pUnkE8)
            m_pAnimD0->m_oUnk18.GetNamedAnimationSet()->Unk7F023B6C(m_pUnkE8);
        m_oListenerD4.Disconnect();
        TUnk7F02132C::ms_pSingleton->Unk7F0218E8(m_pAnimD0);
    }
    if (m_pUnkF8)
        delete m_pUnkF8;
    if (m_pUnkE8)
        delete m_pUnkE8;
    m_pUnkE8 = TNULL;
}

void ANTWorldEntityAnimated::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    ANTWorldEntity::Unk7F082B5C(a_fDeltaTime);
}

TINT ANTWorldEntityAnimated::Unk7F084614()
{
    if (m_pAnimD0)
        return m_pAnimD0->GetModelInstance()->m_uiUnk14 & 1;
    return 0;
}

void ANTWorldEntityAnimated::Unk7F08461C(TINT a_iUnk)
{
    if (m_pAnimD0)
        m_pAnimD0->Unk7F021188(a_iUnk);
}

TBOOL ANTWorldEntityAnimated::Unk7F084EF4(void *a_pOwner, void *a_pData)
{
    switch (*(TINT *)a_pData) {
    case 0:
        Unk7F082814(TTRUE);
        break;
    case 1:
        Unk7F082814(TFALSE);
        break;
    }
    return TTRUE;
}

TBOOL ANTWorldEntityAnimated::Unk7F084F6C(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return ((ANTWorldEntityAnimated *)a_pCaller)->Unk7F084EF4(a_pOwner, a_pData);
}

void ANTWorldEntityAnimated::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    ANTWorldEntity::Unk7F083FF4(a_rcTransform);
    if (m_pAnimD0)
        m_pAnimD0->GetModelRef()->Unk7F05BBDC(Unk7F083F24());
}

void ANTWorldEntityAnimated::Unk7F084118(const TVector4 &a_rcPosition)
{
    ANTWorldEntity::Unk7F084118(a_rcPosition);
    if (m_pAnimD0)
        m_pAnimD0->GetModelRef()->Unk7F05BBDC(Unk7F083F24());
}

void ANTWorldEntityAnimated::Unk7F085164(const TVector4 &a_rcDirection)
{
    ANTWorldEntity::Unk7F0840B4(a_rcDirection, TVector4::VEC_NEGY);
    if (m_pAnimD0)
        m_pAnimD0->GetModelRef()->Unk7F05BF78(a_rcDirection);
}

void ANTWorldEntityAnimated::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    TPString8 strModel;
    if (a_pProperties->Unk7F069F8C(strModel, "Model") && ((const TString8 *)strModel)->Length() > 0 && m_pAnimD0 == TNULL) {
        TUnk7F02132C *pTable = TUnk7F02132C::ms_pSingleton;
        void *pFound = pTable->Unk7F021938(&strModel);
        if (pFound == TNULL) {
            m_pAnimD0 = pTable->Unk7F021524(strModel.GetString(), (TINT)this, 0);
            if (m_pAnimD0) {
                TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
                m_oListenerD4.Connect(&oModel->m_oEmitter8, this, Unk7F084F6C, 0);
            }
        } else {
            m_pAnimD0 = pTable->Unk7F02149C(pFound, (TINT)this, 0);
            TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
            m_oListenerD4.Connect(&oModel->m_oEmitter8, this, Unk7F084F6C, 0);
        }
        Unk7F08461C(1);
    }
    if (a_pProperties->Unk7F069F8C(m_strUnkEC, "Animation") && ((const TString8 *)m_strUnkEC)->Length() != 0) {
        ANamedAnimationSet *pSet = m_pAnimD0->m_oUnk18.GetNamedAnimationSet();
        pSet->Unk7F023B6C(m_pUnkE8);
        TUnk7F023748 oParams;
        oParams.m_iUnk10 = 1;
        a_pProperties->Unk7F069C10(oParams.m_oVec.w, "Speed");
        if (!(oParams.m_oVec.w >= 0.0f))
            oParams.m_oVec.w = 1.0f;
        if (m_pUnkE8->Unk7F02322C(&m_strUnkEC, m_pAnimD0->GetModelRef()->Unk7F05BBAC(), oParams)) {
            pSet->Unk7F023B34(m_pUnkE8);
            TUnk7F02132C::ms_pSingleton->Unk7F0215AC(m_pAnimD0);
            m_pAnimD0->PlayAnimation(m_strUnkEC);
        }
    }
    ANTWorldEntity::Unk7F0828CC(a_pProperties);
}

void ANTWorldEntityAnimated::Unk7F084654()
{
    if (m_pAnimD0)
        TUnk7F02132C::ms_pSingleton->Unk7F0215AC(m_pAnimD0);
}

// The sphere's centre moved by the model's translation (w 1.0f). Through
// the reference, &vCentre is computed where the original has it.
static inline TVector4 &TranslateCentre(TVector4 &rCentre, const TVector3 &rcOrigin, const TVector3 &rcTranslation)
{
    rCentre.x = rcOrigin.x + rcTranslation.x;
    rCentre.y = rcOrigin.y + rcTranslation.y;
    rCentre.z = rcOrigin.z + rcTranslation.z;
    rCentre.w = 1.0f;
    return rCentre;
}

void ANTWorldEntityAnimated::Unk7F083414(void *a_pPlanes, TINT a_iCount)
{
    if (m_pAnimD0 == TNULL) {
        ANTWorldEntity::Unk7F083414(a_pPlanes, a_iCount);
        return;
    }
    TVector4 vCentre;
    AModelInstance *pModel = m_pAnimD0->GetModelRef();
    Unk7F05BF24(pModel, vCentre);
    TBOOL bVisible = TTRUE;
    TUnk7F2A7624 *pTransform = pModel->m_pUnk04;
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
        SetUnkCC(0);
    else if (!(TVector4::DistanceSq(TUnk7F01FCE8::ms_pSingleton->GetUnk4()->GetMatrix().GetTranslation(), vCentre) >= 2500.0f))
        SetUnkCC(1);
    else
        SetUnkCC(2);

    pModel->Unk7F05C0D0(bVisible);
    TUINT32 uiShown = 0;
    if (pModel->m_uiUnk14 & 1)
        uiShown = (pModel->m_uiUnk14 >> 1) & 1;
    pModel->m_pUnk04->m_uiFlags70 = (pModel->m_pUnk04->m_uiFlags70 & ~1) | uiShown;

    if (bVisible)
        m_ucUnkB8 |= 0x10;
    else
        m_ucUnkB8 &= ~0x10;

    if (Unk7F084614()) {
        if (m_ucUnkB8 & 0x10)
            Unk7F083C50();
        else
            Unk7F084708();
    }
}

TBOOL ANTWorldEntityAnimated::Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3)
{
    for (TINT i = 0; i < 2; i++) {
        m_aAttachments[i].m_pEntity = TNULL;
        m_aAttachments[i].m_iBone = -1;
    }
    m_iNumAttachments = 0;
    for (TINT j = 0; j < 5; j++) {
        if (m_aParticles[j].m_pSystem)
            m_aParticles[j].m_pSystem->Unk7F22CF78();
        m_aParticles[j].m_pSystem = TNULL;
        m_aParticles[j].m_iBone = -1;
    }
    m_iNumParticles = 0;
    return ANTWorldEntity::Unk6(a_iUnk1, a_pUnk2, a_iUnk3);
}

TBOOL ANTWorldEntityAnimated::Unk5(TINT a_iEvent, void *a_pEvent)
{
    if (!Unk8())
        return TFALSE;

    switch (a_iEvent) {
    case 4: {
        const ASSeq::AnimationInstruction *pAnim = (const ASSeq::AnimationInstruction *)a_pEvent;
        TPString8 strName = TPString8::Create(TUnk80196050::GetTPString8Pool(), pAnim->m_szName);
        ANamedAnimationSet *pSet = m_pAnimD0->m_oUnk18.GetNamedAnimationSet();
        TBOOL bFound = TFALSE;
        TINT iCount = pSet->Unk7F024040();
        for (TINT i = 0; i < iCount; i++) {
            if (pSet->Unk7F0240C8(i)->m_oName == strName)
                bFound = TTRUE;
        }
        if (!bFound) {
            pSet->Unk7F023B6C(m_pUnkF8);
            m_pUnkF8->Unk7F02322C(&strName, m_pAnimD0->GetModelRef()->Unk7F05BBAC(), lbl_800E8B40);
            m_pUnkF8->m_iUnk14 = pAnim->m_iLoops == -1;
            pSet->Unk7F023B34(m_pUnkF8);
        }
        m_pAnimD0->KillAllAnimations();
        if (m_pAnimD0->PlayAnimation(strName)) {
            m_iUnkF4 = pAnim->m_iLoops;
            m_iUnkF0 = pAnim->m_iLoops == -1;
            m_iUnk30 = 3;
            Unk7F084810(4, -1.0f);
        }
        break;
    }
    case 10: {
        const ASSeq::CommandInstruction *pCommand = (const ASSeq::CommandInstruction *)a_pEvent;
        if (TStringManager::String8CompareNoCase(pCommand->m_szCommand, "particleStart") == 0) {
            Unk7F086538(pCommand->m_szArg1, pCommand->m_szArg2);
        } else if (TStringManager::String8CompareNoCase(pCommand->m_szCommand, "particleStop") == 0) {
            Unk7F0867E8(pCommand->m_szArg1);
        } else if (TStringManager::String8CompareNoCase(pCommand->m_szCommand, "Hide") == 0) {
            Unk7F08461C(0);
        } else if (TStringManager::String8CompareNoCase(pCommand->m_szCommand, "show") == 0) {
            Unk7F08461C(1);
        } else if (TStringManager::String8CompareNoCase(pCommand->m_szCommand, "attachToParentNode") == 0) {
            ANTWorldEntityAnimated *pParent = static_cast<ANTWorldEntityAnimated *>(
                ANTEntityManager::ms_pSingleton->Unk7F081798(TString8(pCommand->m_szArg1)));
            if (pParent)
                pParent->Unk7F0860B8(pCommand->m_szArg2, this);
        }
        break;
    }
    default:
        return ANTWorldEntity::Unk5(a_iEvent, a_pEvent);
    }
    return TTRUE;
}

TBOOL ANTWorldEntityAnimated::Unk7(TINT a_iMode, void *a_pInstance, TFLOAT a_fUnk)
{
    if (m_iUnk30 == 3)
        return Unk7F085EEC(a_pInstance);
    return ANTWorldEntity::Unk7(a_iMode, a_pInstance, a_fUnk);
}

TBOOL ANTWorldEntityAnimated::Unk7F085EEC(void *a_pEvent)
{
    const ASSeq::AnimationInstruction *pAnim = (const ASSeq::AnimationInstruction *)a_pEvent;
    TBOOL bDone = TFALSE;
    TPString8 strName = TPString8::Create(TUnk80196050::GetTPString8Pool(), pAnim->m_szName);
    if (m_pAnimD0->Unk7F020E64(strName)) {
        TUnk7F02496C *pRef = m_pAnimD0->m_oUnk18.FindAnimationRef(strName);
        TFLOAT fEnd = pRef->Unk7F024674();
        if (!(pRef->Unk7F02470C() <= fEnd - 0.1f)) {
            if (m_iUnkF4 > 0) {
                if (--m_iUnkF4 > 0) {
                    pRef->Unk7F024680(0.0f);
                } else {
                    if (!m_pAnimD0->PlayAnimation(lbl_801970A8))
                        m_pAnimD0->PlayAnimation(TPString8::Create(TUnk80196050::GetTPString8Pool(), "idle"));
                    bDone = TTRUE;
                }
            } else {
                if (m_iUnkF0 == 0) {
                    m_pAnimD0->Unk7F020DF4(pRef->m_pNamedAnimation->m_oName);
                    if (!m_pAnimD0->PlayAnimation(lbl_801970A8))
                        m_pAnimD0->PlayAnimation(TPString8::Create(TUnk80196050::GetTPString8Pool(), "idle"));
                }
                bDone = TTRUE;
            }
        }
    } else {
        bDone = TTRUE;
    }
    if (bDone)
        m_iUnk30 = 0;
    return bDone;
}

TBOOL ANTWorldEntityAnimated::Unk7F0860B8(const TCHAR *a_szBone, ANTWorldEntity *a_pEntity)
{
    TINT iBone = m_pAnimD0->GetModelRef()->Unk7F05C1C0(TString8(a_szBone));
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

void ANTWorldEntityAnimated::Unk7F23A160(ANTWorldEntity *a_pEntity)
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

void ANTWorldEntityAnimated::Unk7F086264()
{
    if (m_iNumAttachments > 0) {
        for (TINT i = 0; i < 2; i++) {
            if (m_aAttachments[i].m_pEntity) {
                TMatrix44 mBone;
                m_pAnimD0->GetModelRef()->Unk7F05C25C(m_aAttachments[i].m_iBone, mBone);
                mBone.Unk7F293218(-g_fHalfPi);
                mBone.Unk7F2932B8(g_fPi);
                m_aAttachments[i].m_pEntity->Unk7F083FF4(mBone);
            }
        }
    }
    if (m_iNumParticles > 0) {
        for (TINT j = 0; j < 5; j++) {
            if (m_aParticles[j].m_pSystem) {
                TMatrix44 mBone;
                m_pAnimD0->GetModelRef()->Unk7F05C25C(m_aParticles[j].m_iBone, mBone);
                TVector4 vPosition = mBone.GetTranslation();
                TVector4 vDirection = mBone.AsBasisVector4(BASISVECTOR_UP);
                m_aParticles[j].m_pSystem->SetPosition(vPosition);
                m_aParticles[j].m_pSystem->SetDirection(vDirection);
            }
        }
    }
}

void ANTWorldEntityAnimated::Unk7F084708()
{
    Unk7F086264();
}

TBOOL ANTWorldEntityAnimated::Unk7F086538(const TCHAR *a_szName, const TCHAR *a_szBone)
{
    if (m_iNumParticles > 4)
        return TFALSE;
    AModelInstance *pModel = m_pAnimD0->GetModelRef();
    TINT iBone = pModel->Unk7F05BBC0()->GetBoneID(a_szBone);
    TVector4 vPosition;
    TVector4 vDirection;
    if (iBone == -1) {
        vPosition = m_vTranslation;
        TMatrix44 mTransform = Unk7F083F24();
        vDirection = mTransform.AsBasisVector3(BASISVECTOR_UP);
    } else {
        TMatrix44 mBone;
        pModel->Unk7F05C25C(iBone, mBone);
        mBone.GetTranslation(vPosition);
        mBone.GetBasisVector4(BASISVECTOR_UP, vDirection);
    }
    TPString8 strName = TPString8::Create(TUnk80196050::GetTPString8Pool(), a_szName);
    AParticleSystemGeneric *pSystem = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(strName, vPosition, vDirection, TTRUE);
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
        pSystem->Unk7F22CF78();
    return TFALSE;
}

void ANTWorldEntityAnimated::Unk7F0867E8(const TCHAR *a_szName)
{
    if (m_iNumParticles != 0) {
        TUINT32 uiName = TStringManager::String8Hash(a_szName);
        for (TINT i = 0; i < 5; i++) {
            if (m_aParticles[i].m_uiName == uiName) {
                m_aParticles[i].m_pSystem->Unk7F22CF78();
                m_aParticles[i].m_pSystem = TNULL;
                m_iNumParticles--;
            }
        }
    }
}

void ANTWorldEntityAnimated::Unk7F084620(TFLOAT a_fUnk)
{
    if (m_pAnimD0)
        m_pAnimD0->GetModelRef()->Unk7F05C5A0(a_fUnk);
}

void ANTWorldEntityAnimated::Unk7F083C50()
{
    ANTWorldEntity::Unk7F083C50();
    if (m_pAnimD0)
        m_pAnimD0->GetModelRef()->Unk7F05D8B4();
}

void ANTWorldEntityAnimated::Unk7F086A10()
{
    m_oListenerD4.Disconnect();
    TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
    m_oListenerD4.Connect(&oModel->m_oEmitter8, this, Unk7F084F6C, 0);
}

TClass ANTWorldEntityAnimated::ms_oClass("ANTWorldEntityAnimated", &ANTWorldEntity::ms_oClass,
                                         ANTWorldEntityAnimated::CreateTObject,
                                         ANTWorldEntityAnimated::CreateTObjectInPlace,
                                         ANTWorldEntityAnimated::InitialiseClass,
                                         ANTWorldEntityAnimated::DeinitialiseClass, 0x10000,
                                         sizeof(ANTWorldEntityAnimated), 16);

AConsoleVar ANTWorldEntityAnimated::cvShowAnims("entity_show_anims", false);
AConsoleVar ANTWorldEntityAnimated::cvRenderSkel("entity_render_skel", false);
