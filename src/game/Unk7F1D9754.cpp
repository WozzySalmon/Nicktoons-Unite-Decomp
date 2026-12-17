// Unit 0x7F1D9754-0x7F1D9EBC: TUnk7F1D9754, the glow and ring manager (lbl_80195D48) (include/game/TUnk7F1D9410.h).
// Split from the old game/Unk7F1D9410.cpp, which held this file and its
// neighbours: each had its own "bad_alloc" in .rodata.
#include <new>
#include "toshi/TTextureFactory.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TPString8.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk7F05EF50.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMath.h"
#include "game/ARandom.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195B1C.h"
#include "game/TUnk7F1D9410.h"
#include "game/TUnk7F1DB3D8.h"
#include "game/ANTCharEntity.h"
#include "game/AWalker.h"
#include "game/AWalkerSchedule.h"
#include "game/AEnemy.h"
#include "game/APlayerEntity.h"
#include "game/AShield.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk7F063540.h"

extern T2GlobalAllocator lbl_80197624;
extern TPString8 lbl_80196FAC __asm__("lbl_80196FAC");
extern TPString8 lbl_80196FB0 __asm__("lbl_80196FB0");
extern TPString8 lbl_80196FB4 __asm__("lbl_80196FB4");
extern TPString8 lbl_80196FB8 __asm__("lbl_80196FB8");
extern TPString8 lbl_80196FBC __asm__("lbl_80196FBC");
extern TUnk8019599C *lbl_8019599C __asm__("lbl_8019599C");
extern TPString8 lbl_80197118 __asm__("lbl_80197118");
extern TPString8 lbl_80197184 __asm__("lbl_80197184");
extern TPString8 lbl_80197188 __asm__("lbl_80197188");
extern TPString8 lbl_8019718C __asm__("lbl_8019718C");
extern TPString8 lbl_80197190 __asm__("lbl_80197190");
extern TPString8 lbl_801971F4 __asm__("lbl_801971F4");
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");
void Unk7F05D374(AModelInstance *a_pModel) __asm__("Unk7F05D374__14AModelInstance");
extern const TFLOAT lbl_801984D0;
extern const TFLOAT lbl_801984C8;
TFLOAT Unk7F311380(TFLOAT a_fValue) __asm__("fn_7F311380");
extern const TFLOAT lbl_801984CC;

static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

TUnk7F1D9754::TUnk7F1D9754()
    : m_pUnk14(TNULL)
{
    for (TINT i = 4; i > 0; i--)
        m_apUnk04[i - 1] = TNULL;
}

void TUnk7F1D9754::Unk7F1D9818(TINT a_iKey)
{
    TUnk7F1D9EBC *pGlow = Unk7F1D9D60(a_iKey);
    if (pGlow == TNULL) {
        pGlow = Unk7F1D9CE4();
        if (pGlow != TNULL)
            pGlow->Unk7F1DA1A4(a_iKey);
    } else {
        pGlow->Unk7F1DA2C8();
    }
}

void TUnk7F1D9754::Unk7F1D9870(TINT a_iKey)
{
    Unk7F1D9898(a_iKey, 2, 0);
}

void TUnk7F1D9754::Unk7F1D9898(TINT a_iKey, TINT a_iRow, TINT a_bUnk)
{
    TUnk7F1DA5E4 *pRing = Unk7F1D9DA0(a_iKey, a_iRow);
    if (pRing == TNULL) {
        pRing = Unk7F1D9D18(a_iRow);
        if (pRing != TNULL) {
            if (m_apUnk04[a_iRow] == TNULL) {
                TPString8 aNames[4] = {lbl_80196FB8, lbl_80196FB0, lbl_80196FBC, lbl_80196FB4};
                AParticleSystemGeneric *pSystem = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                    aNames[a_iRow], TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                if (pSystem != TNULL)
                    m_apUnk04[a_iRow] = pSystem->GetEmitter(aNames[a_iRow]);
            }
            if (m_pUnk14 == TNULL) {
                AParticleSystemGeneric *pSystem = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                    lbl_80196FAC, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                if (pSystem != TNULL)
                    m_pUnk14 = pSystem->GetEmitter(lbl_80196FAC);
            }
            if (m_apUnk04[a_iRow] != TNULL && m_pUnk14 != TNULL) {
                AParticle *pUnk1;
                AParticle *pUnk2;
                AParticle *pUnk3;
                pUnk1 = m_pUnk14->Unk7F233D80();
                pUnk2 = m_apUnk04[a_iRow]->Unk7F233D80();
                pUnk3 = m_apUnk04[a_iRow]->Unk7F233D80();
                if (pUnk1 == TNULL || pUnk2 == TNULL || pUnk3 == TNULL) {
                    if (pUnk1 != TNULL)
                        pUnk1->Reset();
                    if (pUnk2 != TNULL)
                        pUnk2->Reset();
                    if (pUnk3 != TNULL)
                        pUnk3->Reset();
                } else {
                    pRing->Unk7F1DA6C0(a_iKey, pUnk1, pUnk2, pUnk3,
                                       a_bUnk != 0 ? lbl_8019599C->m_pUnk34->m_fUnk0C : 1.0f);
                }
            }
        }
    } else {
        pRing->Unk7F1DA7D0();
    }
}

void TUnk7F1D9754::Unk7F1D9B38(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < 6; i++)
        m_aGlows[i].Unk7F1DA328(a_fDeltaTime);
    for (TINT i = 0; i < 4; i++) {
        TBOOL bActive = TFALSE;
        for (TINT j = 0; j < 4; j++) {
            if (m_aRings[i][j].Unk7F1DA820(a_fDeltaTime))
                bActive = TTRUE;
        }
        if (!bActive && m_apUnk04[i] != TNULL) {
            m_apUnk04[i]->m_pUnkC->m_pUnk0->Unk7F22CF78();
            m_apUnk04[i] = TNULL;
        }
    }
    if (m_pUnk14 != TNULL) {
        TBOOL bInUse = TFALSE;
        for (TINT j = 0; j < 4; j++) {
            if (m_apUnk04[j] != TNULL) {
                bInUse = TTRUE;
                break;
            }
        }
        if (!bInUse) {
            m_pUnk14->m_pUnkC->m_pUnk0->Unk7F22CF78();
            m_pUnk14 = TNULL;
        }
    }
}

void TUnk7F1D9754::Unk7F1D9C68()
{
    for (TINT i = 0; i < 6; i++)
        m_aGlows[i].Unk7F1DA56C();
    for (TINT i = 0; i < 4; i++) {
        for (TINT j = 0; j < 4; j++)
            m_aRings[i][j].Unk7F1DAA84();
    }
}

TUnk7F1D9EBC *TUnk7F1D9754::Unk7F1D9CE4()
{
    TUnk7F1D9EBC *pGlow = m_aGlows;
    for (TINT i = 0; i < 6; i++, pGlow++) {
        if (pGlow->m_fTimer <= 0.0f)
            return pGlow;
    }
    return TNULL;
}

TUnk7F1DA5E4 *TUnk7F1D9754::Unk7F1D9D18(TINT a_iRow)
{
    for (TINT i = 0; i < 4; i++) {
        if (m_aRings[a_iRow][i].GetTimer() <= 0.0f)
            return &m_aRings[a_iRow][i];
    }
    return TNULL;
}

TUnk7F1D9EBC *TUnk7F1D9754::Unk7F1D9D60(TINT a_iKey)
{
    TUnk7F1D9EBC *pGlow = m_aGlows;
    for (TINT i = 0; i < 6; i++, pGlow++) {
        if (!(pGlow->m_fTimer <= 0.0f) && a_iKey == pGlow->m_iKey)
            return pGlow;
    }
    return TNULL;
}

TUnk7F1DA5E4 *TUnk7F1D9754::Unk7F1D9DA0(TINT a_iKey, TINT a_iRow)
{
    for (TINT i = 0; i < 4; i++) {
        if (!(m_aRings[a_iRow][i].m_fTimer <= 0.0f) && a_iKey == m_aRings[a_iRow][i].m_iKey)
            return &m_aRings[a_iRow][i];
    }
    return TNULL;
}

TUnk7F1D9754::~TUnk7F1D9754() {}

// Stand-in for the constant of a function stripped from the retail build.
static TSTRIPPED TFLOAT Unk7F1D9754_StrippedMinusOne() { return -1.0f; }
