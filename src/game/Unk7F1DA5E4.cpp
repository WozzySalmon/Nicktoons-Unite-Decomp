// Unit 0x7F1DA5E4-0x7F1DAB10: TUnk7F1DA5E4, a ring (include/game/TUnk7F1D9410.h).
// Split from the old game/Unk7F1D9410.cpp, which held this file and its
// neighbours: each had its own "bad_alloc" in .rodata.
#include <new>
// The original's .rodata has this header's "[ERROR] %s is to long..." and
// its two HAL class names right after "bad_alloc".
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

// Sets a particle's rotation: with flag 0x1 only the angle about z, with
// flag 0x4 none of it. The angles are arguments, so the caller loads the
// 0.0f before the flag tests.
static inline void SetRotation(AParticle *a_pParticle, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ)
{
    TUINT32 uiFlags = a_pParticle->m_uiUnk68;
    if (uiFlags & 0x1) {
        a_pParticle->m_vUnk40.z = a_fZ;
    } else if (!(uiFlags & 0x4)) {
        a_pParticle->m_vUnk40.x = a_fX;
        a_pParticle->m_vUnk40.y = a_fY;
        a_pParticle->m_vUnk40.z = a_fZ;
    }
}

TUnk7F1DA5E4::TUnk7F1DA5E4()
    : m_fTimer(0.0f)
    , m_oUnk1C(0.0f)
    , m_oUnk60(0.0f)
{
    for (TINT i = 2; i >= 0; i--)
        m_apUnk04[i] = TNULL;
    m_fUnk10 = 0.0f;
    m_oUnk1C.Unk7F1E4F90(8.0f, 1.0f);
    m_oUnk1C.Unk7F1E4F90(-40.0f, 0.0f);
    m_oUnk60.Unk7F1E4F90(10.0f, 1.0f);
    m_oUnk60.Unk7F1E4F90(-20.0f, 0.0f);
}

void TUnk7F1DA5E4::Unk7F1DA6C0(TINT a_iKey, AParticle *a_pUnk1, AParticle *a_pUnk2, AParticle *a_pUnk3, TFLOAT a_fUnk)
{
    m_apUnk04[1] = a_pUnk2;
    m_apUnk04[2] = a_pUnk3;
    m_fTimer = 0.175f;
    m_fUnk18 = 2.3f;
    m_iKey = a_iKey;
    m_apUnk04[0] = a_pUnk1;
    m_fUnkA4 = a_fUnk;
    a_pUnk1->m_fUnk5C = a_fUnk * 2.3f;
    m_apUnk04[1]->m_fUnk5C = m_fUnk18 * a_fUnk;
    m_apUnk04[2]->m_fUnk5C = a_fUnk * 1.6f;
    TVector4 vColour;
    Unk7F07F95C(a_iKey, &vColour);
    static TUINT32 s_uiColour = MakeColour(0xFF, 0xFF, 0xFF, 0x00);
    for (TINT i = 0; i < 3; i++) {
        m_apUnk04[i]->m_vUnk10 = vColour;
        m_apUnk04[i]->m_uiColour = s_uiColour;
    }
    m_oUnk1C.Unk7F1E5038();
    m_oUnk60.Unk7F1E5038();
}

void TUnk7F1DA5E4::Unk7F1DA7D0()
{
    m_fTimer = 0.175f;
    m_fUnk18 = 2.3f;
    m_oUnk1C.Unk7F1E5038();
    m_oUnk60.Unk7F1E5038();
}

TINT TUnk7F1DA5E4::Unk7F1DA820(TFLOAT a_fDeltaTime)
{
    if (m_fTimer <= 0.0f)
        return 0;
    m_fTimer -= a_fDeltaTime;
    if (!(m_fTimer > 0.0f)) {
        for (TINT i = 0; i < 3; i++) {
            m_apUnk04[i]->Reset();
            m_apUnk04[i] = TNULL;
        }
        return 0;
    }
    m_fUnk18 = a_fDeltaTime * -4.2f + m_fUnk18;
    m_apUnk04[0]->m_fUnk5C = m_fUnk18 * m_fUnkA4;
    TUnk7F1E4F50 *pFirst = &m_oUnk1C;
    TUnk7F1E4F50 *pSecond = &m_oUnk60;
    m_apUnk04[1]->m_fUnk5C = m_fUnk18 * m_fUnkA4;
    pFirst->Unk7F1E504C(a_fDeltaTime);
    TFLOAT fValue = pFirst->m_fUnk38;
    TMath::Clip(fValue, 0.0f, 1.0f);
    TFLOAT fScale = 255.0f;
    TINT iMask = 0xFFFFFF00;
    TINT iColour = (TINT)(fValue * fScale) | iMask;
    m_apUnk04[0]->m_uiColour = iColour;
    m_apUnk04[1]->m_uiColour = iColour;
    pSecond->Unk7F1E504C(a_fDeltaTime);
    fValue = pSecond->m_fUnk38;
    TMath::Clip(fValue, 0.0f, 1.0f);
    m_apUnk04[2]->m_uiColour = (TINT)(fValue * fScale) | iMask;
    TFLOAT fAngle = a_fDeltaTime * 0.5f + m_fUnk10;
    m_fUnk10 = fAngle;
    // A local copy of the period: the loop then compares with the register
    // loaded for the first test (no extra fmr).
    TFLOAT fPeriod = lbl_801984D0;
    if (!(fPeriod > fAngle)) {
        do {
            fAngle -= fPeriod;
        } while (fPeriod <= fAngle);
        m_fUnk10 = fAngle;
    }
    SetRotation(m_apUnk04[0], 0.0f, 0.0f, m_fUnk10);
    SetRotation(m_apUnk04[1], 0.0f, 0.0f, m_fUnk10);
    SetRotation(m_apUnk04[2], 0.0f, 0.0f, -m_fUnk10);
    return 1;
}

void TUnk7F1DA5E4::Unk7F1DAA84()
{
    if (!(m_fTimer <= 0.0f)) {
        TVector4 vColour;
        Unk7F07F95C(m_iKey, &vColour);
        for (TINT i = 0; i < 3; i++)
            m_apUnk04[i]->m_vUnk10 = vColour;
    }
}

// Stand-in: the -1.0f and 0.0f at the end of the original's .rodata belong
// to a function the original linker removed.
TSTRIPPED TFLOAT TUnk7F1DA5E4UnkStripped(TBOOL a_bUnk)
{
    return a_bUnk ? -1.0f : 0.0f;
}
