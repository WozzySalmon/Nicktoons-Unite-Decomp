// AParticleEmitter and AParticleEmitterType, and the template copies of the
// type's affector vector and list. No Toshi decomp has these classes; the
// functions without a known name keep their addresses' names.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleEmitterType.h"
#include "game/AParticleEmitStrategy.h"
#include "game/AParticleAffector.h"
#include "toshi/TSkeleton.h"
#include "toshi/TMemory.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMath.h"
#include "game/ARandom.h"
#include "game/AParticleSystemGeneric.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TManagedModel.h"
#include "toshi/TModel.h"
#include "game/AModelManager.h"
#include "game/AModel.h"
#include "game/AParticleQuadBatch.h"
#include "game/AParticleSystemBase.h"
#include "toshi/TRenderInterface.h"

// Pooled strings (a TPString8Initialiser table fills them in).
extern TPString8 g_strClassName __asm__("g_strClassName");
extern TPString8 g_strMaterialName __asm__("g_strMaterialName");
extern TPString8 g_strModel __asm__("g_strModel");
extern TPString8 g_strCanBeCulled __asm__("g_strCanBeCulled");
extern TPString8 g_strEmitStartTime __asm__("g_strEmitStartTime");
extern TPString8 g_strEmitEndTime __asm__("g_strEmitEndTime");
extern TPString8 g_strEmitRate __asm__("g_strEmitRate");
extern TPString8 g_strEmitStrategy __asm__("g_strEmitStrategy");
extern TPString8 g_strAnimateUVs __asm__("g_strAnimateUVs");
extern TPString8 g_strLoopUVs __asm__("g_strLoopUVs");
extern TPString8 g_strUVFramesPerSecond __asm__("g_strUVFramesPerSecond");
extern TPString8 g_strNumToPreEmit __asm__("g_strNumToPreEmit");
extern TPString8 g_strParticleLifeTime __asm__("g_strParticleLifeTime");
extern TPString8 g_strParticleInitSpeed __asm__("g_strParticleInitSpeed");
extern TPString8 g_strParticleInitAngle __asm__("g_strParticleInitAngle");
extern TPString8 g_strParticleInitAngularSpeed __asm__("g_strParticleInitAngularSpeed");
extern TPString8 g_strParticleInitColour __asm__("g_strParticleInitColour");
extern TPString8 g_strParticleSize __asm__("g_strParticleSize");
extern TPString8 g_strAffector __asm__("g_strAffector");
extern TPString8 g_strUV __asm__("g_strUV");
extern TPString8 g_strSyncToEmitterPos __asm__("g_strSyncToEmitterPos");
extern TPString8 g_strMaxEmitCount __asm__("g_strMaxEmitCount");
extern TPString8 g_strBillboard __asm__("g_strBillboard");
extern TPString8 g_strDisableAmbientEffect __asm__("g_strDisableAmbientEffect");
extern TPString8 g_strAxis __asm__("g_strAxis");

// The shortest particle life (a frame at 30 frames a second); the variable
// is in another unit's .sdata.
extern TFLOAT g_fMinParticleLifeTime __asm__("g_fMinParticleLifeTime");

// The scales of the initial colour's red, green, blue and alpha (all 1.0f;
// defined at the end of the file so they are loaded from .sdata2).
extern const TFLOAT g_fParticleColourScaleR;
extern const TFLOAT g_fParticleColourScaleG;
extern const TFLOAT g_fParticleColourScaleB;
extern const TFLOAT g_fParticleColourScaleA;
// 2 pi (in another unit's .sdata2).
extern const TFLOAT g_fTwoPi;

TDEFINE_CLASS_NORUNTIME(AParticleEmitter, TObject, 0x10000, 1);
TDEFINE_CLASS(AParticleEmitterType, TObject, 0x10000, 16);

AParticleEmitterType::AParticleEmitterType()
    : m_iMaterial(0), m_iNumToPreEmit(0), m_pEmitStrategy(TNULL), m_iMaxEmitCount(-1), m_fFramesPerSecond(30.0f)
{
    // This order gives the original's store order (found by trying every
    // order).
    m_uiFlags = 1;
    m_pModel = TNULL;
    m_pSkeleton = TNULL;
    m_uiStartColour = 0xFFFFFFFF;
    m_uiEndColour = 0xFFFFFFFF;
    m_uiBaseStartColour = 0xFFFFFFFF;
    m_uiBaseEndColour = 0xFFFFFFFF;
    m_oAffectors.Clear();
}

AParticleEmitterType::~AParticleEmitterType()
{
    while (!m_oAffectors.IsEmpty()) {
        AParticleAffector *pAffector = m_oAffectors.Back();
        m_oAffectors.PopBack();
        if (pAffector)
            delete pAffector;
    }

    while (!m_oFrames.IsEmpty()) {
        ATextureFrame *pEntry = m_oFrames.PopBack();
        if (pEntry)
            TFree(pEntry);
    }

    if (m_pEmitStrategy)
        delete m_pEmitStrategy;

    if (m_pSkeleton)
        m_pSkeleton->Delete();
}

void AParticleEmitterType::Create(const PProperties *a_pProperties)
{
    TPString8 strClassName;
    a_pProperties->GetRequiredPropertyValue(strClassName, g_strClassName);
    m_pEmitterClass = TClass::Find(strClassName.GetString(), &AParticleEmitter::ms_oClass);

    TPString8 strMaterialName;
    if (a_pProperties->GetOptionalPropertyValue(strMaterialName, g_strMaterialName))
        m_iMaterial = AParticleManager::ms_pSingleton->FindDefinition(*(const TString8 *)strMaterialName);
    else
        m_iMaterial = AParticleManager::ms_pSingleton->FindDefinition("null");

    TPString8 strModel;
    if (a_pProperties->GetOptionalPropertyValue(strModel, g_strModel)) {
        m_pModel = AModelManager::ms_pSingleton->FindModel(*(const TString8 *)strModel)->m_pModel;
        m_pSkeleton = m_pModel->GetModel()->m_pSkeleton->CreateInstance(TTRUE);
    }

    TBOOL bCanBeCulled = TTRUE;
    a_pProperties->GetOptionalPropertyBool(bCanBeCulled, g_strCanBeCulled);
    if (bCanBeCulled)
        m_uiFlags |= 1;
    else
        m_uiFlags &= ~1;

    a_pProperties->GetRequiredPropertyValue(m_fEmitStartTime, g_strEmitStartTime);
    a_pProperties->GetRequiredPropertyValue(m_fEmitEndTime, g_strEmitEndTime);

    const PPropertyValue *pEmitRate = a_pProperties->GetProperty(g_strEmitRate);
    if (pEmitRate->GetType() == PPropertyValue::TYPE_ARRAY) {
        PPropertyValueArray *pArray = pEmitRate->GetArray();
        for (TINT i = 0; i < pArray->Size(); i++)
            m_afEmitRate[i] = pArray->GetValue(i)->GetFloat();
    } else {
        TFLOAT fRate = pEmitRate->GetFloat();
        m_afEmitRate[0] = m_afEmitRate[1] = fRate;
    }

    const PPropertyValue *pStrategy = a_pProperties->GetProperty(g_strEmitStrategy);
    if (pStrategy) {
        PProperties *pStrategyProperties = pStrategy->GetProperties();
        TPString8 strStrategyClass;
        pStrategyProperties->GetRequiredPropertyValue(strStrategyClass, g_strClassName);
        AParticleEmitStrategy *pEmitStrategy = static_cast<AParticleEmitStrategy *>(
            TClass::Find(strStrategyClass.GetString(), &AParticleEmitStrategy::ms_oClass)->CreateObject());
        pEmitStrategy->LoadProperties(pStrategyProperties, this);
        m_pEmitStrategy = pEmitStrategy;
    }

    TBOOL bAnimateUVs = TFALSE;
    a_pProperties->GetOptionalPropertyBool(bAnimateUVs, g_strAnimateUVs);
    if (bAnimateUVs)
        m_uiFlags |= 2;
    else
        m_uiFlags &= ~2;

    TBOOL bLoopUVs = TFALSE;
    a_pProperties->GetOptionalPropertyBool(bLoopUVs, g_strLoopUVs);
    if (bLoopUVs)
        m_uiFlags |= 4;
    else
        m_uiFlags &= ~4;

    a_pProperties->GetOptionalPropertyValue(m_fFramesPerSecond, g_strUVFramesPerSecond);
    a_pProperties->GetOptionalPropertyValue(m_iNumToPreEmit, g_strNumToPreEmit);

    PPropertyValueArray *pLifeTime =
        a_pProperties->GetOptionalProperty(g_strParticleLifeTime, PPropertyValue::TYPE_ARRAY)->GetArray();
    for (TINT i = 0; i < pLifeTime->Size(); i++)
        m_afLifeTime[i] = pLifeTime->GetValue(i)->GetFloat();

    if (m_afLifeTime[0] != -1.0f && m_afLifeTime[0] < g_fMinParticleLifeTime)
        m_afLifeTime[0] = g_fMinParticleLifeTime;
    if (m_afLifeTime[1] != -1.0f && m_afLifeTime[1] < g_fMinParticleLifeTime)
        m_afLifeTime[1] = g_fMinParticleLifeTime;

    PPropertyValueArray *pInitSpeed =
        a_pProperties->GetOptionalProperty(g_strParticleInitSpeed, PPropertyValue::TYPE_ARRAY)->GetArray();
    for (TINT i = 0; i < pInitSpeed->Size(); i++)
        m_afInitSpeed[i] = pInitSpeed->GetValue(i)->GetFloat();

    const PPropertyValue *pInitAngle = a_pProperties->GetProperty(g_strParticleInitAngle);
    if (pInitAngle) {
        PPropertyValueArray *pArray = pInitAngle->GetArray();
        for (TINT i = 0; i < pArray->Size(); i++)
            m_afInitAngle[i] = pArray->GetValue(i)->GetFloat();
    } else {
        for (TINT i = 0; i < 6; i++)
            m_afInitAngle[i] = 0.0f;
    }

    PPropertyValueArray *pAngularSpeed =
        a_pProperties->GetOptionalProperty(g_strParticleInitAngularSpeed, PPropertyValue::TYPE_ARRAY)->GetArray();
    for (TINT i = 0; i < pAngularSpeed->Size(); i++)
        m_afInitAngularSpeed[i] = pAngularSpeed->GetValue(i)->GetFloat();

    const PPropertyValue *pColour = a_pProperties->GetProperty(g_strParticleInitColour);
    if (pColour) {
        PPropertyValueArray *pArray = pColour->GetArray();
        if (pArray) {
            if (pArray->Size() > 3) {
                TINT iR = pArray->GetValue(0)->GetInteger();
                TINT iG = pArray->GetValue(1)->GetInteger();
                TINT iB = pArray->GetValue(2)->GetInteger();
                TINT iA = pArray->GetValue(3)->GetInteger();
                iR = TINT(g_fParticleColourScaleR * TFLOAT(iR));
                iG = TINT(g_fParticleColourScaleG * TFLOAT(iG));
                iB = TINT(g_fParticleColourScaleB * TFLOAT(iB));
                iA = TINT(g_fParticleColourScaleA * TFLOAT(iA));
                TMath::Clip(iR, 0, 255);
                TMath::Clip(iG, 0, 255);
                TMath::Clip(iB, 0, 255);
                TMath::Clip(iA, 0, 255);
                m_uiBaseStartColour = (TUINT32(iR) << 24) | (TUINT32(iG) << 16) | (TUINT32(iB) << 8) | TUINT32(iA);
            } else {
                m_uiBaseStartColour = 0xFFFFFFFF;
            }

            if (pArray->Size() == 8) {
                TINT iR = pArray->GetValue(4)->GetInteger();
                TINT iG = pArray->GetValue(5)->GetInteger();
                TINT iB = pArray->GetValue(6)->GetInteger();
                TINT iA = pArray->GetValue(7)->GetInteger();
                iR = TINT(g_fParticleColourScaleR * TFLOAT(iR));
                iG = TINT(g_fParticleColourScaleG * TFLOAT(iG));
                iB = TINT(g_fParticleColourScaleB * TFLOAT(iB));
                iA = TINT(g_fParticleColourScaleA * TFLOAT(iA));
                TMath::Clip(iR, 0, 255);
                TMath::Clip(iG, 0, 255);
                TMath::Clip(iB, 0, 255);
                TMath::Clip(iA, 0, 255);
                m_uiBaseEndColour = (TUINT32(iR) << 24) | (TUINT32(iG) << 16) | (TUINT32(iB) << 8) | TUINT32(iA);
            } else {
                m_uiBaseEndColour = m_uiBaseStartColour;
            }

            m_uiStartColour = m_uiBaseStartColour;
            m_uiEndColour = m_uiBaseEndColour;
        }
    }

    PPropertyValueArray *pSize =
        a_pProperties->GetOptionalProperty(g_strParticleSize, PPropertyValue::TYPE_ARRAY)->GetArray();
    for (TINT i = 0; i < pSize->Size(); i++)
        m_afSize[i] = pSize->GetValue(i)->GetFloat();

    TQList<PProperty> &rList = const_cast<TQList<PProperty> &>(a_pProperties->m_llProperties);
    for (TQList<PProperty>::Iterator it = rList.Begin(); it != rList.End(); ++it) {
        if (it->m_oName.m_strName.GetPtr() == g_strAffector.GetPtr()) {
            PProperties *pAffectorProperties = it->m_oValue.GetProperties();
            TPString8 strAffectorClass;
            pAffectorProperties->GetRequiredPropertyValue(strAffectorClass, g_strClassName);
            AParticleAffector *pAffector = static_cast<AParticleAffector *>(
                TClass::Find(strAffectorClass.GetString(), &AParticleAffector::ms_oClass)->CreateObject());
            pAffector->Create(pAffectorProperties, this);
            m_oAffectors.PushBack(pAffector);
        } else if (it->m_oName.m_strName.GetPtr() == g_strUV.GetPtr()) {
            PPropertyValueArray *pUV = it->m_oValue.GetArray();
            ATextureFrame *pEntry = new (g_apPoolBlocks[0]) ATextureFrame;
            pEntry->m_vUV.x = pUV->GetValue(0)->GetFloat();
            pEntry->m_vUV.y = pUV->GetValue(1)->GetFloat();
            pEntry->m_fWidth = pUV->GetValue(2)->GetFloat();
            pEntry->m_fHeight = pUV->GetValue(3)->GetFloat();
            m_oFrames.PushBack(pEntry);
        }
    }

    TBOOL bSyncToEmitterPos = TFALSE;
    a_pProperties->GetOptionalPropertyBool(bSyncToEmitterPos, g_strSyncToEmitterPos);
    if (bSyncToEmitterPos)
        m_uiFlags |= 0x10;
    else
        m_uiFlags &= ~0x10;

    a_pProperties->GetOptionalPropertyValue(m_iMaxEmitCount, g_strMaxEmitCount);

    TBOOL bBillboard = TFALSE;
    a_pProperties->GetOptionalPropertyBool(bBillboard, g_strBillboard);
    if (bBillboard)
        m_uiFlags |= 8;
    else
        m_uiFlags &= ~8;

    TBOOL bDisableAmbientEffect = TFALSE;
    a_pProperties->GetOptionalPropertyBool(bDisableAmbientEffect, g_strDisableAmbientEffect);
    if (bDisableAmbientEffect)
        m_uiFlags |= 0x20;
    else
        m_uiFlags &= ~0x20;

    if (bBillboard) {
        PPropertyValueArray *pAxis = a_pProperties->GetProperty(g_strAxis)->GetArray();
        TFLOAT fX = pAxis->GetValue(0)->GetFloat();
        TFLOAT fY = pAxis->GetValue(1)->GetFloat();
        TFLOAT fZ = pAxis->GetValue(2)->GetFloat();
        m_vAxis.Set(fX, fY, fZ, 1.0f);
    }
}

static inline TUINT32 TintColour(TUINT32 a_uiColour, TFLOAT a_fR, TFLOAT a_fG, TFLOAT a_fB)
{
    TINT iR = (TINT)((TFLOAT)(TINT)(a_uiColour >> 24) * a_fR);
    TINT iG = (TINT)((TFLOAT)(TINT)((a_uiColour >> 16) & 0xFF) * a_fG);
    TINT iB = (TINT)((TFLOAT)(TINT)((a_uiColour >> 8) & 0xFF) * a_fB);
    return ((TUINT32)iR << 24) | ((TUINT32)iG << 16) | ((TUINT32)iB << 8) | (a_uiColour & 0xFF);
}

void AParticleEmitterType::TintColours(TUINT32 a_uiColour)
{
    if (HasFlags(0x20))
        return;

    TFLOAT fR = (TFLOAT)(TINT)(a_uiColour >> 24) * (1.0f / 255.0f);
    TFLOAT fG = (TFLOAT)(TINT)((a_uiColour >> 16) & 0xFF) * (1.0f / 255.0f);
    TFLOAT fB = (TFLOAT)(TINT)((a_uiColour >> 8) & 0xFF) * (1.0f / 255.0f);

    m_uiStartColour = TintColour(m_uiBaseStartColour, fR, fG, fB);
    m_uiEndColour = TintColour(m_uiBaseEndColour, fR, fG, fB);

    AffectorVector::Iterator it;
    AffectorVector::Iterator itBegin;
    AffectorVector::Iterator itEnd;
    itBegin = m_oAffectors.Begin();
    itEnd = m_oAffectors.End();
    for (it = itBegin; it != itEnd; ++it)
        it.Value()->Tint(a_uiColour);
}

AParticleEmitterData::AParticleEmitterData()
    : m_pType(TNULL), m_iUnk8(0), m_iInView(1), m_iInBox(0), m_fAge(0.0f), m_fEmitTime(0.0f), m_fEmitInterval(0.0f),
      m_iKilled(0), m_iEndTrail(0), m_iStopEmitting(1), m_iNumAlive(0), m_iNumUpdated(0), m_iNumVisible(0), m_iRenderCount(0)
{
    for (TINT i = 0; i < 2; i++)
        m_afSizeOverride[i] = -1.0f;
}

void AParticleEmitterData::Reset()
{
    m_pType = TNULL;
    m_iUnk8 = 0;
    m_iInView = 1;
    m_iInBox = 0;
    m_fAge = 0.0f;
    m_fEmitTime = 0.0f;
    m_fEmitInterval = 0.0f;
    m_iKilled = 0;
    m_iEndTrail = 0;
    m_iStopEmitting = 1;
    m_iNumAlive = 0;
    m_iNumUpdated = 0;
    m_iNumVisible = 0;
    m_iRenderCount = 0;
    for (TINT i = 0; i < 2; i++)
        m_afSizeOverride[i] = -1.0f;
}

AParticleEmitter::AParticleEmitter()
{
}

AParticleEmitter::~AParticleEmitter()
{
    while (!m_oParticleList.IsEmpty()) {
        AParticle *pParticle = m_oParticleList.RemoveHead();
        AParticleManager::ms_pSingleton->ReturnParticle(pParticle);
    }
}

// Picks the emit interval from the type's "EmitRate" range and takes the
// system's direction as the emitter's velocity.
void AParticleEmitter::InitEmission()
{
    TFLOAT fMin = m_pData->m_pType->m_afEmitRate[0];
    TFLOAT fMax = m_pData->m_pType->m_afEmitRate[1];
    if (fMin != fMax) {
        TRandom &rRandom = ARandom::GetSingleton()->m_oRandom;
        m_pData->m_fEmitInterval = 1.0f / rRandom.GetFloatBetween(fMin, fMax);
    } else {
        m_pData->m_fEmitInterval = 1.0f / fMin;
    }
    m_pData->m_vVelocity = m_pData->m_pSystem->m_vDirection;
}

// Gives every particle back to the particle manager.
void AParticleEmitter::ReturnAllParticles()
{
    while (!m_oParticleList.IsEmpty()) {
        AParticle *pParticle = m_oParticleList.RemoveHead();
        AParticleManager::ms_pSingleton->ReturnParticle(pParticle);
    }
}

// Whether the particle has outlived its life time (-1.0f: it never does).
// Not a member of AParticle: its constant would be added to AParticle's unit.
static inline TBOOL IsDead(const AParticle *a_pParticle)
{
    TBOOL bDead;
    if (a_pParticle->m_fLifeTime != -1.0f)
        bDead = a_pParticle->m_fAge >= a_pParticle->m_fLifeTime;
    else
        bDead = TFALSE;
    return bDead;
}

// Ages the particle and tells it when its life time is up; returns whether it
// is dead. Without a life time (-1.0f) it neither ages nor dies.
static inline TBOOL AgeParticle(AParticle *a_pParticle, TFLOAT a_fDeltaTime)
{
    if (a_pParticle->m_fLifeTime == -1.0f)
        return TFALSE;
    if (a_pParticle->m_fAge < a_pParticle->m_fLifeTime) {
        a_pParticle->m_fAge += a_fDeltaTime;
        if (a_pParticle->m_fAge >= a_pParticle->m_fLifeTime)
            a_pParticle->OnExpired();
    }
    return IsDead(a_pParticle);
}

// Stores the particle's new angles, as its flags allow (1: only z, 4: none).
static inline void SetParticleAngles(AParticle *a_pParticle, const TVector4 &a_rAngles)
{
    if (a_pParticle->m_uiFlags & 1)
        a_pParticle->m_vAngles.z = a_rAngles.z;
    else if (!(a_pParticle->m_uiFlags & 4))
        a_pParticle->m_vAngles = a_rAngles;
}

void AParticleEmitter::Update(TFLOAT a_fDeltaTime)
{
    TFLOAT fOldAge = m_pData->m_fAge;
    m_pData->m_fAge = fOldAge + a_fDeltaTime;

    TFLOAT fAge = m_pData->m_fAge;
    TFLOAT fEnd = m_pData->m_pType->m_fEmitEndTime;
    TFLOAT fStart = m_pData->m_pType->m_fEmitStartTime;
    TBOOL bJustEnded = TFALSE;
    if (fAge >= fEnd)
        bJustEnded = fOldAge <= fEnd;

    if (m_pData->m_iStopEmitting == 1 && fStart != -1.0f && fAge >= fStart &&
        (fEnd == -1.0f || fAge < fEnd || bJustEnded)) {
        if (bJustEnded == TTRUE) {
            if (fOldAge >= fStart)
                m_pData->m_fEmitTime += fEnd - fOldAge;
            else
                m_pData->m_fEmitTime += fEnd - fStart;
        } else {
            m_pData->m_fEmitTime += a_fDeltaTime;
        }

        if (m_pData->m_fEmitTime >= m_pData->m_fEmitInterval) {
            TINT iCount = TINT(m_pData->m_fEmitTime / m_pData->m_fEmitInterval);
            for (TINT i = 0; i < iCount; i++)
                EmitParticle(m_pData->m_fEmitTime - TFLOAT(i + 1) * m_pData->m_fEmitInterval);
            m_pData->m_fEmitTime -= TFLOAT(iCount) * m_pData->m_fEmitInterval;

            TFLOAT fMin = m_pData->m_pType->m_afEmitRate[0];
            TFLOAT fMax = m_pData->m_pType->m_afEmitRate[1];
            if (fMin != fMax) {
                TRandom &rRandom = ARandom::GetSingleton()->m_oRandom;
                m_pData->m_fEmitInterval = 1.0f / rRandom.GetFloatBetween(fMin, fMax);
            }
        }
    }

    TVector4 vAngle = TVector4::VEC_ZERO;
    TVector4 vSpin = TVector4::VEC_ZERO;
    m_pData->m_vMeanPosition = TVector4::VEC_ZERO;
    m_pData->m_iNumUpdated = 0;
    m_pData->m_iNumVisible = 0;

    TNodeList<AParticle>::Iterator it = TNULL;
    TNodeList<AParticle>::Iterator itNext = TNULL;
    for (it = m_oParticleList.Begin(); it != m_oParticleList.End(); it = itNext) {
        itNext = it;
        itNext++;
        AParticle *pParticle = it;

        if (AgeParticle(pParticle, a_fDeltaTime) == TTRUE) {
            m_oParticleList.Remove(pParticle);
            AParticleManager::ms_pSingleton->ReturnParticle(pParticle);
            continue;
        }

        m_pData->m_iNumUpdated++;

        AParticleEmitterType::AffectorVector::Iterator itAffector;
        AParticleEmitterType::AffectorVector::Iterator itBegin;
        AParticleEmitterType::AffectorVector::Iterator itEnd;
        itBegin = m_pData->m_pType->m_oAffectors.Begin();
        itEnd = m_pData->m_pType->m_oAffectors.End();
        for (itAffector = itBegin; itAffector != itEnd; ++itAffector) {
            AParticleAffector *pAffector = itAffector.Value();
            if (pAffector->m_bAffectsPrimary == TTRUE)
                pAffector->Apply(pParticle, a_fDeltaTime);
        }

        TVector4 vPosition = pParticle->m_vPosition;
        vPosition.Add(pParticle->m_vVelocity * a_fDeltaTime);
        pParticle->SetPositionRef(vPosition);
        m_pData->m_vMeanPosition.Add(vPosition);

        vAngle = pParticle->m_vAngles;
        const TVector4 &rSpin = pParticle->m_vAngularSpeed;
        vSpin = rSpin;
        if (pParticle->m_uiFlags & 1) {
            vSpin.z *= a_fDeltaTime;
            vAngle.z += vSpin.z;
            if (TMath::Abs(vAngle.z) >= g_fTwoPi)
                vAngle.z = 0.0f;
        } else {
            vSpin.x *= a_fDeltaTime;
            vSpin.y *= a_fDeltaTime;
            vSpin.z *= a_fDeltaTime;
            vAngle += vSpin;
            if (TMath::Abs(vAngle.x) >= g_fTwoPi)
                vAngle.x = 0.0f;
            if (TMath::Abs(vAngle.y) >= g_fTwoPi)
                vAngle.y = 0.0f;
            if (TMath::Abs(vAngle.z) >= g_fTwoPi)
                vAngle.z = 0.0f;
        }

        SetParticleAngles(pParticle, vAngle);

        AParticleEmitterType *pType = m_pData->m_pType;
        if ((pType->m_uiFlags & 2) && !pType->m_oFrames.IsEmpty()) {
            TINT iFrame = TMath::FloorToInt(m_pData->m_pType->m_fFramesPerSecond * pParticle->m_fAge);
            TINT iFrames = m_pData->m_pType->m_oFrames.Size();
            if (iFrame > iFrames - 1) {
                if (m_pData->m_pType->m_uiFlags & 4)
                    iFrame %= iFrames;
                else
                    iFrame = iFrames - 1;
            }
            pParticle->m_iFrame = iFrame;
        }

        if (pParticle->GetAlpha() == 0.0f || pParticle->m_fSize == 0.0f) {
            pParticle->m_uiFlags |= 2;
        } else {
            pParticle->m_uiFlags &= ~2;
            m_pData->m_iNumVisible++;
        }
    }

    m_pData->m_vMeanPosition.Divide(TFLOAT(m_pData->m_iNumUpdated));
}

TFLOAT sqrtf(TFLOAT a_fValue) __asm__("__ieee754_sqrtf");
void SplitAngle(TUINT *a_puiQuarter, TFLOAT *a_pfFraction, TFLOAT a_fAngle);
void CutCorners(TUINT a_iMode, TFLOAT a_fT, TVector2 *a_pA, TVector2 *a_pB, TVector2 *a_pC, TVector2 *a_pD);

// Slot 9: culls the emitter by the sphere around its particles, then writes
// the live particles into quad batches: colour, the UV rectangle (the type's
// UV entry m_iUnk60, or the whole texture), the corners from slot 10 and the
// rotation.
void AParticleEmitter::Render()
{
    TNodeList<AParticle>::Iterator it = TNULL;
    TFLOAT fRadius = 0.0f;
    TFLOAT fMaxSize = 0.0f;

    if (m_pData->m_pType->m_uiFlags & 1) {
        TFLOAT fMaxDistSq = 0.0f;
        for (it = m_oParticleList.Begin(); it != m_oParticleList.End(); it++) {
            AParticle *pParticle = it;
            TBOOL bDead;
            if (pParticle->m_fLifeTime != -1.0f)
                bDead = pParticle->m_fAge >= pParticle->m_fLifeTime;
            else
                bDead = TFALSE;
            if (bDead == TTRUE)
                continue;
            TVector4 vDelta = pParticle->m_vPosition - m_pData->m_vMeanPosition;
            TFLOAT fDistSq = vDelta.MagnitudeSq();
            if (fDistSq > fMaxDistSq)
                fMaxDistSq = fDistSq;
            if (pParticle->m_fSize > fMaxSize)
                fMaxSize = pParticle->m_fSize;
        }
        fMaxDistSq = fMaxSize * fMaxSize + fMaxDistSq;
        if (fMaxDistSq < 0.0f)
            fMaxDistSq = 0.0f;
        if (fMaxDistSq == 0.0f) {
            m_pData->m_iInView = 0;
        } else {
            fRadius = sqrtf(fMaxDistSq);
            if (m_pData->m_pType->m_uiFlags & 0x10) {
                TVector4 vOrigin = m_pData->m_pSystem->m_vPosition;
                m_pData->m_vMeanPosition.Add(vOrigin);
                m_pData->m_iInView = IsInView(&m_pData->m_vMeanPosition, fRadius);
            } else {
                m_pData->m_iInView = IsInView(&m_pData->m_vMeanPosition, fRadius);
            }
        }
    } else {
        m_pData->m_iInView = 1;
    }

    // DEADLOCAL: the original's frame has 64 unused bytes here, before the
    // corners; four vectors (another set of corners?) are a guess.
    TVector4 vUnused0, vUnused1, vUnused2, vUnused3;
    TVector4 vCorner1, vCorner3, vCorner0, vCorner2;
    TUINT uiQuarter;
    TFLOAT fFraction;
    TINT iCount = m_pData->m_iNumVisible;
    TINT iQuads;
    if (iCount > m_pData->m_iRenderCount)
        iCount = m_pData->m_iRenderCount;

    if (m_oParticleList.Count() == 0 || m_pData->m_iInView == 0 || iCount == 0 || m_pData->m_iNumUpdated == 0)
        return;

    TINT iDone = 0;
    TINT iDrawn = 0;
    TUINT16 uiVerticesLeft = AParticleQuadBatch::GetQuadVertices(iCount);
    it = m_oParticleList.Begin();
    do {
        TINT iVertices = ((AParticleSystemBase *)m_pData->m_pSystem->m_pOwner)->GetDataSize(1);
        AParticleQuadBatch *pBatch = GetBatch(g_pParticleView, uiVerticesLeft, iVertices, m_pData->m_pType->m_iMaterial);
        if (!pBatch) {
            iDone = 1;
            continue;
        }
        iQuads = ((pBatch->m_pMesh->m_uiMaxVertices - pBatch->m_uiNumVertices) >> 2) & 0x3FFF;
        if (iQuads == 0)
            return;
        if (iQuads + iDrawn >= iCount) {
            iQuads = iCount - iDrawn;
            iDone = 1;
        }
        TINT i = 0;
        uiVerticesLeft -= AParticleQuadBatch::GetQuadVertices(iQuads);
        while (i < iQuads && it != m_oParticleList.End()) {
            AParticle *pParticle = it;
            if (pParticle->m_fSize == 0.0f || IsDead(pParticle) == TTRUE || (pParticle->m_uiFlags & 2)) {
                it++;
                continue;
            }
            TINT iVertex = i * 4;
            TINT iVertex1 = iVertex + 1;
            TINT iVertex2 = iVertex1 + 1;
            TINT iVertex3 = iVertex2 + 1;
            TUINT32 uiColour = pParticle->m_uiColour;
            pBatch->m_pColours[iVertex] = uiColour;
            pBatch->m_pColours[iVertex1] = uiColour;
            pBatch->m_pColours[iVertex2] = uiColour;
            pBatch->m_pColours[iVertex3] = uiColour;

            ATextureFrame oUV;
            if (!m_pData->m_pType->m_oFrames.IsEmpty()) {
                TINT n = pParticle->m_iFrame;
                T2DList<ATextureFrame>::Iterator itUV = m_pData->m_pType->m_oFrames.Begin();
                for (TINT j = 0; j < n; j++)
                    ++itUV;
                ATextureFrame *pUV = itUV;
                oUV = *pUV;
            } else {
                oUV.m_vUV.Set(0.0f, 0.0f);
                oUV.m_fHeight = 1.0f;
                oUV.m_fWidth = 1.0f;
            }
            pBatch->GetUV(iVertex1).Set(oUV.m_vUV.x, oUV.m_vUV.y);
            pBatch->GetUV(iVertex3).Set(oUV.m_vUV.x + oUV.m_fWidth, oUV.m_vUV.y);
            pBatch->GetUV(iVertex).Set(oUV.m_vUV.x, oUV.m_vUV.y + oUV.m_fHeight);
            pBatch->GetUV(iVertex2).Set(oUV.m_vUV.x + oUV.m_fWidth, oUV.m_vUV.y + oUV.m_fHeight);

            TFLOAT fAngle = pParticle->GetAngles().z;
            SplitAngle(&uiQuarter, &fFraction, fAngle);
            if (GetParticleCorners(pParticle, (void *)uiQuarter, vCorner0, vCorner1, vCorner2, vCorner3, fFraction) == 1)
                CutCorners(uiQuarter, fFraction, &pBatch->GetUV(iVertex), &pBatch->GetUV(iVertex1),
                            &pBatch->GetUV(iVertex2), &pBatch->GetUV(iVertex3));
            pBatch->m_pPositions[iVertex].Set(vCorner1.x, vCorner1.y, vCorner1.z);
            pBatch->m_pPositions[iVertex1].Set(vCorner0.x, vCorner0.y, vCorner0.z);
            pBatch->m_pPositions[iVertex2].Set(vCorner3.x, vCorner3.y, vCorner3.z);
            pBatch->m_pPositions[iVertex3].Set(vCorner2.x, vCorner2.y, vCorner2.z);
            i++;
            iDrawn++;
            it++;
        }
        if (it == m_oParticleList.End())
            iDone = 1;
        pBatch->Advance(AParticleQuadBatch::GetQuadVertices(i), pBatch->WriteQuadIndices(i));
    } while (!iDone);
}

// Was the emitter's sphere test: the sphere is built and the current render
// context fetched, but the test itself is gone and every emitter is drawn.
TINT AParticleEmitter::IsInView(const TVector4 *a_pCentre, TFLOAT a_fRadius)
{
    TSphere oSphere(a_pCentre->AsVector3(), a_fRadius);
    TRenderInterface::ms_pSingleton->GetCurrentContext();
    return 1;
}

TBOOL AParticleEmitter::IsFinished()
{
    if (m_pData->m_iKilled == 1 || (m_pData->m_iEndTrail == 1 && m_pData->m_iNumUpdated == 0))
        return TTRUE;

    if (m_pData->m_pType->m_fEmitEndTime != -1.0f && m_pData->m_iNumUpdated == 0 &&
        m_pData->m_fAge > m_pData->m_pType->m_fEmitEndTime)
        return TTRUE;

    return TFALSE;
}

void AParticleEmitter::Restart(AParticleSystemCreateData *a_pData)
{
    m_pData->m_fAge = 0.0f;
    m_pData->m_iInBox = 0;

    while (!m_oParticleList.IsEmpty()) {
        AParticle *pParticle = m_oParticleList.RemoveHead();
        AParticleManager::ms_pSingleton->ReturnParticle(pParticle);
    }

    m_pData->m_iNumUpdated = 0;
    m_pData->m_iNumVisible = 0;
    m_pData->m_iRenderCount = 0;
    m_pData->m_iKilled = 0;
    m_pData->m_iEndTrail = 0;
    m_pData->m_iStopEmitting = 1;
    m_pData->m_vVelocity = a_pData->m_vDirection;
    for (TINT i = 0; i < 2; i++)
        m_pData->m_afSizeOverride[i] = -1.0f;
    m_pData->m_iNumAlive = 0;
}

AParticle *AParticleEmitter::EmitOne()
{
    return EmitParticle(0.0f);
}

void AParticleEmitter::EmitCount(TINT a_iCount)
{
    if (a_iCount) {
        for (TINT i = 0; i < a_iCount; i++)
            EmitParticle(0.0f);
    }
}

TBOOL AParticleEmitter::GetNumParticles()
{
    return m_pData->m_iNumUpdated;
}

void AParticleEmitter::SetRenderCount(TINT a_iValue)
{
    m_pData->m_iRenderCount = a_iValue;
}

TINT AParticleEmitter::GetCount()
{
    return m_pData->m_iNumVisible;
}

// Unread constants of functions the linker removed (see the .rodata pool).
static TSTRIPPED TFLOAT AParticleEmitter_StrippedConstant1() { return 1.0f; }

AParticle *AParticleEmitter::NewParticle()
{
    AParticle *pParticle = AParticleManager::ms_pSingleton->TakeParticle();
    if (!pParticle)
        return TNULL;

    pParticle->m_fAge = 0.0f;
    pParticle->m_vVelocity = TVector4::VEC_ZERO;
    pParticle->m_vPosition = TVector4::VEC_ZERO;
    pParticle->m_fUnk78 = 0.0f;
    pParticle->m_fUnk74 = 0.0f;
    pParticle->m_fUnk70 = 0.0f;
    pParticle->m_fUnk6C = 0.0f;
    pParticle->m_vAngles = TVector4::VEC_ZERO;
    pParticle->m_iFrame = 0;
    pParticle->m_vAngularSpeed = TVector4::VEC_ZERO;
    pParticle->m_uiColour = 0xFFFFFFFF;
    pParticle->m_uiFlags = 0;
    pParticle->m_iUnk6C = 0;
    pParticle->m_pEmitter = this;
    m_oParticleList.InsertTail(pParticle);
    return pParticle;
}

static TSTRIPPED TFLOAT AParticleEmitter_StrippedConstants(TBOOL a_bUnk) { return a_bUnk ? -1.0f : 0.0f; }

TBOOL AParticleEmitter::CanEmit()
{
    TINT iMax = m_pData->m_pType->m_iMaxEmitCount;
    if (iMax > 0 && m_pData->m_iNumAlive >= iMax) {
        m_pData->m_iEndTrail = 1;
        return TFALSE;
    }

    m_pData->m_iNumAlive++;
    return TTRUE;
}

// Turns the matrix of each particle that has one (AParticle::m_pUnk6C) to
// face the camera.
void AParticleEmitter::FaceCamera()
{
    TNodeList<AParticle>::Iterator it = TNULL;
    TVector4 vDown = ACameraManager::ms_pSingleton->GetCurrentCamera()->GetMatrix().AsBasisVector4(BASISVECTOR_UP);
    vDown.x = -vDown.x;
    vDown.y = -vDown.y;
    vDown.z = -vDown.z;
    vDown.w = 1.0f;

    for (it = m_oParticleList.Begin(); it != m_oParticleList.End(); it++) {
        TMatrix44 *pMatrix = it->m_pMatrix;
        if (pMatrix == TNULL)
            continue;

        // DEADLOCAL: 16 bytes of the original's frame that no instruction
        // touches; the function matches only with an unused local here. Its
        // type and name are guesses.
        TVector4 vUnused;
        TVector4 vDirection;
        vDirection = it->m_vVelocity;
        vDirection.Normalise();
        TVector4 vToCamera;
        vToCamera = ACameraManager::ms_pSingleton->GetCurrentCamera()->GetMatrix().GetTranslation() - it->m_vPosition;
        vToCamera.Normalise();

        if (TMath::Abs(vDirection.DotProduct3(vToCamera)) > 0.99f) {
            TVector4 vRight;
            ACameraManager::ms_pSingleton->GetCurrentCamera()->GetMatrix().GetBasisVector4(BASISVECTOR_RIGHT, vRight);
            vRight.w = 1.0f;
            pMatrix->LookAtDirection(vToCamera, vRight);
        } else {
            pMatrix->LookAtDirection(vDirection, vToCamera);
        }

        // Swaps the up and forward rows (through the getter and setter: the
        // copies into the locals are all r1-based).
        pMatrix->GetBasisVector4(BASISVECTOR_UP, vToCamera);
        pMatrix->GetBasisVector4(BASISVECTOR_FORWARD, vDirection);
        pMatrix->SetBasisVector4(BASISVECTOR_UP, vDirection);
        pMatrix->SetBasisVector4(BASISVECTOR_FORWARD, vToCamera);
    }
}

const TFLOAT g_fParticleColourScaleR = 1.0f;
const TFLOAT g_fParticleColourScaleG = 1.0f;
const TFLOAT g_fParticleColourScaleB = 1.0f;
const TFLOAT g_fParticleColourScaleA = 1.0f;
