// Unit 0x7F1D9EBC-0x7F1DA5E4: TUnk7F1D9EBC, a glow (include/game/TUnk7F1D9410.h).
// Split from the old game/Unk7F1D9410.cpp, which held this file and its
// neighbours: each had its own "bad_alloc" in .rodata.
#include <new>
// The original's .rodata has this header's "" and "[ERROR] %s is to long..."
// right after "bad_alloc".
#include "toshi/TRenderName.h"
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

TUnk7F1D9EBC::TUnk7F1D9EBC()
    : m_iKey(0)
    , m_fTimer(0.0f)
    , m_oUnk08(0.5f)
    , m_oUnk4C(0.0f)
    , m_oUnk90(1.0f)
    , m_oUnkD4(0.0f)
{
    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_phaseglow", 0);
        m_apModels[0] = pManager->Unk7F05F25C(oName);
    }
    {
        TUnk7F05EF50 *pManager = lbl_801958A0;
        TString8 oName("fx_phaseglowadd", 0);
        m_apModels[1] = pManager->Unk7F05F25C(oName);
    }
    for (TINT i = 0; i < 2; i++) {
        m_apModels[i]->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_apModels[i]->m_uiUnk14 |= 0x10;
        m_apModels[i]->Unk7F05C808();
        m_apModels[i]->Unk7F05CD80(1);
        m_apModels[i]->Unk7F05C010(0);
        Unk7F05D374(m_apModels[i]);
    }
    m_oUnk08.Unk7F1E4F90(30.3f, 2.5f);
    m_oUnk08.Unk7F1E4F90(-7.58f, 0.5f);
    m_oUnk08.Unk7F1E4F90(-2.94f, 0.0f);
    m_oUnk4C.Unk7F1E4F90(1.52f, 0.1f);
    m_oUnk4C.Unk7F1E4F90(7.2f, 2.0f);
    m_oUnk4C.Unk7F1E4F90(5.88f, 3.0f);
    m_oUnk90.Unk7F1E4F90(2.72f, 1.5f);
    m_oUnk90.Unk7F1E4F90(-4.0f, 0.5f);
    m_oUnkD4.Unk7F1E4F90(5.38f, 0.99f);
    m_oUnkD4.Unk7F1E4F90(0.125f, 1.0f);
    m_oUnkD4.Unk7F1E4F90(-5.88f, 0.0f);
}

TUnk7F1D9EBC::~TUnk7F1D9EBC()
{
    for (TINT i = 0; i < 2; i++) {
        lbl_801958A0->Unk7F05F410(m_apModels[i]);
        m_apModels[i] = TNULL;
    }
}

void TUnk7F1D9EBC::Unk7F1DA1A4(TINT a_iKey)
{
    TUnk7F1E4F50 *pFirst = &m_oUnk08;
    m_iKey = a_iKey;
    m_fTimer = 0.5f;
    pFirst->Unk7F1E5038();
    TUnk7F1E4F50 *pSecond = &m_oUnk4C;
    pSecond->Unk7F1E5038();
    m_oUnk90.Unk7F1E5038();
    m_oUnkD4.Unk7F1E5038();
    TVector4 vColour;
    Unk7F07F95C(a_iKey, &vColour);
    m_apModels[0]->Unk7F05BEC0(vColour);
    m_apModels[0]->Unk7F05C5A0(1.0f);
    TFLOAT fFirst = pFirst->m_fUnk38;
    TMath::Clip(fFirst, 0.001f, 3.0f);
    TFLOAT fSecond = pSecond->m_fUnk38;
    TMath::Clip(fSecond, 0.001f, 3.0f);
    TVector4 vScale(fFirst, 1.0f, fSecond, 1.0f);
    m_apModels[0]->SetUnk20(vScale);
    m_apModels[0]->Unk7F05C010(1);
    m_apModels[1]->Unk7F05C010(0);
}

void TUnk7F1D9EBC::Unk7F1DA2C8()
{
    m_fTimer = 0.5f;
    m_oUnk08.Unk7F1E5038();
    m_oUnk4C.Unk7F1E5038();
    m_oUnk90.Unk7F1E5038();
    m_oUnkD4.Unk7F1E5038();
    m_apModels[1]->Unk7F05C010(0);
}

// Runs the glow down by a_fDeltaTime: the first model follows the first two
// curves and fades out over the last 0.225 seconds; the second shows 0.066
// seconds in (the timer starts at 0.5) and follows the last two curves.
// Returns TFALSE once the glow has run out.
TBOOL TUnk7F1D9EBC::Unk7F1DA328(TFLOAT a_fDeltaTime)
{
    TFLOAT fOld = m_fTimer;
    if (!(fOld > 0.0f)) {
        return TFALSE;
    }
    m_fTimer = fOld - a_fDeltaTime;
    if (!(m_fTimer > 0.0f)) {
        m_apModels[0]->Unk7F05C010(0);
        m_apModels[1]->Unk7F05C010(0);
        return TFALSE;
    }
    TUnk7F1E4F50 *pFirst = &m_oUnk08;
    pFirst->Unk7F1E504C(a_fDeltaTime);
    TFLOAT fFirst = pFirst->m_fUnk38;
    TMath::Clip(fFirst, 0.001f, 3.0f);
    TUnk7F1E4F50 *pSecond = &m_oUnk4C;
    pSecond->Unk7F1E504C(a_fDeltaTime);
    TFLOAT fSecond = pSecond->m_fUnk38;
    TMath::Clip(fSecond, 0.001f, 3.0f);
    TVector4 vScale;
    vScale.Set(fFirst, 1.0f, fSecond, 1.0f);
    m_apModels[0]->m_vUnk20 = vScale;
    TFLOAT fAlpha = 1.0f;
    if (!(m_fTimer >= 0.225f)) {
        fAlpha = m_fTimer * (1.0f / 0.225f);
    }
    m_apModels[0]->Unk7F05C5A0(fAlpha);
    if (!(m_fTimer > 0.5f - 0.066f)) {
        if (!(fOld <= 0.5f - 0.066f)) {
            m_apModels[1]->Unk7F05C010(1);
        }
        TUnk7F1E4F50 *pThird = &m_oUnk90;
        TUnk7F1E4F50 *pFourth = &m_oUnkD4;
        pThird->Unk7F1E504C(a_fDeltaTime);
        TFLOAT fThird = pThird->m_fUnk38;
        TMath::Clip(fThird, 0.5f, 1.5f);
        vScale.Set(fThird, 0.9f, fThird, 1.0f);
        m_apModels[1]->m_vUnk20 = vScale;
        pFourth->Unk7F1E504C(a_fDeltaTime);
        TFLOAT fFourth = pFourth->m_fUnk38;
        TMath::Clip(fFourth, 0.0f, 1.0f);
        m_apModels[1]->Unk7F05C5A0(fFourth);
    }
    return TTRUE;
}

void TUnk7F1D9EBC::Unk7F1DA56C()
{
    if (!(m_fTimer <= 0.0f)) {
        TVector4 vColour;
        Unk7F07F95C(m_iKey, &vColour);
        for (TINT i = 0; i < 2; i++) {
            m_apModels[i]->Unk7F05BEC0(vColour);
            m_apModels[i]->Unk7F05D8B4();
        }
    }
}
