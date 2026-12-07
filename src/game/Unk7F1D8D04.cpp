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
static TFLOAT s_fMaxTilt = DegreesToRadians(50.0f);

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

static inline TBOOL IteratorsDiffer(const TUnk7F0649Iterator &a_rLeft, const TUnk7F0649Iterator &a_rRight)
{
    return a_rLeft.m_iUnk0 != a_rRight.m_iUnk0 || a_rLeft.m_pUnk4 != a_rRight.m_pUnk4;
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
            TUnk7F063540Hits oHits;
            TFLOAT fDistance = 3.0f;
            oHits.m_iCount = 0;
            for (TINT j = 0; j < 0x100; j++) {
                TUnk7F0649Hit *pHitData = &oHits.m_aHits[j];
                pHitData->m_iUnk0 = 0;
                pHitData->m_iUnk4 = -1;
                pHitData->m_iUnk8 = -1;
                pHitData->m_fUnkC = -1.0f;
                pHitData->m_iUnk10 = 0;
            }
            TUnk7F068444 *pHit = TUnk801958E8::ms_pSingleton->Unk7F063540(
                vPosition, TVector4::VEC_POSY, fDistance, &oHits, ((ANTWorldEntity *)m_pOwner)->m_pUnk20, TNULL, 10, -0xB1, 0x27);
            if (pHit != TNULL && (TUINT)(pHit->m_iUnk3C - 1) <= 1U && !(fDistance < 0.0f)) {
                TBOOL bGround = TTRUE;
                if (!(Unk7F069704(pHit)->m_ucUnkB8 & 0x80))
                    bGround = TFALSE;
                if (bGround) {
                    bClear = TFALSE;
                    if (m_pParticle == TNULL) {
                        m_pParticle = lbl_80195D38->Unk7F233D80();
                        if (m_pParticle == TNULL)
                            goto done;
                        m_pParticle->m_fUnk5C = m_fUnk14;
                        if (m_pParticle == TNULL)
                            goto done;
                    }
                    TVector4 vOffset = TVector4::VEC_POSY * fDistance;
                    TVector4 vGround = vPosition + vOffset;
                    vGround.y += -0.02f;
                    m_pParticle->m_vUnk10 = vGround;
                    if (m_pParticle->m_uiUnk68 & 1) {
                        m_pParticle->m_vUnk40.z = 0.0f;
                    } else if (!(m_pParticle->m_uiUnk68 & 4)) {
                        m_pParticle->m_vUnk40.x = -lbl_801984CC;
                        m_pParticle->m_vUnk40.z = 0.0f;
                        m_pParticle->m_vUnk40.y = 0.0f;
                    }
                    m_pParticle->m_uiColour = (TINT)((1.0f - fDistance * 0.33333334f) * 255.0f) | -0x100;
                    bPlaced = TTRUE;
                }
            }
            if (bClear == TTRUE) {
                TFLOAT fDistance2 = 3.0f;
                oHits.m_iCount = 0;
                for (TINT j = 0; j < 0x100; j++) {
                    TUnk7F0649Hit *pHitData = &oHits.m_aHits[j];
                    pHitData->m_iUnk0 = 0;
                    pHitData->m_iUnk4 = -1;
                    pHitData->m_iUnk8 = -1;
                    pHitData->m_fUnkC = -1.0f;
                    pHitData->m_iUnk10 = 0;
                }
                TUnk7F0649Iterator oCur;
                TUnk7F0649Iterator oEnd;
                TUnk7F068444 *pHit2 = TUnk801958E8::ms_pSingleton->Unk7F063540(
                    vPosition, TVector4::VEC_POSY, fDistance2, &oHits, ((ANTWorldEntity *)m_pOwner)->m_pUnk20, TNULL, 1, -0xB1, 0x27);
                if (pHit2 != TNULL) {
                    Unk7F0649E0(&oCur, &oHits);
                    Unk7F0649F4(&oEnd, &oHits);
                    if (IteratorsDiffer(oCur, oEnd)) {
                        bClear = TFALSE;
                        if (m_pParticle == TNULL) {
                            m_pParticle = lbl_80195D38->Unk7F233D80();
                            if (m_pParticle == TNULL)
                                goto done;
                            m_pParticle->m_fUnk5C = m_fUnk14;
                            if (m_pParticle == TNULL)
                                goto done;
                        }
                        TFLOAT fMaxTilt = s_fMaxTilt;
                        TFLOAT fNegTilt = -fMaxTilt;
                        TVector4 vOffset = TVector4::VEC_POSY * fDistance2;
                        TVector4 vGround = vPosition + vOffset;
                        vGround.y += -0.02f;
                        m_pParticle->m_vUnk10 = vGround;
                        TUnk7F0649Hit *pHitData = &((TUnk7F0649Node *)oCur.m_pUnk4)[oCur.m_iUnk0].m_oHit;
                        TVector4 vNormal = Unk7F067D3C(pHitData);
                        TFLOAT fAngleX = Unk7F311380(-vNormal.z);
                        TMath::Clip(fAngleX, fNegTilt, fMaxTilt);
                        TFLOAT fAngleZ = Unk7F311380(-vNormal.x);
                        TMath::Clip(fAngleZ, fNegTilt, fMaxTilt);
                        TFLOAT fX = -fAngleX - lbl_801984CC;
                        TFLOAT fZ = -fAngleZ - lbl_801984C8;
                        if (m_pParticle->m_uiUnk68 & 1) {
                            m_pParticle->m_vUnk40.z = fZ;
                        } else if (!(m_pParticle->m_uiUnk68 & 4)) {
                            m_pParticle->m_vUnk40.x = fX;
                            m_pParticle->m_vUnk40.y = 0.0f;
                            m_pParticle->m_vUnk40.z = fZ;
                        }
                        m_pParticle->m_uiColour = (TINT)((1.0f - fDistance2 * 0.33333334f) * 255.0f) | -0x100;
                    }
                }
            }
        }
    }
done:
    if (bClear == TTRUE && m_pParticle != TNULL) {
        m_pParticle->Reset();
        m_pParticle = TNULL;
    }
}
