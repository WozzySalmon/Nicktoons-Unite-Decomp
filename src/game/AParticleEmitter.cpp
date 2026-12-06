// AParticleEmitter and AParticleEmitterType, and the template copies of the
// type's affector vector and list. No Toshi decomp has these classes; the
// functions without a known name keep their addresses' names.
#include <new>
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
#include "game/TUnk7F05EF50.h"
#include "game/TUnk7F05ABDC.h"

// Pooled strings (a TPString8Initialiser table fills them in).
extern TPString8 g_strClassName __asm__("lbl_80196BF4");
extern TPString8 g_strMaterialName __asm__("lbl_80196CCC");
extern TPString8 g_strModel __asm__("lbl_80196CF4");
extern TPString8 g_strCanBeCulled __asm__("lbl_80196BE8");
extern TPString8 g_strEmitStartTime __asm__("lbl_80196C3C");
extern TPString8 g_strEmitEndTime __asm__("lbl_80196C30");
extern TPString8 g_strEmitRate __asm__("lbl_80196C38");
extern TPString8 g_strEmitStrategy __asm__("lbl_80196C40");
extern TPString8 g_strAnimateUVs __asm__("lbl_80196BB4");
extern TPString8 g_strLoopUVs __asm__("lbl_80196CC4");
extern TPString8 g_strUVFramesPerSecond __asm__("lbl_80196DE0");
extern TPString8 g_strNumToPreEmit __asm__("lbl_80196D0C");
extern TPString8 g_strParticleLifeTime __asm__("lbl_80196D2C");
extern TPString8 g_strParticleInitSpeed __asm__("lbl_80196D28");
extern TPString8 g_strParticleInitAngle __asm__("lbl_80196D1C");
extern TPString8 g_strParticleInitAngularSpeed __asm__("lbl_80196D20");
extern TPString8 g_strParticleInitColour __asm__("lbl_80196D24");
extern TPString8 g_strParticleSize __asm__("lbl_80196D34");
extern TPString8 g_strAffector __asm__("lbl_80196B98");
extern TPString8 g_strUV __asm__("lbl_80196DDC");
extern TPString8 g_strSyncToEmitterPos __asm__("lbl_80196DA0");
extern TPString8 g_strMaxEmitCount __asm__("lbl_80196CDC");
extern TPString8 g_strBillboard __asm__("lbl_80196BC4");
extern TPString8 g_strDisableAmbientEffect __asm__("lbl_80196C20");
extern TPString8 g_strAxis __asm__("lbl_80196BBC");

// The shortest particle life (a frame at 30 frames a second); the variable
// is in another unit's .sdata.
extern TFLOAT g_fMinParticleLifeTime __asm__("lbl_80195EF0");

// The scales of the initial colour's red, green, blue and alpha (all 1.0f;
// defined at the end of the file so they are loaded from .sdata2).
extern const TFLOAT lbl_801984AC;
extern const TFLOAT lbl_801984B0;
extern const TFLOAT lbl_801984B4;
extern const TFLOAT lbl_801984B8;
// 2 pi (in another unit's .sdata2).
extern const TFLOAT lbl_801984D0;

TDEFINE_CLASS_NORUNTIME(AParticleEmitter, TObject, 0x10000, 1);
TDEFINE_CLASS(AParticleEmitterType, TObject, 0x10000, 16);

AParticleEmitterType::AParticleEmitterType()
    : m_iUnk10(0), m_iUnkA8(0), m_pUnkAC(TNULL), m_iUnkB0(-1), m_fUnkD8(30.0f)
{
    // This order gives the original's store order (found by trying every
    // order).
    m_uiUnkDC = 1;
    m_pUnkE0 = TNULL;
    m_pUnkE4 = TNULL;
    m_uiUnk74 = 0xFFFFFFFF;
    m_uiUnk78 = 0xFFFFFFFF;
    m_uiUnk6C = 0xFFFFFFFF;
    m_uiUnk70 = 0xFFFFFFFF;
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

    while (!m_oUnkD0.IsEmpty()) {
        TUnk7F234350 *pEntry = m_oUnkD0.PopBack();
        if (pEntry)
            TFree(pEntry);
    }

    if (m_pUnkAC)
        delete m_pUnkAC;

    if (m_pUnkE4)
        m_pUnkE4->Delete();
}

void AParticleEmitterType::Unk7F231638(const PProperties *a_pProperties)
{
    TPString8 strClassName;
    a_pProperties->GetRequiredPropertyValue(strClassName, g_strClassName);
    m_pUnkC = TClass::Find(strClassName.GetString(), &AParticleEmitter::ms_oClass);

    TPString8 strMaterialName;
    if (a_pProperties->GetOptionalPropertyValue(strMaterialName, g_strMaterialName))
        m_iUnk10 = TUnk7F21D4E8::ms_pSingleton->Unk7F21D230(*(const TString8 *)strMaterialName);
    else
        m_iUnk10 = TUnk7F21D4E8::ms_pSingleton->Unk7F21D230("null");

    TPString8 strModel;
    if (a_pProperties->GetOptionalPropertyValue(strModel, g_strModel)) {
        m_pUnkE0 = TUnk7F05EF50::ms_pSingleton->Unk7F05F088(*(const TString8 *)strModel)->m_pModel;
        m_pUnkE4 = m_pUnkE0->GetModel()->m_pSkeleton->CreateInstance(TTRUE);
    }

    TBOOL bCanBeCulled = TTRUE;
    a_pProperties->GetOptionalPropertyBool(bCanBeCulled, g_strCanBeCulled);
    if (bCanBeCulled)
        m_uiUnkDC |= 1;
    else
        m_uiUnkDC &= ~1;

    a_pProperties->GetRequiredPropertyValue(m_fUnk14, g_strEmitStartTime);
    a_pProperties->GetRequiredPropertyValue(m_fUnk18, g_strEmitEndTime);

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
        pEmitStrategy->Unk4(pStrategyProperties, this);
        m_pUnkAC = pEmitStrategy;
    }

    TBOOL bAnimateUVs = TFALSE;
    a_pProperties->GetOptionalPropertyBool(bAnimateUVs, g_strAnimateUVs);
    if (bAnimateUVs)
        m_uiUnkDC |= 2;
    else
        m_uiUnkDC &= ~2;

    TBOOL bLoopUVs = TFALSE;
    a_pProperties->GetOptionalPropertyBool(bLoopUVs, g_strLoopUVs);
    if (bLoopUVs)
        m_uiUnkDC |= 4;
    else
        m_uiUnkDC &= ~4;

    a_pProperties->GetOptionalPropertyValue(m_fUnkD8, g_strUVFramesPerSecond);
    a_pProperties->GetOptionalPropertyValue(m_iUnkA8, g_strNumToPreEmit);

    PPropertyValueArray *pLifeTime =
        a_pProperties->GetOptionalProperty(g_strParticleLifeTime, PPropertyValue::TYPE_ARRAY)->GetArray();
    for (TINT i = 0; i < pLifeTime->Size(); i++)
        m_afLifeTime[i] = pLifeTime->GetValue(i)->GetFloat();

    if (m_afLifeTime[0] != -1.0f && !(m_afLifeTime[0] >= g_fMinParticleLifeTime))
        m_afLifeTime[0] = g_fMinParticleLifeTime;
    if (m_afLifeTime[1] != -1.0f && !(m_afLifeTime[1] >= g_fMinParticleLifeTime))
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
                iR = TINT(lbl_801984AC * TFLOAT(iR));
                iG = TINT(lbl_801984B0 * TFLOAT(iG));
                iB = TINT(lbl_801984B4 * TFLOAT(iB));
                iA = TINT(lbl_801984B8 * TFLOAT(iA));
                TMath::Clip(iR, 0, 255);
                TMath::Clip(iG, 0, 255);
                TMath::Clip(iB, 0, 255);
                TMath::Clip(iA, 0, 255);
                m_uiUnk6C = (TUINT32(iR) << 24) | (TUINT32(iG) << 16) | (TUINT32(iB) << 8) | TUINT32(iA);
            } else {
                m_uiUnk6C = 0xFFFFFFFF;
            }

            if (pArray->Size() == 8) {
                TINT iR = pArray->GetValue(4)->GetInteger();
                TINT iG = pArray->GetValue(5)->GetInteger();
                TINT iB = pArray->GetValue(6)->GetInteger();
                TINT iA = pArray->GetValue(7)->GetInteger();
                iR = TINT(lbl_801984AC * TFLOAT(iR));
                iG = TINT(lbl_801984B0 * TFLOAT(iG));
                iB = TINT(lbl_801984B4 * TFLOAT(iB));
                iA = TINT(lbl_801984B8 * TFLOAT(iA));
                TMath::Clip(iR, 0, 255);
                TMath::Clip(iG, 0, 255);
                TMath::Clip(iB, 0, 255);
                TMath::Clip(iA, 0, 255);
                m_uiUnk70 = (TUINT32(iR) << 24) | (TUINT32(iG) << 16) | (TUINT32(iB) << 8) | TUINT32(iA);
            } else {
                m_uiUnk70 = m_uiUnk6C;
            }

            m_uiUnk74 = m_uiUnk6C;
            m_uiUnk78 = m_uiUnk70;
        }
    }

    PPropertyValueArray *pSize =
        a_pProperties->GetOptionalProperty(g_strParticleSize, PPropertyValue::TYPE_ARRAY)->GetArray();
    for (TINT i = 0; i < pSize->Size(); i++)
        m_afSize[i] = pSize->GetValue(i)->GetFloat();

    TDList<PProperty> &rList = const_cast<TDList<PProperty> &>(a_pProperties->m_llProperties);
    for (TDList<PProperty>::Iterator it = rList.IteratorBegin(); it != rList.IteratorEnd(); ++it) {
        if (it->m_oName.m_strName.m_pPtr == g_strAffector.m_pPtr) {
            PProperties *pAffectorProperties = it->m_oValue.GetProperties();
            TPString8 strAffectorClass;
            pAffectorProperties->GetRequiredPropertyValue(strAffectorClass, g_strClassName);
            AParticleAffector *pAffector = static_cast<AParticleAffector *>(
                TClass::Find(strAffectorClass.GetString(), &AParticleAffector::ms_oClass)->CreateObject());
            pAffector->Create(pAffectorProperties, this);
            m_oAffectors.PushBack(pAffector);
        } else if (it->m_oName.m_strName.m_pPtr == g_strUV.m_pPtr) {
            PPropertyValueArray *pUV = it->m_oValue.GetArray();
            TUnk7F234350 *pEntry = new (g_pUnk800E86D0[0]) TUnk7F234350;
            pEntry->m_afUnk08[0] = pUV->GetValue(0)->GetFloat();
            pEntry->m_afUnk08[1] = pUV->GetValue(1)->GetFloat();
            pEntry->m_afUnk08[2] = pUV->GetValue(2)->GetFloat();
            pEntry->m_afUnk08[3] = pUV->GetValue(3)->GetFloat();
            m_oUnkD0.PushBack(pEntry);
        }
    }

    TBOOL bSyncToEmitterPos = TFALSE;
    a_pProperties->GetOptionalPropertyBool(bSyncToEmitterPos, g_strSyncToEmitterPos);
    if (bSyncToEmitterPos)
        m_uiUnkDC |= 0x10;
    else
        m_uiUnkDC &= ~0x10;

    a_pProperties->GetOptionalPropertyValue(m_iUnkB0, g_strMaxEmitCount);

    TBOOL bBillboard = TFALSE;
    a_pProperties->GetOptionalPropertyBool(bBillboard, g_strBillboard);
    if (bBillboard)
        m_uiUnkDC |= 8;
    else
        m_uiUnkDC &= ~8;

    TBOOL bDisableAmbientEffect = TFALSE;
    a_pProperties->GetOptionalPropertyBool(bDisableAmbientEffect, g_strDisableAmbientEffect);
    if (bDisableAmbientEffect)
        m_uiUnkDC |= 0x20;
    else
        m_uiUnkDC &= ~0x20;

    if (bBillboard) {
        PPropertyValueArray *pAxis = a_pProperties->GetProperty(g_strAxis)->GetArray();
        TFLOAT fX = pAxis->GetValue(0)->GetFloat();
        TFLOAT fY = pAxis->GetValue(1)->GetFloat();
        TFLOAT fZ = pAxis->GetValue(2)->GetFloat();
        m_vUnkC0.Set(fX, fY, fZ, 1.0f);
    }
}

static inline TUINT32 TintColour(TUINT32 a_uiColour, TFLOAT a_fR, TFLOAT a_fG, TFLOAT a_fB)
{
    TINT iR = (TINT)((TFLOAT)(TINT)(a_uiColour >> 24) * a_fR);
    TINT iG = (TINT)((TFLOAT)(TINT)((a_uiColour >> 16) & 0xFF) * a_fG);
    TINT iB = (TINT)((TFLOAT)(TINT)((a_uiColour >> 8) & 0xFF) * a_fB);
    return ((TUINT32)iR << 24) | ((TUINT32)iG << 16) | ((TUINT32)iB << 8) | (a_uiColour & 0xFF);
}

void AParticleEmitterType::Unk7F232300(TUINT32 a_uiColour)
{
    if (m_uiUnkDC & 0x20)
        return;

    TFLOAT fR = (TFLOAT)(TINT)(a_uiColour >> 24) * (1.0f / 255.0f);
    TFLOAT fG = (TFLOAT)(TINT)((a_uiColour >> 16) & 0xFF) * (1.0f / 255.0f);
    TFLOAT fB = (TFLOAT)(TINT)((a_uiColour >> 8) & 0xFF) * (1.0f / 255.0f);

    m_uiUnk74 = TintColour(m_uiUnk6C, fR, fG, fB);
    m_uiUnk78 = TintColour(m_uiUnk70, fR, fG, fB);

#if 1
    AffectorVector::Iterator it;
    AffectorVector::Iterator itBegin;
    AffectorVector::Iterator itEnd;
#endif
    itBegin = m_oAffectors.Begin();
    itEnd = m_oAffectors.End();
    for (it = itBegin; it != itEnd; ++it)
        it.Value()->Unk5(a_uiColour);
}

TUnk7F2346A0::TUnk7F2346A0()
    : m_pUnk4(TNULL), m_iUnk8(0), m_iUnk10(1), m_iUnk14(0), m_fUnk78(0.0f), m_fUnk7C(0.0f), m_fUnk80(0.0f),
      m_iUnk84(0), m_iUnk88(0), m_iUnk8C(1), m_iUnkA0(0), m_iUnkC0(0), m_iUnkC4(0), m_iUnkC8(0)
{
    for (TINT i = 0; i < 2; i++)
        m_afUnk70[i] = -1.0f;
}

void TUnk7F2346A0::Reset()
{
    m_pUnk4 = TNULL;
    m_iUnk8 = 0;
    m_iUnk10 = 1;
    m_iUnk14 = 0;
    m_fUnk78 = 0.0f;
    m_fUnk7C = 0.0f;
    m_fUnk80 = 0.0f;
    m_iUnk84 = 0;
    m_iUnk88 = 0;
    m_iUnk8C = 1;
    m_iUnkA0 = 0;
    m_iUnkC0 = 0;
    m_iUnkC4 = 0;
    m_iUnkC8 = 0;
    for (TINT i = 0; i < 2; i++)
        m_afUnk70[i] = -1.0f;
}

AParticleEmitter::AParticleEmitter()
{
}

// Picks the emit interval from the type's "EmitRate" range and takes the
// system's direction as the emitter's velocity.
void AParticleEmitter::Unk3()
{
    TFLOAT fMin = m_pUnkC->m_pUnk4->m_afEmitRate[0];
    TFLOAT fMax = m_pUnkC->m_pUnk4->m_afEmitRate[1];
    if (fMin != fMax)
        m_pUnkC->m_fUnk80 = 1.0f / ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(fMin, fMax);
    else
        m_pUnkC->m_fUnk80 = 1.0f / fMin;
    m_pUnkC->m_vUnk90 = m_pUnkC->m_pUnk0->m_vDirection;
}

void AParticleEmitter::Unk6(TFLOAT a_fDeltaTime)
{
    TFLOAT fOldAge = m_pUnkC->m_fUnk78;
    m_pUnkC->m_fUnk78 = fOldAge + a_fDeltaTime;

    TFLOAT fAge = m_pUnkC->m_fUnk78;
    TFLOAT fEnd = m_pUnkC->m_pUnk4->m_fUnk18;
    TFLOAT fStart = m_pUnkC->m_pUnk4->m_fUnk14;
    TBOOL bJustEnded = TFALSE;
    if (!(fAge < fEnd))
        bJustEnded = fOldAge <= fEnd;

    if (m_pUnkC->m_iUnk8C == 1 && fStart != -1.0f && !(fAge < fStart) &&
        (fEnd == -1.0f || fAge < fEnd || bJustEnded)) {
        if (bJustEnded == TTRUE) {
            if (!(fOldAge < fStart))
                m_pUnkC->m_fUnk7C += fEnd - fOldAge;
            else
                m_pUnkC->m_fUnk7C += fEnd - fStart;
        } else {
            m_pUnkC->m_fUnk7C += a_fDeltaTime;
        }

        if (!(m_pUnkC->m_fUnk7C < m_pUnkC->m_fUnk80)) {
            TINT iCount = TINT(m_pUnkC->m_fUnk7C / m_pUnkC->m_fUnk80);
            for (TINT i = 0; i < iCount; i++)
                Unk7(m_pUnkC->m_fUnk7C - TFLOAT(i + 1) * m_pUnkC->m_fUnk80);
            m_pUnkC->m_fUnk7C -= TFLOAT(iCount) * m_pUnkC->m_fUnk80;

            TFLOAT fMin = m_pUnkC->m_pUnk4->m_afEmitRate[0];
            TFLOAT fMax = m_pUnkC->m_pUnk4->m_afEmitRate[1];
            if (fMin != fMax)
                m_pUnkC->m_fUnk80 = 1.0f / ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(fMin, fMax);
        }
    }

    TVector4 vAngle = TVector4::VEC_ZERO;
    TVector4 vSpin = TVector4::VEC_ZERO;
    m_pUnkC->m_vUnkB0 = TVector4::VEC_ZERO;
    m_pUnkC->m_iUnkC0 = 0;
    m_pUnkC->m_iUnkC4 = 0;

    TNodeList<AParticle>::Iterator it = TNULL;
    TNodeList<AParticle>::Iterator itNext = TNULL;
    for (it = m_oParticleList.Begin(); it != m_oParticleList.End(); it = itNext) {
        itNext = it;
        itNext++;
        AParticle *pParticle = it;

        if (pParticle->m_fLifeTime != -1.0f && !(pParticle->m_fAge >= pParticle->m_fLifeTime)) {
            pParticle->m_fAge += a_fDeltaTime;
            if (!(pParticle->m_fAge < pParticle->m_fLifeTime))
                pParticle->Unk7F22C33C();
        }

        TBOOL bDead;
        if (pParticle->m_fLifeTime != -1.0f)
            bDead = pParticle->m_fAge >= pParticle->m_fLifeTime;
        else
            bDead = TFALSE;
        if (bDead == TTRUE) {
            m_oParticleList.Remove(pParticle);
            TUnk7F21D4E8::ms_pSingleton->Unk7F21FCEC(pParticle);
            continue;
        }

        m_pUnkC->m_iUnkC0++;

        AParticleEmitterType::AffectorVector::Iterator itAffector;
        AParticleEmitterType::AffectorVector::Iterator itBegin;
        AParticleEmitterType::AffectorVector::Iterator itEnd;
        itBegin = m_pUnkC->m_pUnk4->m_oAffectors.Begin();
        itEnd = m_pUnkC->m_pUnk4->m_oAffectors.End();
        for (itAffector = itBegin; itAffector != itEnd; ++itAffector) {
            AParticleAffector *pAffector = itAffector.Value();
            if (pAffector->m_bAffectsPrimary == TTRUE)
                pAffector->Apply(pParticle, a_fDeltaTime);
        }

        TVector4 vPosition = pParticle->m_vUnk10;
        TVector4 vStep = pParticle->m_vUnk20 * a_fDeltaTime;
        vPosition.Add(vStep);
        pParticle->SetPosition(vPosition);
        m_pUnkC->m_vUnkB0.Add(vPosition);

        vAngle = pParticle->m_vUnk40;
        vSpin = pParticle->m_vUnk30;
        if (pParticle->m_uiUnk68 & 1) {
            vSpin.z *= a_fDeltaTime;
            vAngle.z += vSpin.z;
            if (!(TMath::Abs(vAngle.z) < lbl_801984D0))
                vAngle.z = 0.0f;
        } else {
            vSpin.x *= a_fDeltaTime;
            vSpin.y *= a_fDeltaTime;
            vSpin.z *= a_fDeltaTime;
            vAngle.Add(vSpin);
            if (!(TMath::Abs(vAngle.x) < lbl_801984D0))
                vAngle.x = 0.0f;
            if (!(TMath::Abs(vAngle.y) < lbl_801984D0))
                vAngle.y = 0.0f;
            if (!(TMath::Abs(vAngle.z) < lbl_801984D0))
                vAngle.z = 0.0f;
        }

        if (pParticle->m_uiUnk68 & 1)
            pParticle->m_vUnk40.z = vAngle.z;
        else if (!(pParticle->m_uiUnk68 & 4))
            pParticle->m_vUnk40 = vAngle;

        AParticleEmitterType *pType = m_pUnkC->m_pUnk4;
        if ((pType->m_uiUnkDC & 2) && !pType->m_oUnkD0.IsEmpty()) {
            TINT iFrame = TMath::FloorToInt(m_pUnkC->m_pUnk4->m_fUnkD8 * pParticle->m_fAge);
            TINT iFrames = m_pUnkC->m_pUnk4->m_oUnkD0.Size();
            if (iFrame > iFrames - 1) {
                if (m_pUnkC->m_pUnk4->m_uiUnkDC & 4)
                    iFrame %= iFrames;
                else
                    iFrame = iFrames - 1;
            }
            pParticle->m_iUnk60 = iFrame;
        }

        if (pParticle->GetAlpha() == 0.0f || pParticle->m_fUnk5C == 0.0f) {
            pParticle->m_uiUnk68 |= 2;
        } else {
            pParticle->m_uiUnk68 &= ~2;
            m_pUnkC->m_iUnkC4++;
        }
    }

    m_pUnkC->m_vUnkB0.Divide(TFLOAT(m_pUnkC->m_iUnkC0));
}

// Gives every particle back to the particle manager.
void AParticleEmitter::Unk5()
{
    while (!m_oParticleList.IsEmpty()) {
        AParticle *pParticle = m_oParticleList.RemoveHead();
        TUnk7F21D4E8::ms_pSingleton->Unk7F21FCEC(pParticle);
    }
}

AParticleEmitter::~AParticleEmitter()
{
    while (!m_oParticleList.IsEmpty()) {
        AParticle *pParticle = m_oParticleList.RemoveHead();
        TUnk7F21D4E8::ms_pSingleton->Unk7F21FCEC(pParticle);
    }
}

void AParticleEmitter::Unk7F233BD8(AParticleSystemCreateData *a_pData)
{
    m_pUnkC->m_fUnk78 = 0.0f;
    m_pUnkC->m_iUnk14 = 0;

    while (!m_oParticleList.IsEmpty()) {
        AParticle *pParticle = m_oParticleList.RemoveHead();
        TUnk7F21D4E8::ms_pSingleton->Unk7F21FCEC(pParticle);
    }

    m_pUnkC->m_iUnkC0 = 0;
    m_pUnkC->m_iUnkC4 = 0;
    m_pUnkC->m_iUnkC8 = 0;
    m_pUnkC->m_iUnk84 = 0;
    m_pUnkC->m_iUnk88 = 0;
    m_pUnkC->m_iUnk8C = 1;
    m_pUnkC->m_vUnk90 = a_pData->m_vDirection;
    for (TINT i = 0; i < 2; i++)
        m_pUnkC->m_afUnk70[i] = -1.0f;
    m_pUnkC->m_iUnkA0 = 0;
}

TBOOL AParticleEmitter::Unk7F233B68()
{
    if (m_pUnkC->m_iUnk84 == 1 || (m_pUnkC->m_iUnk88 == 1 && m_pUnkC->m_iUnkC0 == 0))
        return TTRUE;

    if (m_pUnkC->m_pUnk4->m_fUnk18 != -1.0f && m_pUnkC->m_iUnkC0 == 0 &&
        m_pUnkC->m_fUnk78 > m_pUnkC->m_pUnk4->m_fUnk18)
        return TTRUE;

    return TFALSE;
}

AParticle *AParticleEmitter::Unk7F233D80()
{
    return Unk7(0.0f);
}

void AParticleEmitter::Unk7F233DBC(TINT a_iCount)
{
    if (a_iCount) {
        for (TINT i = 0; i < a_iCount; i++)
            Unk7(0.0f);
    }
}

TBOOL AParticleEmitter::Unk7F233E20()
{
    return m_pUnkC->m_iUnkC0;
}

void AParticleEmitter::Unk7F233E2C(TINT a_iValue)
{
    m_pUnkC->m_iUnkC8 = a_iValue;
}

TINT AParticleEmitter::Unk7F233E38()
{
    return m_pUnkC->m_iUnkC4;
}

AParticle *AParticleEmitter::Unk7F233E44()
{
    AParticle *pParticle = TUnk7F21D4E8::ms_pSingleton->Unk7F21FC34();
    if (!pParticle)
        return TNULL;

    pParticle->m_fAge = 0.0f;
    pParticle->m_vUnk20 = TVector4::VEC_ZERO;
    pParticle->m_vUnk10 = TVector4::VEC_ZERO;
    pParticle->m_fUnk78 = 0.0f;
    pParticle->m_fUnk74 = 0.0f;
    pParticle->m_fUnk70 = 0.0f;
    pParticle->m_fUnk6C = 0.0f;
    pParticle->m_vUnk40 = TVector4::VEC_ZERO;
    pParticle->m_iUnk60 = 0;
    pParticle->m_vUnk30 = TVector4::VEC_ZERO;
    pParticle->m_uiColour = 0xFFFFFFFF;
    pParticle->m_uiUnk68 = 0;
    pParticle->m_iUnk6C = 0;
    pParticle->m_pUnk50 = this;
    m_oParticleList.InsertTail(pParticle);
    return pParticle;
}

TBOOL AParticleEmitter::Unk7F233F84()
{
    TINT iMax = m_pUnkC->m_pUnk4->m_iUnkB0;
    if (iMax > 0 && m_pUnkC->m_iUnkA0 >= iMax) {
        m_pUnkC->m_iUnk88 = 1;
        return TFALSE;
    }

    m_pUnkC->m_iUnkA0++;
    return TTRUE;
}

// Turns the matrix of each particle that has one (AParticle::m_pUnk6C) to
// face the camera.
void AParticleEmitter::Unk7F233FCC()
{
    TNodeList<AParticle>::Iterator it = TNULL;
    TVector4 vDown = TUnk7F01FCE8::ms_pSingleton->GetUnk4()->GetMatrix().AsBasisVector4(BASISVECTOR_UP);
    vDown.x = -vDown.x;
    vDown.y = -vDown.y;
    vDown.z = -vDown.z;
    vDown.w = 1.0f;

    for (it = m_oParticleList.Begin(); it != m_oParticleList.End(); it++) {
        TMatrix44 *pMatrix = it->m_pUnk6C;
        if (pMatrix == TNULL)
            continue;

        TVector4 vDirection = it->m_vUnk20;
        vDirection.Normalise();
        TVector4 vToCamera;
        vToCamera = TUnk7F01FCE8::ms_pSingleton->GetUnk4()->GetMatrix().GetTranslation() - it->m_vUnk10;
        vToCamera.Normalise();

        if (!(TMath::Abs(vDirection.Unk7F299154(vToCamera)) <= 0.99f)) {
            TVector4 vRight = TUnk7F01FCE8::ms_pSingleton->GetUnk4()->GetMatrix().AsBasisVector4(BASISVECTOR_RIGHT);
            vRight.w = 1.0f;
            pMatrix->Unk7F2933F8(vToCamera, vRight);
        } else {
            pMatrix->Unk7F2933F8(vDirection, vToCamera);
        }

        // Swaps the up and forward rows.
        vToCamera = pMatrix->AsBasisVector4(BASISVECTOR_UP);
        vDirection = pMatrix->AsBasisVector4(BASISVECTOR_FORWARD);
        pMatrix->AsBasisVector4(BASISVECTOR_UP) = vDirection;
        pMatrix->AsBasisVector4(BASISVECTOR_FORWARD) = vToCamera;
    }
}

const TFLOAT lbl_801984AC = 1.0f;
const TFLOAT lbl_801984B0 = 1.0f;
const TFLOAT lbl_801984B4 = 1.0f;
const TFLOAT lbl_801984B8 = 1.0f;
