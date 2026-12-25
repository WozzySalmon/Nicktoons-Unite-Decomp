// Unit 0x7F1FFB9C-0x7F20046C: AWeatherManager.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AWeatherManager.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/ACollisionManager2.h"
#include "game/ASoundManager.h"
#include "game/AAnimationBreakpointParticles.h"

// Functions and data defined in other files (some still the original's
// code, so named by address).

void FormatTagsValue(void *a_pOut, TINT a_i1, TINT a_i2, PPropertyValue *a_pValue) __asm__("FormatTags__FPUsiiRC14PPropertyValue");

// The rats' shared particle emitter and how many rats use it.
extern AParticleEmitter *g_pExplosionGlowEmitter __asm__("g_pExplosionGlowEmitter");

extern TINT g_iNumExplosionEffects __asm__("g_iNumExplosionEffects");

// 2 pi, a constant in .sdata2 that several units read.
extern const TFLOAT g_fTwoPi;

// The name of the bubbles effect.
extern TPString8 g_strAmbientBubbles;

// The name of the rats' shadow emitter.
extern TPString8 g_strDropglowMegahealth __asm__("g_strDropglowMegahealth");

AWeatherManager::AWeatherManager()
{
    m_iActive = 0;
    m_iCurrentType = -1;
    m_fSpawnTime = 0.0f;
    m_fFrameTime = 0.0f;
    for (TINT i = 0; i < 15; i++) {
        m_aTargets[i].m_pTarget = TNULL;
        m_aTargets[i].m_fTimer = 0.0f;
    }
}

AWeatherManager::~AWeatherManager()
{
    for (TINT i = 0; i < 15; i++) {
        if (m_aTargets[i].m_pTarget != TNULL) {
            m_aTargets[i].m_pTarget->m_pData->m_iKilled = 1;
            m_aTargets[i].m_pTarget = TNULL;
            m_aTargets[i].m_fTimer = 0.0f;
        }
    }
}

void AWeatherManager::SetWeather(TINT a_iType)
{
    TINT iFirst = 4;
    m_iCurrentType = a_iType;
    m_fFrameTime = m_fSpawnTime = 0.0f;
    if (a_iType <= 7) {
        if (a_iType >= iFirst) {
            m_iActive = 1;
            return;
        }
    }
    m_iActive = 0;
}

void AWeatherManager::Update(TFLOAT a_fDeltaTime)
{
    if (m_iActive) {
        for (TINT i = 0; i < 15; i++) {
            AParticleEmitter *pEmitter = m_aTargets[i].m_pTarget;
            if (pEmitter) {
                if (pEmitter->m_pData->m_iStopEmitting == 1) {
                    m_aTargets[i].m_fTimer -= a_fDeltaTime;
                    if (m_aTargets[i].m_fTimer <= 0.0f) {
                        m_aTargets[i].m_pTarget->m_pData->m_iStopEmitting = 0;
                        m_aTargets[i].m_fTimer = 0.0f;
                    }
                } else if (!pEmitter->GetNumParticles()) {
                    m_aTargets[i].m_pTarget->m_pData->m_iKilled = 1;
                    m_aTargets[i].m_pTarget = TNULL;
                }
            }
        }
        m_fSpawnTime += a_fDeltaTime;
        if (m_fSpawnTime >= 1.0f) {
            SpawnNearCamera();
            m_fSpawnTime -= 1.0f;
        }
        m_fFrameTime += a_fDeltaTime;
        if (m_fFrameTime >= 0.066f) {
            UpdateFrames();
            m_fFrameTime -= 0.066f;
        }
    }
}

void AWeatherManager::UpdateFrames()
{
    for (TINT i = 0; i < 15; i++) {
        AParticleEmitter *pEmitter = m_aTargets[i].m_pTarget;
        if (pEmitter) {
            TNodeList<AParticle> *pList = &pEmitter->m_oParticleList;
            TNodeList<AParticle>::Iterator it = TNULL;
            for (it = pList->Begin(); it != pList->End(); it++) {
                TINT iFrame = it->m_iFrame;
                if (it->m_fLifeTime - it->m_fAge <= 0.198f) {
                    if (iFrame <= 5)
                        iFrame = 6;
                    else
                        iFrame = 7;
                } else if (iFrame > 4) {
                    iFrame = 0;
                } else {
                    iFrame++;
                }
                it->m_iFrame = iFrame;
            }
        }
    }
}

// A row of the camera's matrix with w = 1. The helper takes the camera, not
// the row: inlining copies &a_rOut into a register before the helper's own
// matrix address code, so the loop below hoists &vForward before the matrix
// rows, as the original does (a CopyAxis(v, row) helper computes the row
// first: 3 instructions off).
static inline void GetCameraAxis(ACamera *a_pCamera, TVector4 &a_rOut, BASISVECTOR a_eAxis)
{
    a_rOut = a_pCamera->GetMatrix().AsBasisVector4(a_eAxis);
    a_rOut.w = 1.0f;
}

// Up to three tries at a random spot 3 to 15 units ahead of the camera
// and up to 5 to either side: casts a ray up from it and, on a hit, calls
// SpawnAt at the end of the ray.
void AWeatherManager::SpawnNearCamera()
{
    AFreeCamera *pCamera = ACameraManager::GetSingleton()->GetCurrentCamera();
    if (!pCamera)
        return;

    TRandom &rRandom = ARandom::GetSingleton()->m_oRandom;
    TRandom *pRandom = &rRandom;
    for (TINT i = 0; i < 3; i++) {
        TFLOAT fSide = pRandom->GetFloatMinMax(-5.0f, 5.0f);
        TFLOAT fAhead = pRandom->GetFloatMinMax(3.0f, 15.0f);
        TVector4 vForward;
        GetCameraAxis(pCamera, vForward, BASISVECTOR_FORWARD);
        TVector4 vRight;
        GetCameraAxis(pCamera, vRight, BASISVECTOR_RIGHT);
        vForward.y = 0.0f;
        vRight.Multiply(fSide);
        vForward.Multiply(fAhead);
        TVector4 vPosition = vRight + vForward + pCamera->GetMatrix().GetTranslation();

        TFLOAT fDistance = 50.0f;
        ACollisionHitList oHits;
        if (ACollisionManager2::ms_pSingleton->CollideRay(vPosition, TVector4::VEC_POSY, fDistance, &oHits, TNULL, TNULL, 1, -0xB1, 0x27) &&
            oHits.Begin() != oHits.End()) {
            vPosition = vPosition + TVector4::VEC_POSY * fDistance;
            SpawnAt(vPosition);
            return;
        }
    }
}

void AWeatherManager::SpawnAt(const TVector4 &a_rPosition)
{
    AWeatherEmitterTimer *pPair = TNULL;
    for (TINT i = 0; i < 15; i++) {
        if (m_aTargets[i].m_pTarget == TNULL) {
            pPair = &m_aTargets[i];
            break;
        }
    }
    if (pPair) {
        AParticleSystemGeneric *pEffect;
        switch (m_iCurrentType) {
        case 4:
        case 5:
        case 6:
        case 7:
            pEffect = AParticleManager::ms_pSingleton->StartEffect(g_strAmbientBubbles, a_rPosition, TVector4::VEC_NEGY, TTRUE);
            break;
        default:
            pEffect = TNULL;
            break;
        }
        if (pEffect) {
            pPair->m_pTarget = pEffect->GetEmitter(g_strAmbientBubbles);
            TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
            pPair->m_fTimer = pRandom->GetFloatMinMax(0.5f, 1.25f);
            ASoundManager::ms_pSingleton->PlayCue3D(0x8F, a_rPosition.AsVector3(), -1.0f);
        }
    }
}

// A stand-in for a function the original linker removed: the -1.0f at the
// end of this file's .rodata is its constant.
static TFLOAT UnkStripped() TSTRIPPED;
static TFLOAT UnkStripped()
{
    return -1.0f;
}
