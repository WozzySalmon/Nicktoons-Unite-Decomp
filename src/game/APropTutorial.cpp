// Unit 0x7F13A40C-0x7F13AFD4 (was game/Unk7F13A40C.cpp): APropTutorial
// (include/game/APropTutorial.h).

#include <new>
// Nothing here uses it, but the original's .rodata has TRenderName's and
// TTextureFactory's strings after "bad_alloc", so the file includes it or a
// header that does.
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8Pool.h"
#include "toshi/TStringManager.h"
#include "toshi/TRef.h"
#include "toshi/TPString8.h"
#include "game/APropTutorial.h"
#include "game/AAnimatableObject.h"
#include "game/APlayerEntity.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ANickToonsWorldState.h"
#include "game/TUnk80195F28.h"
#include "toshi/T2Locale.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk80195958.h"
#include "game/AEntityParams.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AParticle.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

// The pooled name of the effect and of the text used for the question mark.
extern TPString8 lbl_80196F40 __asm__("lbl_80196F40");

TDEFINE_CLASS(APropTutorial, AWorldPropAnimated, 0x10000, 16);

APropTutorial::APropTutorial()
    : AWorldPropAnimated(TPString8::Create(TUnk80196050::GetTPString8Pool(), "QuestionMark")),
      m_oUnk1F0(0.1f, 0.016f, 30.0f)
{
    m_fUnk220 = 0.0f;
    m_pUnk224 = 0;
    m_pUnk228 = 0;

    m_pAnimD0->GetModelRef()->Unk7F05D2F0(TVector4(0.0f, 0.0f, 0.25f, 0.75f));

    SetVisible(1);

    m_oUnk180.Unk7F1E8F20(1.0f, 0.0f, TVector4(0.3137f, 0.53725f, 0.996078f, 0.75f));
    m_oUnk180.Unk7F1E9388(0.75f);
}

APropTutorial::~APropTutorial()
{
    ms_pUnk80195BB8 = TNULL;
    ms_iUnkBBC = 0;
}

void APropTutorial::OnVisibilityChanged(TBOOL a_bOn)
{
    if (IsVisible()) {
        ANTWorldEntity::OnVisibilityChanged(a_bOn);

        if (a_bOn != 0) {
            m_pUnk228 = TUnk80195D88::ms_pSingleton->Unk7F1F85B4(this, 1.75f);
            if (m_pUnk228)
                m_pUnk228->Unk7F1F84D8(0.15f);

            if (!ms_pUnk80195BB8) {
                AParticleSystemGeneric *pEffect = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                    lbl_80196F40, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                if (pEffect)
                    ms_pUnk80195BB8 = pEffect->GetEmitter(lbl_80196F40);
            }
            if (ms_pUnk80195BB8) {
                ms_iUnkBBC++;

                AParticle *pParticle = ms_pUnk80195BB8->Unk7F233D80();
                if (pParticle) {
                    pParticle->m_fUnk5C = 1.2f;
                    m_oUnk180.Unk7F1E8F50(pParticle);
                    m_oUnk180.Unk7F1E907C(m_vTranslation, 0.0f);
                }
            }
        } else {
            TUnk80195D88::ms_pSingleton->Unk7F1F8718(this);
            m_pUnk228 = (TUnk7F1F8380 *)a_bOn;

            if (ms_pUnk80195BB8) {
                TUnk7F1E8F14 *pObj = &m_oUnk180;
                TBOOL bUnk = (pObj->m_pParticle != 0) ? TTRUE : TFALSE;
                if (bUnk)
                    pObj->Unk7F1E8FDC();

                ms_iUnkBBC--;
                if (ms_iUnkBBC == 0) {
                    ms_pUnk80195BB8->m_pUnkC->m_pUnk0->Unk7F22CF78();
                    ms_pUnk80195BB8 = TNULL;
                }
            }
        }
    }
}

void APropTutorial::Tick(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Tick(a_fDeltaTime);

    TUnk7F1E8F14 *pObj = &m_oUnk180;
    TBOOL bUnk = (pObj->m_pParticle != 0) ? TTRUE : TFALSE;
    if (bUnk) {
        TUnk7F1E6C70 *pGlow = &m_oUnk1F0;
        pGlow->Unk7F1E6DA4(a_fDeltaTime);

        TVector4 v = m_vUnk210;
        v.y += pGlow->m_fUnk8;

        TMatrix44 m = GetTransform();
        m.Unk7F2932B8(a_fDeltaTime);
        m.GetTranslation() = v;
        SetMatrix(m);

        m_oUnk180.Unk7F1E907C(m_vTranslation, a_fDeltaTime);
        if (m_pUnk228)
            m_pUnk228->Unk7F1F8520(pGlow->m_fUnk8 + 1.75f);
    }

    if (m_pUnk224 && TVector4::DistanceSq(m_pUnk224->m_vTranslation, m_vTranslation) >= 25.0f) {
        m_pUnk224 = TNULL;
        TUnk80195958::ms_pSingleton->HideMessage();
        m_fUnk220 = 0.0f;
    }

    Unk7F13AA34();
}

// Squared distance on the XZ plane.
static inline TFLOAT DistanceSqXZ(const TVector4 &a_rcA, const TVector4 &a_rcB)
{
    TFLOAT fDX = a_rcA.x - a_rcB.x;
    TFLOAT fDZ = a_rcA.z - a_rcB.z;
    return fDX * fDX + fDZ * fDZ;
}

void APropTutorial::Unk7F13AA34()
{
    TFLOAT fMinDistSq = 25.0f;

    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(i);
        if (pPlayer && pPlayer->IsPlayerControlled() == TTRUE) {
            TFLOAT fDistSq = DistanceSqXZ(m_vTranslation, pPlayer->m_vTranslation);
            if (fMinDistSq >= fDistSq)
                fMinDistSq = fDistSq;
        }
    }

    if (fMinDistSq < 25.0f) {
        TFLOAT fGlow = 1.0f - fMinDistSq * 0.04f;
        if (m_pUnk228)
            m_pUnk228->Unk7F1F84D8(fGlow * 0.15f);
        m_pAnimD0->GetModelRef()->Unk7F05C5A0(fGlow * 0.8f + 0.2f);
    } else {
        if (m_pUnk228)
            m_pUnk228->Unk7F1F84D8(0.0f);
        m_pAnimD0->GetModelRef()->Unk7F05C5A0(0.2f);
    }
}

void APropTutorial::SetPosition(const TVector4 &a_rcPosition)
{
    m_vUnk210 = a_rcPosition;
    m_vUnk210.y += -0.35f;

    TVector4 v = m_vUnk210;
    v.y += m_oUnk1F0.m_fUnk8;
    AWorldPropAnimated::SetPosition(v);
}

void APropTutorial::HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (a_iUnk == 0x73) {
        TObject *pObject = static_cast<TObject *>(a_pUnk);
        TClass *pEntityClass = &ANTWorldEntity::ms_oClass;
        TClass *pClass = pObject->GetClass();
        if (pClass->IsA(pEntityClass)) {
            Unk7F13AD58();
            m_pUnk224 = AsWorldEntity(*pObject);
        }
    }
}

void APropTutorial::Unk7F13AD58()
{
    TUnk80195958::ms_pSingleton->ShowMessage(
        T2Locale::ms_pSingleton->GetString(m_iUnk174),
        TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk64, 0);

    TUnk80195730::ms_pSingleton->Unk7F03CBE8(5);
    m_fUnk220 = TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk64;
}

void APropTutorial::ProcessParams(AEntityParams *a_pProperties)
{
    AWorldPropAnimated::ProcessParams(a_pProperties);

    const char *szLocale;
    a_pProperties->Unk7F069ED8(szLocale, "Locale");
    m_iUnk174 = TUnk80195F28::ms_pSingleton->Unk7F245634(szLocale);

    m_pUnk20->m_iUnk38 = 0;

    m_pAnimD0->GetModelRef()->Unk7F05CBEC();
}

inline TBOOL APropTutorial::Unk7F08469C()
{
    return TTRUE;
}

TSTRIPPED TFLOAT APropTutorial::UnkStripped()
{
    return -1.0f;
}

AParticleEmitter *APropTutorial::ms_pUnk80195BB8 = TNULL;
TINT APropTutorial::ms_iUnkBBC = 0;
