// Unit 0x7F1FD720-0x7F1FE320: the spawn ring effect
// (include/game/TUnk7F1FD720.h).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "toshi/TMatrix44.h"
#include "toshi/TPString8Static.h"
#include "game/TUnk7F1FD720.h"
#include "game/TUnk7F05EF50.h"
#include "game/ANTWorldEntity.h"
#include "game/AParticleSystemGeneric.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ASoundManager.h"

// The particle effect's name ("enemy_spawn", in game/Unk7F045B60.cpp).
extern TPString8 lbl_80196F58;

// AModelInstance's translation getter (it writes the translation row into r4).
void Unk7F05BF24(AModelInstance *a_pModel, TVector4 &a_rOut) __asm__("fn_7F05BF24");

TPString8Static s_strUnk8012D46C("anim_up");

TUnk7F1FD720::TUnk7F1FD720() : m_pTarget(TNULL), m_iUnk10(0)
{
    m_iUnk94 = 0;
    for (TINT i = 0; i < 7; i++)
        m_aModels[i] = TUnk7F05EF50::ms_pSingleton->Unk7F05F25C(TString8("fx_spawnring", TNULL));
    m_aModels[7] = TUnk7F05EF50::ms_pSingleton->Unk7F05F25C(TString8("fx_pickupvolumelightpower", TNULL));
    for (TINT j = 4; j >= 0; j--)
        m_apEffects[j] = TNULL;
}

TUnk7F1FD720::~TUnk7F1FD720()
{
    Unk7F1FDEA4(TTRUE);
}

void TUnk7F1FD720::Unk7F1FD9D0(ANTWorldEntity *a_pTarget, TINT a_iType)
{
    m_pTarget = a_pTarget;
    TINT iEffects = 0;
    m_iUnk94 = a_iType;
    switch (a_iType) {
        case 0:
            break;
        case 1:
            iEffects = 2;
            break;
        case 2:
            iEffects = 5;
            break;
    }

    const TVector4 &rTranslation = a_pTarget->m_vTranslation;
    TVector4 vOffset = TVector4::VEC_NEGY * 0.1f;
    TVector4 vPos = rTranslation + vOffset;
    for (TINT i = 0; i < iEffects; i++)
        m_apEffects[i] = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F58, vPos, TVector4::VEC_NEGY, TTRUE);

    for (TINT j = 0; j < 7; j++) {
        m_aModels[j]->Unk7F05C010(1);
        m_aModels[j]->Unk7F05C808();
        m_aModels[j]->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_aModels[j]->Unk7F05BEC0(vPos);
        m_afLife[j] = 1.5f;
        m_afSpeed[j] = 3.0f;
    }
    m_aModels[7]->Unk7F05C010(1);
    m_aModels[7]->Unk7F05C808();
    m_aModels[7]->Unk7F05BEC0(vPos);

    m_afLife[5] = 1.5f;
    m_afScale[0] = 1.0f;
    m_aModels[5]->m_vUnk20.Set(1.0f, 1.0f, 1.0f, 1.0f);
    m_afLife[6] = 1.5f;
    m_afScale[1] = 1.0f;
    m_aModels[6]->m_vUnk20.Set(1.0f, 1.0f, 1.0f, 1.0f);

    m_iUnk10 = 1;
    m_fTime = 0.0f;
    Unk7F1FDC24(0.0f);
    ASoundManager::ms_pSingleton->Unk7F03CE84(0x73, *(const TVector3 *)&rTranslation, -1.0f);
}

void TUnk7F1FD720::Unk7F1FDC24(TFLOAT a_fDeltaTime)
{
    if (m_afLife[0] == 0.0f && m_afLife[1] == 0.0f && m_afLife[2] == 0.0f && m_afLife[3] == 0.0f &&
        m_afLife[4] == 0.0f) {
        Unk7F1FDEA4(TFALSE);
        return;
    }

    if (m_aModels[7]) {
        TFLOAT fAlpha;
        TFLOAT fHeight;
        if (!(m_fTime > 0.25f)) {
            fAlpha = 1.0f;
            fHeight = m_fTime * 7.5757575f;
        } else if (!(m_fTime > 0.33f)) {
            fAlpha = 1.0f - (m_fTime - 0.25f) * 0.92592592f;
            fHeight = m_fTime * 7.5757575f;
        } else {
            fAlpha = 1.0f - (m_fTime - 0.25f) * 0.92592592f;
            fHeight = 2.5f - (m_fTime - 0.33f);
        }
        if (!(fHeight <= 0.0f)) {
            TVector4 vScale(2.0f, fHeight, 2.0f, 1.0f);
            m_aModels[7]->m_vUnk20 = vScale;
        } else {
            fAlpha = 0.0f;
        }
        m_aModels[7]->Unk7F05C5A0(fAlpha);
    }

    if (!(m_fTime <= 0.0f))
        Unk7F1FDF9C(a_fDeltaTime, 0);
    if (!(m_fTime <= 0.25f)) {
        Unk7F1FDF9C(a_fDeltaTime, 1);
        Unk7F1FE190(a_fDeltaTime, 5);
    }
    if (!(m_fTime <= 0.5f))
        Unk7F1FDF9C(a_fDeltaTime, 2);
    if (!(m_fTime <= 0.75f)) {
        Unk7F1FDF9C(a_fDeltaTime, 3);
        Unk7F1FE190(a_fDeltaTime, 6);
    }
    if (!(m_fTime <= 1.0f))
        Unk7F1FDF9C(a_fDeltaTime, 4);
    m_fTime += a_fDeltaTime;
}

void TUnk7F1FD720::Unk7F1FDEA4(TINT a_bRelease)
{
    if (a_bRelease) {
        for (TINT i = 0; i < 8; i++) {
            if (m_aModels[i] != TNULL) {
                AModelInstance *pModel = m_aModels[i];
                m_aModels[i] = TNULL;
                TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pModel);
            }
        }
    }
    for (TINT j = 0; j < 5; j++) {
        if (m_apEffects[j]) {
            m_apEffects[j]->Unk7F22CF48(0, 1);
            m_apEffects[j] = TNULL;
        }
    }
    m_iUnk10 = 0;
}

void TUnk7F1FD720::Unk7F1FDF9C(TFLOAT a_fDeltaTime, TINT a_iRing)
{
    TVector4 vPos;
    Unk7F05BF24(m_aModels[a_iRing], vPos);
    m_afSpeed[a_iRing] += a_fDeltaTime * -2.0f;
    if (!(m_afSpeed[a_iRing] >= 0.0f))
        m_afSpeed[a_iRing] = 0.0f;
    vPos.Add(TVector4::VEC_NEGY * m_afSpeed[a_iRing] * a_fDeltaTime);
    m_aModels[a_iRing]->Unk7F05BEC0(vPos);
    if (m_apEffects[a_iRing])
        m_apEffects[a_iRing]->m_vPosition = vPos;

    m_afLife[a_iRing] -= a_fDeltaTime;
    if (!(m_afLife[a_iRing] >= 0.0f)) {
        m_afLife[a_iRing] = 0.0f;
        if (m_apEffects[a_iRing]) {
            m_apEffects[a_iRing]->Unk7F22CF48(0, 1);
            m_apEffects[a_iRing] = TNULL;
        }
    }
    TFLOAT fFade = m_afLife[a_iRing] * 0.6666667f;
    if (!(fFade <= 0.5f))
        m_aModels[a_iRing]->Unk7F05C5A0(1.0f);
    else
        m_aModels[a_iRing]->Unk7F05C5A0(fFade + fFade);
}

void TUnk7F1FD720::Unk7F1FE190(TFLOAT a_fDeltaTime, TINT a_iRing)
{
    m_afScale[a_iRing - 5] += a_fDeltaTime * 1.5f;
    TFLOAT fScale = m_afScale[a_iRing - 5];
    SetModelUnk20(m_aModels[a_iRing], fScale);
    m_afLife[a_iRing] -= a_fDeltaTime;
    if (!(m_afLife[a_iRing] >= 0.0f))
        m_afLife[a_iRing] = 0.0f;
    TFLOAT fFade = m_afLife[a_iRing] * 0.6666667f;
    if (!(fFade <= 0.66f))
        m_aModels[a_iRing]->Unk7F05C5A0(1.0f);
    else
        m_aModels[a_iRing]->Unk7F05C5A0(fFade * 1.5151515f);
}

