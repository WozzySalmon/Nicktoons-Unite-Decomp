// Unit 0x7F1EB0BC-0x7F1EC14C: AWalkerShockwave
// (include/game/AWalkerShockwave.h, was game/Unk7F1EB0BC.cpp).

#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names between "bad_alloc" and this unit's first string.
#include "toshi/TTextureFactory.h"
#include "game/AWalkerShockwave.h"
#include "game/AAnimatableObject.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AShield.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/TUnk80195B1C.h"
#include "game/TUnk80195D14.h"
#include "game/APlayerEntity.h"
#include "game/AMotorComponent.h"
#include "toshi/T2Allocator.h"
#include "toshi/TModel.h"
#include "toshi/TString8.h"
#include "toshi/TRef.h"
#include "toshi/TMath.h"

extern TPString8 lbl_80197038 __asm__("lbl_80197038");
extern TPString8 lbl_80196E64 __asm__("lbl_80196E64");

extern const TFLOAT lbl_80198388;

TDEFINE_CLASS_NORUNTIME(AWalkerShockwave, ANTWorldEntityAnimated, 0x10000, 1);

// The effect's model and the named animation it plays.
AWalkerShockwave::AWalkerShockwave()
    : ANTWorldEntityAnimated(lbl_80197038), m_fUnk158(-1.0f)
{
    {
        TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
        oModel->Unk7F05CBEC();
    }

    Unk7F1EB470();

    {
        TString8 sName("fx_walkershockwaveadd", TNULL);
        AModelInstance *pNewModel = lbl_801958A0->Unk7F05F25C(sName);
        m_pModel = pNewModel;
    }

    m_pModel->Unk7F05CBEC();
    Unk7F083FF4(TMatrix44::IDENTITY);
    Unk7F08461C(0);
}

AWalkerShockwave::~AWalkerShockwave()
{
    AModelInstance *pOldModel = m_pModel.Get();
    if (pOldModel) {
        m_pModel = TNULL;
        lbl_801958A0->Unk7F05F410(pOldModel);
    }

    {
        TRef<ANamedAnimationSet> oSet(m_pAnimD0->m_oUnk18.m_pNamedAnimationSet);
        oSet->Unk7F023B6C(m_pAnim);
    }

    delete m_pAnim;
}
void AWalkerShockwave::Unk7F1EB470()
{
    {
        TRef<ANamedAnimationSet> oSet(m_pAnimD0->m_oUnk18.m_pNamedAnimationSet);
    }

    m_pAnim = new TUnk7F022F6C(&lbl_80197624);

    TUnk7F023748 oVec;
    oVec.Initialise();
    oVec.m_oVec.x = 0.0f;
    oVec.m_oVec.y = 0.0f;

    {
        TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
        m_pAnim->Unk7F02322C(&lbl_80196E64, oModel->Unk7F05BBAC(), oVec);
    }

    m_pAnimD0->m_oUnk18.m_pNamedAnimationSet->Unk7F023B34(m_pAnim);
}

void AWalkerShockwave::Unk7F08461C(TINT a_iUnk)
{
    ANTWorldEntityAnimated::Unk7F08461C(a_iUnk);
    m_pModel->Unk7F05C010(a_iUnk);
}

void AWalkerShockwave::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    ANTWorldEntityAnimated::Unk7F083FF4(a_rcTransform);
    m_pModel->Unk7F05BBDC(a_rcTransform);
}

void AWalkerShockwave::Unk7F084118(const TVector4 &a_rcPosition)
{
    ANTWorldEntityAnimated::Unk7F084118(a_rcPosition);
    m_pModel->Unk7F05BEC0(a_rcPosition);
}

void AWalkerShockwave::Unk7F1EB610(ANTWorldEntity *a_pOwner, const TVector4 &a_rVec, TINT a_iUnk)
{
    m_pOwner154 = a_pOwner;
    m_fUnk158 = 0.0f;
    m_iUnk160 = a_iUnk;
    Unk7F084118(a_rVec);

    {
        TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
        TVector4 v(1.0f, 1.0f, 1.0f, 1.0f);
        oModel->m_vUnk20 = v;
    }

    {
        TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
        oModel->Unk7F05C5A0(1.0f);
    }

    {
        TRef<AModelInstance> oModel(m_pModel);
        oModel->Unk7F05C5A0(0.0f);
    }

    Unk7F08461C(1);
    m_pAnimD0->PlayAnimation(lbl_80196E64);
    m_pAnim->Unk7F0246C8(1.5f);
}

void AWalkerShockwave::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    TFLOAT fOld = m_fUnk158;
    if (fOld == -1.0f)
        return;

    TFLOAT fTime = fOld + a_fDeltaTime;
    bool bWasZero = (fOld == 0.0f);
    m_fUnk158 = fTime;
    TFLOAT fScale;

    if (fTime >= 2.0f) {
        m_fUnk158 = -1.0f;
        Unk7F08461C(0);
        m_pAnimD0->Unk7F0210AC();
        return;
    }

    if (fTime >= 1.3300000429153442f) {
        fScale = -1.0f;
        {
            TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
            oModel->Unk7F05C5A0(0.0f);
        }
    } else {
        if (fTime < 1.0f)
            fScale = fTime * 11.0f + 1.0f;
        else
            fScale = (fTime - 1.0f) * 3.0303025245666504f * 2.0f + 12.0f;

        {
            TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
            TVector4 v(fScale, fScale, 1.0f, 1.0f);
            oModel->m_vUnk20 = v;
        }

        TFLOAT fAlpha;
        if (m_fUnk158 >= 0.5f)
            fAlpha = 1.0f - (m_fUnk158 - 0.5f) * 1.2048192024230957f;
        else
            fAlpha = 1.0f;

        {
            TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
            oModel->Unk7F05C5A0(fAlpha);
        }
    }

    ANTWorldEntityAnimated::Unk7F082B5C(a_fDeltaTime);

    if (m_fUnk158 >= 0.16500000655651093f) {
        TFLOAT fVal;
        TFLOAT fBase;
        if (m_fUnk158 < 1.1649999618530273f) {
            fBase = 1.0f;
            fVal = 8.500000953674316f;
        } else {
            fVal = 4.191616535186768f;
            fBase = 9.5f;
        }
        TFLOAT fAnim = (m_fUnk158 - (m_fUnk158 >= 1.1649999618530273f ? 1.1649999618530273f : 0.16500000655651093f)) * fVal + fBase;

        TVector4 v(fAnim, fAnim, 1.0f, 1.0f);
        m_pModel->m_vUnk20 = v;

        TFLOAT fAlpha2 = 0.8500000238418579f;
        if (!(m_fUnk158 < 1.0f))
            fAlpha2 = (1.0f - (m_fUnk158 - 1.0f)) * 0.8500000238418579f;

        m_pModel->Unk7F05C5A0(fAlpha2);
    }

    if (fScale <= 0.0f)
        return;

    TVector4 vOwner = m_pOwner154->m_vTranslation;
    m_pModel->m_vUnk20 = vOwner;

    TFLOAT fRadius = fScale * 0.5f;
    TFLOAT fMin = 0.0f;
    if (!bWasZero) {
        TFLOAT fDiff = fRadius - g_pUnk80195B1C->m_pUnk10->m_fUnk00;
        if (fDiff > 0.0f)
            fMin = fDiff;
    }

    for (TINT i = 0; i <= 3; i++) {
        APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(i);
        if (!pPlayer->m_oComponents.m_pMotor->Unk15())
            continue;

        TFLOAT fDist = TVector4::DistanceXZ(pPlayer->m_vTranslation, vOwner);
        if (fRadius < fDist || fMin > fDist)
            continue;
        if (TMath::Abs(pPlayer->m_vTranslation.y - vOwner.y) > 0.10000000149011612f)
            continue;

        AShield *pShield = pPlayer->Unk7F0A5660();
        TObject *pSender = static_cast<TObject *>(m_pOwner154);
        if (pShield->Unk7F1ED4DC()) {
            if (pShield->Unk7F1ED4D4() == m_iUnk160) {
                TVector4 vDir(vOwner.x - pShield->m_vTranslation.x,
                              vOwner.y - pShield->m_vTranslation.y,
                              vOwner.z - pShield->m_vTranslation.z, 0.0f);
                vDir.Normalise();
                TVector4 vTarget = pShield->m_vTranslation + vDir * lbl_80198388;
                pShield->Unk7F084650(pSender, 0x49, &vTarget);
            }
        } else if (pShield->Unk7F1ED4D4() == m_iUnk160) {
            pShield->Unk7F084650(pSender, 0x49, &vOwner);
        }
    }
}
