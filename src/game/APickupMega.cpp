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

extern TPString8 g_strIdle __asm__("lbl_80196E60");

TDEFINE_CLASS_NORUNTIME(APickupMega, APickupSphere, 0x10000, 1);

// A .sdata2 constant defined at the end of the unit: the constructor loads
// it because its value is not known there.
extern const TFLOAT lbl_80197FA8;

APickupMega::APickupMega(TINT a_iUnk04, const TString8 &a_rStr1, const TString8 &a_rStr2,
                         const TVector4 &a_rVector, TPString8 *a_pStr, const TString8 &a_rStr3,
                         TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3)
    : APickupSphere(a_iUnk04, a_rStr1, a_rStr2,
                    TString8("", TNULL),
                    a_rVector, a_f1, a_f2, a_f3, 0.75f,
                    lbl_801984D0 * 0.167f, lbl_801984D0 * 0.167f,
                    lbl_801984D0 * 0.1f, lbl_801984D0 * -0.12f),
      m_pUnk240(TNULL), m_pUnk244(TNULL)
{
    m_fUnk2D4 = 0.0f;

    AAnimatableObjectManagerView *pStrings = AAnimatableObjectManagerView::ms_pSingleton;
    void *pFound = pStrings->FindType(a_pStr);
    if (pFound == TNULL) {
        const TCHAR *szName = a_pStr->GetString8().m_pBuffer;
        m_pUnk240 = pStrings->CreateObjectFromModel(szName, 0, 0);
    } else {
        m_pUnk240 = pStrings->CreateObjectFromType(pFound, 0, 0);
    }

    m_pUnk240->GetModelRef()->SetMatrix(TMatrix44::IDENTITY);
    m_pUnk240->GetModelRef()->m_uiUnk14 |= 0x10;
    m_pUnk240->GetModelRef()->SetVisible(1);
    m_pUnk240->GetModelRef()->SetBlendModeAlpha();
    CreateAnimations();

    for (TINT i = 0; i < 7; i++) {
        TString8 sLocator;
        sLocator.Format("locator_0%d", i + 1);
        AStaticMesh *pBones = &m_oUnkD0;
        TINT iBone;
        {
            TString8 sName(sLocator.m_pBuffer, 0);
            iBone = pBones->m_pUnk2C->GetBone(sName);
        }
        m_aUnk248[i].CreateGlow(a_rStr3, pBones, iBone, lbl_80197FA8 * (TFLOAT)i * (1.0f / 7.0f));
    }
}

void APickupMega::OnVisibilityChanged(TBOOL a_bOn)
{
    if (IsVisible()) {
        APickupSphere::OnVisibilityChanged(a_bOn);
        if (a_bOn)
            m_pUnk240->PlayAnimation(g_strIdle);
        else
            m_pUnk240->KillAllAnimations();
    }
}

APickupMega::~APickupMega()
{
    if (m_pUnk240) {
        m_pUnk240->m_oUnk18.GetNamedAnimationSet()->RemoveAnimation(m_pUnk244);
        AAnimatableObjectManagerView::ms_pSingleton->DestroyObject(m_pUnk240);
    }
    delete m_pUnk244;

}

void APickupMega::CreateAnimations()
{
    ANamedAnimationSet *pSet = m_pUnk240->m_oUnk18.GetNamedAnimationSet();
    m_pUnk244 = new ANamedAnimation(&lbl_80197624);

    ANamedAnimationSettings oVec;
    oVec.m_iUnk10 = 1;
    m_pUnk244->Create(&g_strIdle, m_pUnk240->GetModelRef()->GetSkeleton(), oVec);
    pSet->AddAnimation(m_pUnk244);
}

void APickupMega::SetPosition(const TVector4 &a_rcPosition)
{
    APickupSphere::SetPosition(a_rcPosition);
    m_pUnk240->GetModelRef()->SetPosition(m_vTranslation);
    for (TINT i = 0; i < 7; i++)
        m_aUnk248[i].FollowBone();
}

void APickupMega::OnCollected()
{
    APickupSphere::OnCollected();
}

void APickupMega::Activate()
{
    APickupSphere::Activate();
    m_pUnk240->PlayAnimation(g_strIdle);
    m_pUnk240->SetVisible(1);
    for (TINT i = 0; i < 7; i++)
        m_aUnk248[i].SetVisible(1);
}

void APickupMega::Deactivate()
{
    APickupSphere::Deactivate();
    m_pUnk240->KillAllAnimations();
    m_pUnk240->SetVisible(0);
    for (TINT i = 0; i < 7; i++)
        m_aUnk248[i].SetVisible(0);
}

void APickupMega::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iUnk158 == 0 && ((m_ucUnkB8 & 0x10) != 0 || m_iUnk130 == 2 || m_iUnk130 == 4)) {
        APickupSphere::Tick(a_fDeltaTime);
        m_pUnk240->GetModelRef()->SetPosition(m_vTranslation);
        m_pUnk240->Update(a_fDeltaTime);
        m_fUnk2D4 += a_fDeltaTime;
        if (lbl_80197FA8 <= m_fUnk2D4)
            m_fUnk2D4 -= lbl_80197FA8;
        for (TINT i = 0; i < 7; i++)
            m_aUnk248[i].UpdateGlow(m_fUnk2D4);
    }
}

void APickupMega::PreRenderUpdate()
{
    APickupSphere::PreRenderUpdate();
    if (m_ucUnkB8 & 0x10) m_pUnk240->GetModelRef()->UpdateBillboard();
}

void APickupMega::SetPickupFrozen(TINT a_iUnk)
{
    APickupSphere::SetPickupFrozen(a_iUnk);
    TBOOL bUnk = (m_iUnk130 != 4 && m_iUnk130 != 1);
    if (bUnk) {
        TINT iFlag = a_iUnk ^ 1;
        m_pUnk240->SetVisible(iFlag);
        for (TINT i = 0; i < 7; i++)
            m_aUnk248[i].SetVisible(iFlag);
        m_pUnk240->KillAllAnimations();
        if (a_iUnk == 0)
            m_pUnk240->PlayAnimation(g_strIdle);
    }
}

const TFLOAT lbl_80197FA8 = 2.0f;
