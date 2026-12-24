// Unit 0x7F127BD8-0x7F128C9C: APropCalamitousBarrier (include/game/APropCalamitousBarrier.h).
#include <new>
#include "toshi/TMemory.h"
// This unit's .rodata has TRenderName's "[ERROR] %s is to long..." message
// right after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TString8.h"
#include "toshi/TRef.h"
#include "toshi/TMatrix44.h"
#include "game/TUnk7F1277E8.h"
#include "game/APropBomb.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk7F05EF50.h"
#include "game/AAnimatableObject.h"
#include "game/AEntityParams.h"
#include "game/APropCalamitousBarrier.h"
#include "game/ACameraCollisionEdge.h"

extern TFLOAT Unk7F312518(TFLOAT a_fUnk) __asm__("fn_7F312518");

extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");

extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");

TDEFINE_CLASS(APropCalamitousBarrier, AWorldPropAnimated, 0x10000, 16);

APropCalamitousBarrier::APropCalamitousBarrier()
    : m_iUnk170(0), m_fUnk17C(0.0f), m_fUnk180(0.5f), m_fUnk184(1.0f), m_fUnk174(0.0f), m_fUnk178(1.0f)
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
            lbl_801958A0->Unk7F05F410(pModel);
        }
    }
}

void APropCalamitousBarrier::ProcessParams(AEntityParams *a_pProperties)
{
    AWorldPropAnimated::ProcessParams(a_pProperties);

    m_pAnimD0->GetModelRef()->SetBlendModeAlpha();
    m_pAnimD0->GetModelRef()->SetVisible(1);
    m_pAnimD0->GetModelRef()->Unk7F05CD80(1);
    if (m_pAnimD0->GetModelRef()->HasFXMaterial() == 1)
        m_pAnimD0->GetModelRef()->Unk7F05CEC8(0, 0);

    m_fUnk178 = 1.0f;
    a_pProperties->Unk7F069C10(m_fUnk178, "FadeCycleTime");
    m_fUnk180 = 0.5f;
    a_pProperties->Unk7F069C10(m_fUnk180, "AlphaRangeMin");
    m_fUnk184 = 1.0f;
    a_pProperties->Unk7F069C10(m_fUnk184, "AlphaRangeMax");

    TFLOAT fU = 0.0f;
    TFLOAT fV = 0.0f;
    a_pProperties->Unk7F069C10(fU, "UVScroll1_U");
    a_pProperties->Unk7F069C10(fV, "UVScroll1_V");
    m_oUnk188.Set(fU, fV);

    TPString8 oName;
    TString8 oFormat((T2Allocator *)TNULL);
    for (TINT i = 0; i < 3; i++) {
        oFormat.Format("Model%d", i + 2);
        if (a_pProperties->Unk7F069F8C(oName, oFormat) && oName.GetString8().Length() > 0 &&
            m_aModels19C[i] == TNULL) {
            m_aModels19C[i] = lbl_801958A0->Unk7F05F25C(oName.GetString8());
            m_aModels19C[i]->SetMatrix(TMatrix44::IDENTITY);
            m_aModels19C[i]->SetBlendModeAlpha();
            m_aModels19C[i]->SetVisible(1);
            m_aModels19C[i]->Unk7F05CD80(1);
            if (m_aModels19C[i]->HasFXMaterial() == 1)
                m_aModels19C[i]->Unk7F05CEC8(0, 0);
        }
        fU = 0.0f;
        fV = 0.0f;
        oFormat.Format("UVScroll%d_U", i + 2);
        a_pProperties->Unk7F069C10(fU, oFormat);
        oFormat.Format("UVScroll%d_V", i + 2);
        a_pProperties->Unk7F069C10(fV, oFormat);
        m_aUnk1A8[i].Set(fU, fV);
    }
}

void APropCalamitousBarrier::PostCreate()
{
    ANTWorldEntityAnimated::PostCreate();

    m_pAnimD0->GetModelRef()->SetMatrix(GetTransform());
    for (TINT i = 0; i < 3; i++) {
        if (m_aModels19C[i])
            m_aModels19C[i]->SetMatrix(GetTransform());
    }
}

void APropCalamitousBarrier::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iUnk170 == 0) {
        m_iUnk170 = 1;
        m_fUnk174 = 0.0f;
    }
}

void APropCalamitousBarrier::Tick(TFLOAT a_fDeltaTime)
{
    TFLOAT fMaxAlpha;
    switch (m_iUnk170) {
    case 1: {
        m_fUnk174 += a_fDeltaTime;
        if (m_fUnk174 > 2.0f) {
            for (TINT i = 0; i < 3; i++) {
                if (m_aModels19C[i])
                    m_aModels19C[i]->SetVisible(0);
            }
            m_iUnk170 = 2;
            SetVisible(0);
            SetInHash(TFALSE);
            return;
        } else {
            fMaxAlpha = 1.0f - m_fUnk174 * 0.5f;
        }
        break;
    }
    case 2:
        return;
    default:
        fMaxAlpha = 1.0f;
        break;
    }

    if (m_ucUnkB8 & 0x10) {
        m_fUnk17C += a_fDeltaTime;
        TFLOAT fAlpha = Unk7F312518(m_fUnk17C * lbl_801984D0 * m_fUnk178) + 1.0f;
        fAlpha *= 0.5f;
        fAlpha = fAlpha * (m_fUnk184 - m_fUnk180) + m_fUnk180;
        if (fAlpha > fMaxAlpha)
            fAlpha = fMaxAlpha;

        m_pAnimD0->GetModelRef()->SetBlendModeAlpha();
        m_pAnimD0->GetModelRef()->SetOpacity(fAlpha);
        if (m_pAnimD0->GetModelRef()->HasFXMaterial() == 1) {
            m_oUnk188.Unk7F1F6ED4(a_fDeltaTime);
            m_pAnimD0->GetModelRef()->SetFXMeshValues(m_oUnk188.m_fUnk0, 0, m_oUnk188.GetUnk4(), 0);
        }
        for (TINT i = 0; i < 3; i++) {
            if (m_aModels19C[i]) {
                m_aModels19C[i]->SetOpacity(fAlpha);
                if (m_aModels19C[i]->HasFXMaterial() == 1) {
                    m_aUnk1A8[i].Unk7F1F6ED4(a_fDeltaTime);
                    m_aModels19C[i]->SetFXMeshValues(m_aUnk1A8[i].m_fUnk0, 0, m_aUnk1A8[i].GetUnk4(), 0);
                }
            }
        }
    }
}
