// Unit 0x7F14562C-0x7F14644C: APickupMega, the parent of the mega health and
// power pickups. Its seven locator rays are fed by the pooled string name and
// orbit the pickup with a timer.

#include <new>
#include "toshi/TRenderName.h" // its inline SetName puts "[ERROR] ..." in .rodata
#include "toshi/TRef.h"
#include "toshi/TPString8.h"
#include "toshi/TModel.h"
#include "game/APickupMega.h"
#include "game/ATimmyWeapon.h"
#include "game/ANamedAnimationSet.h"
#include "game/AModelInstance.h"
#include "game/AWeaponGhostFist.h"

extern TPString8 g_strIdle __asm__("g_strAnimLoop");

TDEFINE_CLASS_NORUNTIME(APickupMega, APickupSphere, 0x10000, 1);

// A .sdata2 constant defined at the end of the unit: the constructor loads
// it because its value is not known there.
extern const TFLOAT g_fMegaGlowPeriod;

APickupMega::APickupMega(TINT a_iUnk04, const TString8 &a_rStr1, const TString8 &a_rStr2,
                         const TVector4 &a_rVector, TPString8 *a_pStr, const TString8 &a_rStr3,
                         TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3)
    : APickupSphere(a_iUnk04, a_rStr1, a_rStr2,
                    TString8("", TNULL),
                    a_rVector, a_f1, a_f2, a_f3, 0.75f,
                    g_fTwoPi * 0.167f, g_fTwoPi * 0.167f,
                    g_fTwoPi * 0.1f, g_fTwoPi * -0.12f),
      m_pAnimatable(TNULL), m_pAnimation(TNULL)
{
    m_fGlowTime = 0.0f;

    AAnimatableObjectManagerView *pStrings = AAnimatableObjectManagerView::ms_pSingleton;
    void *pFound = pStrings->FindType(a_pStr);
    if (pFound == TNULL) {
        const TCHAR *szName = a_pStr->GetString8().m_pBuffer;
        m_pAnimatable = pStrings->CreateObjectFromModel(szName, 0, 0);
    } else {
        m_pAnimatable = pStrings->CreateObjectFromType(pFound, 0, 0);
    }

    m_pAnimatable->GetModelRef()->SetMatrix(TMatrix44::IDENTITY);
    m_pAnimatable->GetModelRef()->m_iFlags |= 0x10;
    m_pAnimatable->GetModelRef()->SetVisible(1);
    m_pAnimatable->GetModelRef()->SetBlendModeAlpha();
    CreateAnimations();

    for (TINT i = 0; i < 7; i++) {
        TString8 sLocator;
        sLocator.Format("locator_0%d", i + 1);
        AStaticMesh *pBones = &m_oStaticMesh;
        TINT iBone;
        {
            TString8 sName(sLocator.m_pBuffer, 0);
            iBone = pBones->m_pModelInstance->GetBone(sName);
        }
        m_aGlows[i].CreateGlow(a_rStr3, pBones, iBone, g_fMegaGlowPeriod * (TFLOAT)i * (1.0f / 7.0f));
    }
}

void APickupMega::OnVisibilityChanged(TBOOL a_bOn)
{
    if (IsVisible()) {
        APickupSphere::OnVisibilityChanged(a_bOn);
        if (a_bOn)
            m_pAnimatable->PlayAnimation(g_strIdle);
        else
            m_pAnimatable->KillAllAnimations();
    }
}

APickupMega::~APickupMega()
{
    if (m_pAnimatable) {
        m_pAnimatable->m_oAnimations.GetNamedAnimationSet()->RemoveAnimation(m_pAnimation);
        AAnimatableObjectManagerView::ms_pSingleton->DestroyObject(m_pAnimatable);
    }
    delete m_pAnimation;

}

void APickupMega::CreateAnimations()
{
    ANamedAnimationSet *pSet = m_pAnimatable->m_oAnimations.GetNamedAnimationSet();
    m_pAnimation = new ANamedAnimation(&g_oGlobalAllocator);

    ANamedAnimationSettings oVec;
    oVec.m_iUnk10 = 1;
    m_pAnimation->Create(&g_strIdle, m_pAnimatable->GetModelRef()->GetSkeleton(), oVec);
    pSet->AddAnimation(m_pAnimation);
}

void APickupMega::SetPosition(const TVector4 &a_rcPosition)
{
    APickupSphere::SetPosition(a_rcPosition);
    m_pAnimatable->GetModelRef()->SetPosition(m_vTranslation);
    for (TINT i = 0; i < 7; i++)
        m_aGlows[i].FollowBone();
}

void APickupMega::OnCollected()
{
    APickupSphere::OnCollected();
}

void APickupMega::Activate()
{
    APickupSphere::Activate();
    m_pAnimatable->PlayAnimation(g_strIdle);
    m_pAnimatable->SetVisible(1);
    for (TINT i = 0; i < 7; i++)
        m_aGlows[i].SetVisible(1);
}

void APickupMega::Deactivate()
{
    APickupSphere::Deactivate();
    m_pAnimatable->KillAllAnimations();
    m_pAnimatable->SetVisible(0);
    for (TINT i = 0; i < 7; i++)
        m_aGlows[i].SetVisible(0);
}

void APickupMega::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iFrozen == 0 && ((m_ucEntityBits & 0x10) != 0 || m_iPickupState == 2 || m_iPickupState == 4)) {
        APickupSphere::Tick(a_fDeltaTime);
        m_pAnimatable->GetModelRef()->SetPosition(m_vTranslation);
        m_pAnimatable->Update(a_fDeltaTime);
        m_fGlowTime += a_fDeltaTime;
        if (g_fMegaGlowPeriod <= m_fGlowTime)
            m_fGlowTime -= g_fMegaGlowPeriod;
        for (TINT i = 0; i < 7; i++)
            m_aGlows[i].UpdateGlow(m_fGlowTime);
    }
}

void APickupMega::PreRenderUpdate()
{
    APickupSphere::PreRenderUpdate();
    if (m_ucEntityBits & 0x10) m_pAnimatable->GetModelRef()->UpdateBillboard();
}

void APickupMega::SetPickupFrozen(TINT a_iUnk)
{
    APickupSphere::SetPickupFrozen(a_iUnk);
    TBOOL bUnk = (m_iPickupState != 4 && m_iPickupState != 1);
    if (bUnk) {
        TINT iFlag = a_iUnk ^ 1;
        m_pAnimatable->SetVisible(iFlag);
        for (TINT i = 0; i < 7; i++)
            m_aGlows[i].SetVisible(iFlag);
        m_pAnimatable->KillAllAnimations();
        if (a_iUnk == 0)
            m_pAnimatable->PlayAnimation(g_strIdle);
    }
}

const TFLOAT g_fMegaGlowPeriod = 2.0f;
