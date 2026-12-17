// game/Unk7F1D8D04.cpp (0x7F1D8D04-0x7F1D9410): the floor marker
// TUnk7F1D8D04 (include/game/TUnk7F1D9410.h). Its .rodata starts with the
// second "bad_alloc" of the old Unk7F1D8960 range (0x8009AA50).

#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names between "bad_alloc" and this unit's first float.
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "toshi/TPString8.h"
#include "game/TUnk80195D30.h"
#include "game/TUnk7F1D9410.h"
#include "game/TUnk7F1FFB9C.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ANTWorldEntity.h"
#include "game/AParticle.h"
#include "game/AParticleEmitter.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk7F063540.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"

// The marker's shared particle emitter (kept by the first marker made).
extern AParticleEmitter *lbl_80195D38 __asm__("lbl_80195D38");
extern TPString8 lbl_801971F8 __asm__("lbl_801971F8");
extern const TFLOAT lbl_801984CC;
extern const TFLOAT lbl_801984C8;
TFLOAT Unk7F311380(TFLOAT a_fValue) __asm__("fn_7F311380");

// 50 degrees in radians: evaluated by the unit's static initialiser.
static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.0174532942f; }
static const TFLOAT s_fMaxTilt = DegreesToRadians(50.0f);

TUnk7F1D8D04::TUnk7F1D8D04(void *a_pOwner, TFLOAT a_fUnk)
{
    m_pOwner = a_pOwner;
    m_oLink.m_pUnk4 = this;
    m_oLink.m_pUnk8 = this;
    m_oLink.m_pUnk0 = TNULL;
    m_pParticle = TNULL;
    m_fUnk14 = a_fUnk;
    if (lbl_80195D38 == TNULL) {
        AParticleSystemGeneric *pSystem = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
            lbl_801971F8, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        lbl_80195D38 = pSystem->GetEmitter(lbl_801971F8);
    }
}

void TUnk7F1D8D04::Unk7F1D8D84()
{
    lbl_80195D38 = TNULL;
}

static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

void TUnk7F1D8D04::Unk7F1D8D90()
{
    TBOOL bClear = TTRUE;
    if (((ANTWorldEntity *)m_pOwner)->Unk7F084614() == 1 && (((ANTWorldEntity *)m_pOwner)->m_ucUnkB8 & 0x10)) {
        TVector4 vPosition = ((ANTWorldEntity *)m_pOwner)->m_vTranslation;
        if (m_pParticle != TNULL && m_vUnk20.IsEqual(vPosition)) {
            bClear = TFALSE;
        } else {
            m_vUnk20 = vPosition;
            TBOOL bPlaced = TFALSE;
            TFLOAT fDistance = 3.0f;
            TUnk7F063540Hits oHits;
            TUnk7F068444 *pHit = TUnk801958E8::ms_pSingleton->Unk7F063540(
                vPosition, TVector4::VEC_POSY, fDistance, &oHits, ((ANTWorldEntity *)m_pOwner)->m_pUnk20, TNULL, 10, -0xB1, 0x27);
            if (pHit != TNULL && (TUINT)(pHit->m_iUnk3C - 1) <= 1U && !(fDistance < 0.0f)) {
                if (Unk7F069704(pHit)->TestUnkB8(0x80)) {
                    bClear = TFALSE;
                    if (m_pParticle == TNULL) {
                        m_pParticle = lbl_80195D38->Unk7F233D80();
                        if (m_pParticle != TNULL)
                            m_pParticle->m_fUnk5C = m_fUnk14;
                    }
                    if (m_pParticle != TNULL) {
                        TVector4 vGround = vPosition + TVector4::VEC_POSY * fDistance;
                        vGround.y += -0.02f;
                        m_pParticle->SetUnk10(vGround);
                        TFLOAT fX = -lbl_801984CC;
                        AParticle *pParticle = m_pParticle;
                        if (pParticle->m_uiUnk68 & 1) {
                            pParticle->m_vUnk40.z = 0.0f;
                        } else if (!(pParticle->m_uiUnk68 & 4)) {
                            pParticle->m_vUnk40.x = fX;
                            pParticle->m_vUnk40.y = 0.0f;
                            pParticle->m_vUnk40.z = 0.0f;
                        }
                        m_pParticle->m_uiColour = MakeColour(0xFF, 0xFF, 0xFF, (TINT)((1.0f - fDistance * 0.33333334f) * 255.0f));
                        bPlaced = TTRUE;
                    }
                }
            }
            if (bClear == TTRUE) {
                TFLOAT fDistance2 = 3.0f;
                new (&oHits) TUnk7F063540Hits;
                TUnk7F068444 *pHit2 = TUnk801958E8::ms_pSingleton->Unk7F063540(
                    vPosition, TVector4::VEC_POSY, fDistance2, &oHits, ((ANTWorldEntity *)m_pOwner)->m_pUnk20, TNULL, 1, -0xB1, 0x27);
                if (pHit2 != TNULL) {
                    TUnk7F063540HitsIterator oCur = oHits.Begin();
                    TUnk7F063540HitsIterator oEnd = oHits.End();
                    if (oCur != oEnd) {
                        bClear = TFALSE;
                        if (m_pParticle == TNULL) {
                            m_pParticle = lbl_80195D38->Unk7F233D80();
                            if (m_pParticle != TNULL)
                                m_pParticle->m_fUnk5C = m_fUnk14;
                        }
                        if (m_pParticle != TNULL) {
                            // FRAMEGAP: as in TUnk7F1DF694::Unk7F1DF8B0, the original's
                            // frame has 16 more bytes here: a slot (where vNormal goes
                            // next) busy while this statement's temporaries are placed,
                            // untouched by any instruction. The colour below also loads
                            // 255.0f before the multiply here (a scheduler tie decided
                            // by the order before the pass).
                            TVector4 vGround = vPosition + TVector4::VEC_POSY * fDistance2;
                            vGround.y += -0.02f;
                            m_pParticle->SetUnk10(vGround);
                            TUnk7F0649Hit *pHitData = &oCur.m_pHits->m_aHits[oCur.m_iIndex];
                            TVector4 vNormal = Unk7F067D3C(pHitData);
                            TFLOAT fAngleX = Unk7F311380(-vNormal.z);
                            TMath::Clip(fAngleX, -s_fMaxTilt, s_fMaxTilt);
                            TFLOAT fAngleZ = Unk7F311380(-vNormal.x);
                            TMath::Clip(fAngleZ, -s_fMaxTilt, s_fMaxTilt);
                            TFLOAT fX = -fAngleX - lbl_801984CC;
                            TFLOAT fY = 0.0f;
                            TFLOAT fZ = -fAngleZ - lbl_801984C8;
                            AParticle *pParticle = m_pParticle;
                            if (pParticle->m_uiUnk68 & 1) {
                                pParticle->m_vUnk40.z = fZ;
                            } else if (!(pParticle->m_uiUnk68 & 4)) {
                                pParticle->m_vUnk40.x = fX;
                                pParticle->m_vUnk40.y = fY;
                                pParticle->m_vUnk40.z = fZ;
                            }
                            m_pParticle->m_uiColour = MakeColour(0xFF, 0xFF, 0xFF, (TINT)((1.0f - fDistance2 * 0.33333334f) * 255.0f));
                        }
                    }
                }
            }
        }
    }
    if (bClear == TTRUE && m_pParticle != TNULL) {
        m_pParticle->Reset();
        m_pParticle = TNULL;
    }
}

// Stand-in for the constant of a function stripped from the retail build.
static TSTRIPPED TFLOAT Unk7F1D8D04_StrippedMinusOne() { return -1.0f; }
