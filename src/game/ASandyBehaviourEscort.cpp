// Unit 0x7F0B48CC-0x7F0B56B0 (was game/Unk7F0B48CC.cpp):
// ASandyBehaviourEscort (include/game/ASandyBehaviourEscort.h).

#include <new>
#include "game/ASandyBehaviourEscort.h"
#include "game/AAINavigator.h"
#include "game/AAISchedule.h"
#include "game/ANavigatingComponent.h"
#include "game/ANTCharEntity.h"
#include "game/ARandom.h"
#include "game/ASandy.h"
#include "game/TUnk7F1B93D4.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195D48.h"
#include "game/AAnimationBreakpointParticles.h"
#include "toshi/TMath.h"

// Stand-ins defined here so that only this unit emits their strings.
inline const TCHAR *ASandyBehaviourEscort::UnkStripped1() { return ""; }
inline const TCHAR *ASandyBehaviourEscort::UnkStripped2() { return "Sandy"; }
inline const TCHAR *ASandyBehaviourEscort::UnkStripped3() { return "[ERROR] %s is to long, needs to be less then %d characters\n"; }
inline const TCHAR *ASandyBehaviourEscort::UnkStripped4() { return "TTextureFactoryHAL"; }
inline const TCHAR *ASandyBehaviourEscort::UnkStripped5() { return "TTextureResourceHAL"; }
inline TINT ASandyBehaviourEscort::UnkStripped6() { return 0; }

// Free helpers in other units.
TBOOL Unk7F077700(TINT a_iType) __asm__("fn_7F077700");
TINT Unk7F0768D4(TINT a_iType) __asm__("fn_7F0768D4");
void Unk7F28F824(const TVector4 &a_rcA, const TVector4 &a_rcB, const TVector4 &a_rcC, TFLOAT *a_pfOut) __asm__("fn_7F28F824");
extern const TFLOAT lbl_801984C8;
extern TFLOAT lbl_80195A90 __asm__("lbl_80195A90");
extern TPString8 lbl_80196FC0 __asm__("lbl_80196FC0");

TDEFINE_CLASS(ASandyBehaviourEscort, AAIBehaviour, 0x10000, 16);

ASandyBehaviourEscort::ASandyBehaviourEscort()
{
    m_pUnkE0 = TNULL;
    m_fUnkE4 = -1.0f;
    m_fUnkE8 = -1.0f;
    m_iUnkEC = 1;
    m_iUnkF0 = 0;
    m_iUnkF4 = 1;
}

ASandyBehaviourEscort::~ASandyBehaviourEscort() {}

void ASandyBehaviourEscort::Unk9(TFLOAT a_fDeltaTime)
{
    if (!(m_fUnkE8 <= 0.0f))
        m_fUnkE8 -= a_fDeltaTime;
}

void ASandyBehaviourEscort::Unk7F1B7760()
{
    if (((ANTCharEntity *)m_pUnk0C)->Unk7F084688() != 0)
        return;
    if (m_fUnkE8 > 0.0f)
        return;
    if (m_pUnk0C == TNULL)
        return;
    TClass *pSandyClass = &ASandy::ms_oClass;
    if (((ANTCharEntity *)m_pUnk0C)->GetClass()->IsA(pSandyClass) != TFALSE &&
        ((ASandy *)m_pUnk0C)->Unk7F0A95A0() != 0)
        return;
    if (m_pUnkC8 == TNULL)
        return;

    TFLOAT fDX = ((ANTCharEntity *)m_pUnkC8)->m_vTranslation.x -
                 ((ANTCharEntity *)m_pUnk0C)->m_vTranslation.x;
    TFLOAT fDZ = ((ANTCharEntity *)m_pUnkC8)->m_vTranslation.z -
                 ((ANTCharEntity *)m_pUnk0C)->m_vTranslation.z;
    if (!(fDX * fDX + fDZ * fDZ > lbl_80195A90 * lbl_80195A90)) {
        if (m_iUnkEC != TNULL)
            return;
        if (static_cast<TUnk7F1B93D4 *>(m_pUnkC8)->m_pUnkDC != TNULL) {
            TINT iZero = 0;
            TINT aiUnk[2];
            aiUnk[0] = iZero;
            aiUnk[1] = iZero;
            static_cast<TUnk7F1B93D4 *>(m_pUnkC8)->m_pUnkDC->Unk7F08467C(m_pUnkC8, aiUnk);
        }
        m_pUnkE0 = m_pUnkC8;
        m_pUnkC8 = static_cast<TUnk7F1B93D4 *>(m_pUnkC8)->m_pUnkD8;
        if (m_pUnkC8 == TNULL) {
            ((ANTCharEntity *)m_pUnk0C)->FindComponent<AAISchedule>()->Unk7F1C1548(1);
            return;
        }
    }
    if (m_iUnkEC == TNULL && Unk7F0B558C() == 0) {
        AAINavigator *pNav = (AAINavigator *)((ANTCharEntity *)m_pUnk0C)->m_oComponents.m_pNavigator;
        if (pNav->Unk7F1BD1FC(((ANTCharEntity *)m_pUnkC8)->m_vTranslation, TNULL, 0.01f, 0) == 0) {
            ((ANTCharEntity *)m_pUnk0C)->FindComponent<AAISchedule>()->Unk7F1C1548(0x77);
            return;
        }
        ((ANTCharEntity *)m_pUnk0C)->FindComponent<AAISchedule>()->Unk7F1C1548(0x78);
        m_fUnkE8 = 1.0f;
    }

}

TBOOL ASandyBehaviourEscort::Unk7F1B9C20(TINT a_iArg1, TINT a_iArg2)
{
    switch (a_iArg1) {
    case 0x77:
        ((ANTCharEntity *)m_pUnk0C)->Unk7F084810(1, -1.0f);
        return TTRUE;
    case 0x78:
        ((ANTCharEntity *)m_pUnk0C)->Unk7F084810(0x6C, -1.0f);
        return TTRUE;
    case 0x79:
        ((ANTCharEntity *)m_pUnk0C)->Unk7F084810(0xE, -1.0f);
        return TTRUE;
    }
    return TFALSE;
}

void ASandyBehaviourEscort::Unk7F1B88AC(TObject *a_pSender, TINT a_iId, const TVector4 &a_rcUnk)
{
    if (Unk7F077700(a_iId) && m_iUnkF0 == 0) {
        if (((ANTCharEntity *)m_pUnk0C)->m_ucUnkB8 & 0x10)
            ((ANTCharEntity *)m_pUnk0C)->FindComponent<AAISchedule>()->Unk7F1C1548(0x79);
        ANTCharEntity *pOwner = (ANTCharEntity *)m_pUnk0C;
        if (!(pOwner->m_fUnk178 > 0.0f)) {
            TVector4 vec = a_rcUnk - pOwner->m_vTranslation;
            vec.NormaliseXZ();
            TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196FC0, pOwner->Unk7F0847A8(), vec, TTRUE);
            TUnk80195D48::ms_pSingleton->Unk7F1D9870(pOwner);
            pOwner->Unk7F07DA44(-Unk7F0768D4(a_iId));
        }
        if (((ANTCharEntity *)m_pUnk0C)->Unk7F084688() && ((ANTCharEntity *)m_pUnk0C)->Unk7F084624() != 0x83) {
            ((ANTCharEntity *)m_pUnk0C)->FindComponent<AAISchedule>()->Unk7F1C1548(7);
            ((ANTCharEntity *)m_pUnk0C)->Unk7F084690();
        }
    }
}

void ASandyBehaviourEscort::Unk7F1B7740(TINT a_iUnk, void *a_pUnk) {}

TBOOL ASandyBehaviourEscort::Unk7F0B5194(TVector4 &a_rOut)
{
    if (m_pUnkC8 == TNULL)
        return TFALSE;

    if (!(m_fUnkE4 >= 0.0f)) {
        if (m_pUnkE0 != TNULL) {
            Unk7F28F824(((ANTCharEntity *)m_pUnk0C)->m_vTranslation,
                        ((ANTCharEntity *)m_pUnkE0)->m_vTranslation,
                        ((ANTCharEntity *)m_pUnkC8)->m_vTranslation, &m_fUnkE4);
            m_fUnkE4 = TMath::Max(m_fUnkE4, 0.0f);
        } else {
            m_fUnkE4 = 0.0f;
        }
    }

    TVector4 vec;
    Unk7F0B53A8(vec);
    TFLOAT fMax = lbl_801984C8;
    TFLOAT fMin = -fMax;
    TVector4 dir = TVector4::VEC_POSX;
    dir.RotateY(fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat());
    dir *= TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk08;
    a_rOut = vec + dir;
    return TTRUE;
}

TBOOL ASandyBehaviourEscort::Unk7F0B53A8(TVector4 &a_rOut)
{
    if (m_pUnkC8 == TNULL)
        return TFALSE;
    if (m_pUnkE0 != TNULL) {
        ANTWorldEntity *pTarget = m_pUnkC8;
        ANTWorldEntity *pPrev = (ANTWorldEntity *)m_pUnkE0;
        TVector4 vDiff = pTarget->m_vTranslation - pPrev->m_vTranslation;
        a_rOut = pPrev->m_vTranslation + vDiff * m_fUnkE4;
    } else {
        a_rOut = ((ANTCharEntity *)m_pUnkC8)->m_vTranslation;
    }
    return TTRUE;
}

void ASandyBehaviourEscort::Unk7F0B5524()
{
    m_fUnkE4 = -1.0f;
}

TBOOL ASandyBehaviourEscort::Unk7F0B5534()
{
    TFLOAT f = TUnk80195D14::ms_pSingleton->Unk7F1C6710(
        ((ANTCharEntity *)m_pUnk0C)->m_vTranslation, 1);
    return f >= TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk0C * 1.1f;
}

TBOOL ASandyBehaviourEscort::Unk7F0B558C()
{
    return TFALSE;
}

void *ASandyBehaviourEscort::Unk7F0B5594()
{
    return (void *)m_iUnkEC;
}

void ASandyBehaviourEscort::Unk7F0B559C()
{
    m_iUnkEC = TNULL;
}

void ASandyBehaviourEscort::Unk7F0B55A8()
{
    if (m_iUnkEC == TNULL)
        m_iUnkEC = 1;
}
