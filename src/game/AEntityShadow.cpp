// game/AEntityShadow.cpp (0x7F1D8D04-0x7F1D9410): the floor marker
// AEntityShadow (include/game/AShadowManager.h). Its .rodata starts with the
// second "bad_alloc" of the old Unk7F1D8960 range (0x8009AA50).

#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names between "bad_alloc" and this unit's first float.
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "toshi/TPString8.h"
#include "game/AEffectManagers.h"
#include "game/AShadowManager.h"
#include "game/AWeatherManager.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ANTWorldEntity.h"
#include "game/AParticle.h"
#include "game/AParticleEmitter.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionHitView.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"

// The marker's shared particle emitter (kept by the first marker made).
extern AParticleEmitter *g_pEntityShadowEmitter __asm__("g_pEntityShadowEmitter");
extern TPString8 g_strPooledShadow __asm__("g_strPooledShadow");
extern const TFLOAT g_fHalfPi;
extern const TFLOAT g_fPi;
TFLOAT Unk7F311380(TFLOAT a_fValue) __asm__("fn_7F311380");

// 50 degrees in radians: evaluated by the unit's static initialiser.
static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.0174532942f; }
static const TFLOAT s_fMaxTilt = DegreesToRadians(50.0f);

AEntityShadow::AEntityShadow(void *a_pOwner, TFLOAT a_fUnk)
{
    m_pOwner = a_pOwner;
    m_oLink.m_pUnk4 = this;
    m_oLink.m_pUnk8 = this;
    m_oLink.m_pUnk0 = TNULL;
    m_pParticle = TNULL;
    m_fSize = a_fUnk;
    if (g_pEntityShadowEmitter == TNULL) {
        AParticleSystemGeneric *pSystem = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
            g_strPooledShadow, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        g_pEntityShadowEmitter = pSystem->GetEmitter(g_strPooledShadow);
    }
}

void AEntityShadow::ClearSharedModel()
{
    g_pEntityShadowEmitter = TNULL;
}

static inline TINT GetGroundAlpha(TFLOAT a_fDistance)
{
    return (TINT)((1.0f - a_fDistance * 0.33333334f) * 255.0f);
}

static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

void AEntityShadow::Update()
{
    TBOOL bClear = TTRUE;
    if (((ANTWorldEntity *)m_pOwner)->IsVisible() == 1 && (((ANTWorldEntity *)m_pOwner)->m_ucEntityBits & 0x10)) {
        TVector4 vPosition = ((ANTWorldEntity *)m_pOwner)->m_vTranslation;
        if (m_pParticle != TNULL && m_vLastPosition.IsEqual(vPosition)) {
            bClear = TFALSE;
        } else {
            m_vLastPosition = vPosition;
            TBOOL bPlaced = TFALSE;
            // Two ground probes, each with its own hits buffer in its own block
            // (the second buffer reuses the first one's frame slot).
            {
                TFLOAT fDistance = 3.0f;
                ACollisionHitList oHits;
                ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideRay(
                    vPosition, TVector4::VEC_POSY, fDistance, &oHits, ((ANTWorldEntity *)m_pOwner)->m_pCollision, TNULL, 10, -0xB1, 0x27);
                if (pHit != TNULL && (TUINT)(pHit->m_iOwnerKind - 1) <= 1U && fDistance >= 0.0f) {
                    if (GetHitEntity(pHit)->TestEntityBits(0x80)) {
                        bClear = TFALSE;
                        if (m_pParticle == TNULL) {
                            m_pParticle = g_pEntityShadowEmitter->EmitOne();
                            if (m_pParticle != TNULL)
                                m_pParticle->m_fSize = m_fSize;
                        }
                        if (m_pParticle != TNULL) {
                            TVector4 vGround = vPosition + TVector4::VEC_POSY * fDistance;
                            vGround.y += -0.02f;
                            m_pParticle->SetPositionRef(vGround);
                            m_pParticle->SetAngles(-g_fHalfPi, 0.0f, 0.0f);
                            m_pParticle->m_uiColour = MakeColour(0xFF, 0xFF, 0xFF, GetGroundAlpha(fDistance));
                            bPlaced = TTRUE;
                        }
                    }
                }
            }
            if (bClear == TTRUE) {
                TFLOAT fDistance = 3.0f;
                ACollisionHitList oHits;
                ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideRay(
                    vPosition, TVector4::VEC_POSY, fDistance, &oHits, ((ANTWorldEntity *)m_pOwner)->m_pCollision, TNULL, 1, -0xB1, 0x27);
                if (pHit != TNULL) {
                    ACollisionHitListIterator oCur = oHits.Begin();
                    ACollisionHitListIterator oEnd = oHits.End();
                    if (oCur != oEnd) {
                        bClear = TFALSE;
                        if (m_pParticle == TNULL) {
                            m_pParticle = g_pEntityShadowEmitter->EmitOne();
                            if (m_pParticle != TNULL)
                                m_pParticle->m_fSize = m_fSize;
                        }
                        if (m_pParticle != TNULL) {
                            TVector4 vGround = vPosition + TVector4::VEC_POSY * fDistance;
                            vGround.y += -0.02f;
                            m_pParticle->SetPositionRef(vGround);
                            ACollisionHitRecord *pHitData = &oCur.m_pHits->m_aHits[oCur.m_iIndex];
                            TVector4 vNormal = GetHitNormal(pHitData);
                            TFLOAT fAngleX = Unk7F311380(-vNormal.z);
                            TMath::Clip(fAngleX, -s_fMaxTilt, s_fMaxTilt);
                            TFLOAT fAngleZ = Unk7F311380(-vNormal.x);
                            TMath::Clip(fAngleZ, -s_fMaxTilt, s_fMaxTilt);
                            m_pParticle->SetAngles(-fAngleX - g_fHalfPi, 0.0f, -fAngleZ - g_fPi);
                            m_pParticle->m_uiColour = MakeColour(0xFF, 0xFF, 0xFF, GetGroundAlpha(fDistance));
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
