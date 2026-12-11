// Unit 0x7F1DB0E0-0x7F1DB2C4: TUnk7F1DB0E0, the pulsing particle effect (include/game/TUnk7F1D9410.h).
// Split from the old game/Unk7F1D9410.cpp, which held this file and its
// neighbours: each had its own "bad_alloc" in .rodata.
#include <new>
#include "toshi/TRenderName.h"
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

extern const TFLOAT lbl_8009AC5C;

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

TUnk7F1DB0E0::TUnk7F1DB0E0(TFLOAT a_fMin, TFLOAT a_fMax, const TPString8 &a_rName, TFLOAT a_fPeriod)
    : TUnk7F1DAB10(a_fMin, a_fMax, a_rName)
{
    m_fPeriod = a_fPeriod * 0.5f;
    m_fPhase = a_fPeriod * 0.25f;
}

void TUnk7F1DB0E0::Init(const TVector4 &a_rPosition, const TVector4 &a_rDirection)
{
    TUnk7F1DAB10::Init(a_rPosition, a_rDirection, 0);
    m_fPhase = m_fPeriod * 0.5f;
}

void TUnk7F1DB0E0::Update(TFLOAT a_fDeltaTime)
{
    TFLOAT fPeriod = m_fPeriod;
    TFLOAT fPhase = m_fPhase + a_fDeltaTime;
    m_fPhase = fPhase;
    if (!(2.0f * fPeriod > fPhase)) {
        TFLOAT fWrapped = fPhase;
        do {
            fWrapped -= 2.0f * fPeriod;
        } while (2.0f * fPeriod <= fWrapped);
        m_fPhase = fWrapped;
    }
    TFLOAT fScale;
    if (!(m_fPeriod < m_fPhase))
        fScale = (m_fMax - m_fMin) * (m_fPhase / m_fPeriod) + m_fMin;
    else
        fScale = (m_fMax - m_fMin) * (1.0f - (m_fPhase / m_fPeriod - 1.0f)) + m_fMin;
    m_pParticle->m_fUnk5C = fScale;
}
