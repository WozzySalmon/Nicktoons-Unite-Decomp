// Unit 0x7F127BD8-0x7F128C9C: APropCalamitousBarrier (include/game/APropCalamitousBarrier.h).
#include <new>
#include "toshi/TMemory.h"
// This unit's .rodata has TRenderName's "[ERROR] %s is to long..." message
// right after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TString8.h"
#include "toshi/TRef.h"
#include "toshi/TMatrix44.h"
#include "game/ABombManager.h"
#include "game/APropBomb.h"
#include "game/ANTEntityManager.h"
#include "game/AModelManager.h"
#include "game/AAnimatableObject.h"
#include "game/AEntityParams.h"
#include "game/APropCalamitousBarrier.h"
#include "game/ACameraCollisionEdge.h"

extern TFLOAT sinf(TFLOAT a_fUnk) __asm__("sinf");

extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");

extern AModelManager *g_pModelManager __asm__("g_pModelManager");

TDEFINE_CLASS(APropCalamitousBarrier, AWorldPropAnimated, 0x10000, 16);

APropCalamitousBarrier::APropCalamitousBarrier()
    : m_iBarrierState(0), m_fCycleTime(0.0f), m_fAlphaRangeMin(0.5f), m_fAlphaRangeMax(1.0f), m_fFadeTime(0.0f), m_fFadeCycleTime(1.0f)
{
    for (TINT i = 0; i < 3; i++)
        m_aModels19C[i] = TNULL;
}

APropCalamitousBarrier::~APropCalamitousBarrier()
{
    for (TINT i = 0; i < 3; i++) {
        if (m_aModels19C[i]) {
            AModelInstance *pModel = m_aModels19C[i].Get();
            m_aModels19C[i] = TNULL;
            g_pModelManager->DestroyInstance(pModel);
        }
    }
}

void APropCalamitousBarrier::ProcessParams(AEntityParams *a_pProperties)
{
    AWorldPropAnimated::ProcessParams(a_pProperties);

    m_pAnimatable->GetModelRef()->SetBlendModeAlpha();
    m_pAnimatable->GetModelRef()->SetVisible(1);
    m_pAnimatable->GetModelRef()->SetFXMaterialFlag(1);
    if (m_pAnimatable->GetModelRef()->HasFXMaterial() == 1)
        m_pAnimatable->GetModelRef()->SetUVWrap(0, 0);

    m_fFadeCycleTime = 1.0f;
    a_pProperties->GetFloat(m_fFadeCycleTime, "FadeCycleTime");
    m_fAlphaRangeMin = 0.5f;
    a_pProperties->GetFloat(m_fAlphaRangeMin, "AlphaRangeMin");
    m_fAlphaRangeMax = 1.0f;
    a_pProperties->GetFloat(m_fAlphaRangeMax, "AlphaRangeMax");

    TFLOAT fU = 0.0f;
    TFLOAT fV = 0.0f;
    a_pProperties->GetFloat(fU, "UVScroll1_U");
    a_pProperties->GetFloat(fV, "UVScroll1_V");
    m_oScroll.Set(fU, fV);

    TPString8 oName;
    TString8 oFormat((T2Allocator *)TNULL);
    for (TINT i = 0; i < 3; i++) {
        oFormat.Format("Model%d", i + 2);
        if (a_pProperties->GetString(oName, oFormat) && oName.GetString8().Length() > 0 &&
            m_aModels19C[i] == TNULL) {
            m_aModels19C[i] = g_pModelManager->CreateInstance(oName.GetString8());
            m_aModels19C[i]->SetMatrix(TMatrix44::IDENTITY);
            m_aModels19C[i]->SetBlendModeAlpha();
            m_aModels19C[i]->SetVisible(1);
            m_aModels19C[i]->SetFXMaterialFlag(1);
            if (m_aModels19C[i]->HasFXMaterial() == 1)
                m_aModels19C[i]->SetUVWrap(0, 0);
        }
        fU = 0.0f;
        fV = 0.0f;
        oFormat.Format("UVScroll%d_U", i + 2);
        a_pProperties->GetFloat(fU, oFormat);
        oFormat.Format("UVScroll%d_V", i + 2);
        a_pProperties->GetFloat(fV, oFormat);
        m_aScrolls[i].Set(fU, fV);
    }
}

void APropCalamitousBarrier::PostCreate()
{
    ANTWorldEntityAnimated::PostCreate();

    m_pAnimatable->GetModelRef()->SetMatrix(GetTransform());
    for (TINT i = 0; i < 3; i++) {
        if (m_aModels19C[i])
            m_aModels19C[i]->SetMatrix(GetTransform());
    }
}

void APropCalamitousBarrier::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iBarrierState == 0) {
        m_iBarrierState = 1;
        m_fFadeTime = 0.0f;
    }
}

void APropCalamitousBarrier::Tick(TFLOAT a_fDeltaTime)
{
    TFLOAT fMaxAlpha;
    switch (m_iBarrierState) {
    case 1: {
        m_fFadeTime += a_fDeltaTime;
        if (m_fFadeTime > 2.0f) {
            for (TINT i = 0; i < 3; i++) {
                if (m_aModels19C[i])
                    m_aModels19C[i]->SetVisible(0);
            }
            m_iBarrierState = 2;
            SetVisible(0);
            SetInHash(TFALSE);
            return;
        } else {
            fMaxAlpha = 1.0f - m_fFadeTime * 0.5f;
        }
        break;
    }
    case 2:
        return;
    default:
        fMaxAlpha = 1.0f;
        break;
    }

    if (m_ucEntityBits & 0x10) {
        m_fCycleTime += a_fDeltaTime;
        TFLOAT fAlpha = sinf(m_fCycleTime * g_fTwoPi * m_fFadeCycleTime) + 1.0f;
        fAlpha *= 0.5f;
        fAlpha = fAlpha * (m_fAlphaRangeMax - m_fAlphaRangeMin) + m_fAlphaRangeMin;
        if (fAlpha > fMaxAlpha)
            fAlpha = fMaxAlpha;

        m_pAnimatable->GetModelRef()->SetBlendModeAlpha();
        m_pAnimatable->GetModelRef()->SetOpacity(fAlpha);
        if (m_pAnimatable->GetModelRef()->HasFXMaterial() == 1) {
            m_oScroll.Update(a_fDeltaTime);
            m_pAnimatable->GetModelRef()->SetFXMeshValues(m_oScroll.m_fValue1, 0, m_oScroll.GetValue2(), 0);
        }
        for (TINT i = 0; i < 3; i++) {
            if (m_aModels19C[i]) {
                m_aModels19C[i]->SetOpacity(fAlpha);
                if (m_aModels19C[i]->HasFXMaterial() == 1) {
                    m_aScrolls[i].Update(a_fDeltaTime);
                    m_aModels19C[i]->SetFXMeshValues(m_aScrolls[i].m_fValue1, 0, m_aScrolls[i].GetValue2(), 0);
                }
            }
        }
    }
}
