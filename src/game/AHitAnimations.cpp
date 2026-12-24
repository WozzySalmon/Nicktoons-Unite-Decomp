// Unit 0x7F0C4D80-0x7F0C5534: AHitAnimations (include/game/AHitAnimations.h), the
// knock-back and knock-down animations of an enemy, and the animation names
// it uses. The old game/AEnemyManager.cpp held this and the enemy pool
// (game/AEnemyManager.cpp); each has its own "bad_alloc" in .rodata.

#include <new>
#include "game/AHitAnimations.h"
#include "game/AAnimatableObject.h"
#include "game/AEnemy.h"
#include "game/AMotorComponent.h"
#include "toshi/TUtil.h"

// The names of the parts, in the order of the original's .bss
// (0x80127D24..0x80127DD0).
TPString8Static g_strKnockDownBack("knock_down_back");
TPString8Static g_strKnockDownBackStart("knock_down_back_start");
TPString8Static g_strKnockDownBackApex("knock_down_back_apex");
TPString8Static g_strKnockDownBackEnd("knock_down_back_end");
TPString8Static g_strKnockDownBackStand("knock_down_back_stand");
TPString8Static g_strKnockBack("knock_back");
TPString8Static g_strKnockBackStand("knock_back_stand");
TPString8Static g_strKnockDownForwardStart("knock_down_forward_start");
TPString8Static g_strKnockDownForwardApex("knock_down_forward_apex");
TPString8Static g_strKnockDownForwardEnd("knock_down_forward_end");
TPString8Static g_strKnockDownForwardStand("knock_down_forward_stand");
TPString8Static g_strKnockDownForward("knock_down_forward");
TPString8Static g_strKnockForward("knock_forward");
TPString8Static g_strKnockForwardStand("knock_forward_stand");

// The set of animation lists for each side and kind (lbl_80195AE4).
extern TUnk7F0C4D80Set **lbl_80195AE4[2] __asm__("lbl_80195AE4");
// The marker Select leaves in a slot it has looked at and found nothing for.
extern AHitAnimationNames lbl_8005DAF0 __asm__("lbl_8005DAF0");

AHitAnimations::AHitAnimations(AEnemy *a_pOwner)
{
    m_pOwner = a_pOwner;
    m_iUnk20 = -1;
    m_iUnk24 = -1;
    m_iUnk28 = 0;
    m_iUnk2C = 0;
    TUtil::MemClear(m_apAnims, 0x18);
}

void AHitAnimations::Start(TINT a_iKind, TINT a_iSide)
{
    if (m_pOwner->m_oComponents.m_pMotor->IsOnGround()) {
        m_iUnk20 = a_iKind;
        m_iUnk28 = 0;
        m_iUnk24 = a_iSide;
        m_iUnk2C = 0;
        TINT iMirrored;
        Find(a_iKind, a_iSide, &iMirrored);
        if (iMirrored == 1) {
            TVector4 vFacing = m_pOwner->m_oComponents.m_pMotor->GetFacing();
            vFacing.Negate3();
            m_pOwner->m_oComponents.m_pMotor->SetFacing(vFacing);
        }
        m_iUnk1C = 0;
        Play();
        m_iUnk28 = 1;
    }
}

void AHitAnimations::Stop()
{
    m_iUnk28 = 0;
}

void AHitAnimations::Update(TFLOAT a_fDeltaTime)
{
    if (m_iUnk28 == 0)
        return;
    if (m_apAnims[m_iUnk24][m_iUnk20]->m_iCount <= m_iUnk1C) {
        m_iUnk28 = 0;
        ANTCharEntity &rChar = *m_pOwner;
        rChar.m_iUnk280 = 0;
        return;
    }
    if (m_pOwner->m_pAnimD0 == TNULL)
        return;
    if (GetEnded() != 1)
        return;
    m_iUnk1C = m_iUnk1C + 1;
    Play();
    if (m_apAnims[m_iUnk24][m_iUnk20]->m_iCount > m_iUnk1C)
        return;
    m_iUnk28 = 0;
    ANTCharEntity &rChar = *m_pOwner;
    rChar.m_iUnk280 = 0;
}

TBOOL AHitAnimations::IsDone()
{
    TBOOL bDone = TFALSE;
    if (m_iUnk28 != 0)
        bDone = m_apAnims[m_iUnk24][m_iUnk20]->m_iUnk08 == 0;
    return bDone;
}

TBOOL AHitAnimations::Find(TINT a_iKind, TINT a_iSide, TINT *a_piMirrored)
{
    if (Select(a_iKind, a_iSide)) {
        *a_piMirrored = 0;
        // (The original returns Select's own result here: r3 is left alone.)
    } else {
        *a_piMirrored = 1;
        return Select(a_iKind, (a_iSide + 1) % 2);
    }
}

TBOOL AHitAnimations::Select(TINT a_iKind, TINT a_iSide)
{
    if (m_apAnims[a_iSide][a_iKind] != TNULL)
        return TTRUE;
    m_apAnims[a_iSide][a_iKind] = &lbl_8005DAF0;
    AAnimatableObject *pAnim = m_pOwner->m_pAnimD0;
    if (pAnim != TNULL) {
        TUnk7F0C4D80Set *pSet = lbl_80195AE4[a_iSide][a_iKind];
        TINT iFound = -1;
        if (pSet != TNULL) {
            for (TINT i = 0; i < pSet->m_iCount; i++) {
                AHitAnimationNames *pAnims = pSet->m_ppAnims[i];
                TBOOL bAll = TTRUE;
                for (TINT j = 0; j < pAnims->m_iCount; j++) {
                    TPString8Static **ppName = &pAnims->m_ppNames[j];
                    if (!pAnim->HasAnimation((*ppName)->m_oString))
                        bAll = TFALSE;
                }
                if (bAll == TTRUE && iFound == -1)
                    iFound = i;
            }
            if (iFound != -1) {
                m_apAnims[a_iSide][a_iKind] = pSet->m_ppAnims[iFound];
                return TTRUE;
            }
        }
    }
    return TFALSE;
}

void AHitAnimations::Play()
{
    AHitAnimationNames *pAnims = m_apAnims[m_iUnk24][m_iUnk20];
    if (pAnims->m_iCount > m_iUnk1C) {
        m_pOwner->m_pAnimD0->PlayAnimation(pAnims->m_ppNames[m_iUnk1C]->m_oString);
        m_iUnk2C = 0;
    }
}

TINT AHitAnimations::GetEnded()
{
    return m_iUnk2C;
}

void AHitAnimations::OnAnimationEnded(const TPString8 &a_rName)
{
    if (m_iUnk28 == 0)
        return;
    if (m_apAnims[m_iUnk24][m_iUnk20]->m_ppNames[m_iUnk1C]->m_oString == a_rName)
        m_iUnk2C = 1;
}
