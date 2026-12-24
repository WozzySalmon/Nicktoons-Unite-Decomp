// Unit 0x7F1DF694-0x7F1DFF10: AColourMarkers, the four-slot particle holder (include/game/AShadowManager.h).
// Split from the old game/AShadowManager.cpp, which held this file and its
// neighbours: each had its own "bad_alloc" in .rodata.
#pragma implementation "AColourMarkers.h"
#include <new>
#include "toshi/TTextureFactory.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TPString8.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AGameplayData.h"
#include "game/AModelManager.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMath.h"
#include "game/ARandom.h"
#include "game/APlayerManager.h"
#include "game/ABossData.h"
#include "game/AShadowManager.h"
#include "game/AWalkerGrabBeam.h"
#include "game/ANTCharEntity.h"
#include "game/AWalker.h"
#include "game/AWalkerSchedule.h"
#include "game/AEnemy.h"
#include "game/APlayerEntity.h"
#include "game/AShield.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionHitView.h"

extern T2GlobalAllocator lbl_80197624;
extern TPString8 g_strFlashPickupCommon __asm__("g_strFlashPickupCommon");
extern TPString8 g_strFlashPickupHealth __asm__("g_strFlashPickupHealth");
extern TPString8 g_strFlashPickupMisc __asm__("g_strFlashPickupMisc");
extern TPString8 g_strFlashPickupPower __asm__("g_strFlashPickupPower");
extern TPString8 g_strFlashPickupToken __asm__("g_strFlashPickupToken");
extern AGameplayData *lbl_8019599C __asm__("lbl_8019599C");
extern const TFLOAT lbl_8009AC5C;
extern TPString8 g_strLaserExplosion __asm__("g_strLaserExplosion");
extern TPString8 g_strPlanktonLaserBubbles __asm__("g_strPlanktonLaserBubbles");
extern TPString8 g_strPlanktonLaserExplosion __asm__("g_strPlanktonLaserExplosion");
extern TPString8 g_strPlanktonLaserFlash __asm__("g_strPlanktonLaserFlash");
extern TPString8 g_strPlanktonLaserGround __asm__("g_strPlanktonLaserGround");
extern TPString8 g_strSelection __asm__("g_strSelection");
extern AModelManager *lbl_801958A0 __asm__("lbl_801958A0");
void SetMaterialFlag8(AModelInstance *a_pModel) __asm__("SetMaterialFlag8__14AModelInstance");
extern const TFLOAT lbl_801984D0;
extern const TFLOAT lbl_801984C8;
TFLOAT Unk7F311380(TFLOAT a_fValue) __asm__("fn_7F311380");
extern const TFLOAT lbl_801984CC;

static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

// 50 degrees in radians: evaluated by the unit's static initialiser.
static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.0174532942f; }

static const TFLOAT s_fMaxTilt7F1D9410 = DegreesToRadians(50.0f);

AColourMarkers::AColourMarkers()
{
    m_pEmitter = TNULL;
    m_iOn = 1;
    for (TINT i = 0; i < 4; i++) {
        AColourMarkerSlot *pSlot = &m_aSlots[i];
        pSlot->m_pEntity = TNULL;
        pSlot->m_pParticle = TNULL;
    }
}

void AColourMarkers::SetParticleCharacter(AParticle *a_pParticle, TINT a_iCharacter)
{
    if (a_iCharacter == 0) {
        a_pParticle->m_uiColour = 0xFFFFFF00;
        return;
    }
    a_pParticle->m_uiColour = APlayerManager::ms_pSingleton->GetColour(a_iCharacter - 1);
    a_pParticle->SetAlpha(m_iOn != 0 ? 1.0f : 0.0f);
}

void AColourMarkers::SetFollowed(TINT a_iSlot, ANTWorldEntity *a_pEntity, TINT a_iCharacter)
{
    AColourMarkerSlot *pSlot = &m_aSlots[a_iSlot];
    AParticle *pParticle = pSlot->m_pParticle;
    if (pParticle == TNULL) {
        if (m_pEmitter == TNULL) {
            AParticleSystemGeneric *pSystem = AParticleManager::ms_pSingleton->StartEffect(
                g_strSelection, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
            m_pEmitter = pSystem->GetEmitter(g_strSelection);
        }
        pParticle = m_pEmitter->EmitOne();
        pSlot->m_pParticle = pParticle;
    }
    if (pParticle != TNULL) {
        TVector4 vPosition = a_pEntity->m_vTranslation;
        vPosition.y += -0.02f;
        pParticle->m_vPosition = vPosition;
        SetParticleCharacter(pParticle, a_iCharacter + 1);
    }
    m_aSlots[a_iSlot].m_pEntity = a_pEntity;
}

void AColourMarkers::ClearSlot(TINT a_iSlot)
{
    AColourMarkerSlot *pSlot = &m_aSlots[a_iSlot];
    if (pSlot->m_pEntity != TNULL) {
        pSlot->m_pEntity = TNULL;
        if (pSlot->m_pParticle != TNULL)
            SetParticleCharacter(pSlot->m_pParticle, 0);
    }
}

void AColourMarkers::Update()
{
    for (TINT i = 0; i < 4; i++) {
        AColourMarkerSlot *pSlot = &m_aSlots[i];
        ANTWorldEntity *pEntity = pSlot->m_pEntity;
        if (pEntity == TNULL)
            continue;
        AParticle *pParticle = pSlot->m_pParticle;
        if (pParticle == TNULL)
            continue;

        TVector4 vPosition = pEntity->m_vTranslation;
        TBOOL bPlaced = TFALSE;
        // Two ground probes, each with its own hits buffer in its own block
        // (the second buffer reuses the first one's frame slot).
        {
            TFLOAT fDistance = 10.0f;
            ACollisionHitList oHits;
            ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideRay(
                vPosition, TVector4::VEC_POSY, fDistance, &oHits, pEntity->m_pCollision, TNULL, 2, -0xB1, 0x27);
            if (pHit != TNULL && (TUINT)(pHit->m_iOwnerKind - 1) <= 1U && fDistance >= 0.0f) {
                if (GetHitEntity(pHit)->TestEntityBits(0x80)) {
                    TVector4 vGround = vPosition + TVector4::VEC_POSY * fDistance;
                    vGround.y += -0.02f;
                    pParticle->SetPositionRef(vGround);
                    pParticle->SetAngles(-lbl_801984CC, 0.0f, 0.0f);
                    bPlaced = TTRUE;
                }
            }
        }
        if (!bPlaced) {
            TFLOAT fDistance = 10.0f;
            ACollisionHitList oHits;
            ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideRay(
                vPosition, TVector4::VEC_POSY, fDistance, &oHits, pEntity->m_pCollision, TNULL, 1, -0xB1, 0x27);
            ACollisionHitListIterator oCur = oHits.Begin();
            if (pHit != TNULL) {
                ACollisionHitListIterator oEnd = oHits.End();
                if (oCur != oEnd) {
                    TVector4 vGround = vPosition + TVector4::VEC_POSY * fDistance;
                    vGround.y += -0.02f;
                    pParticle->SetPositionRef(vGround);
                    ACollisionHitRecord *pHitData = &oCur.m_pHits->m_aHits[oCur.m_iIndex];
                    TVector4 vNormal = GetHitNormal(pHitData);
                    TFLOAT fAngleX = Unk7F311380(-vNormal.z);
                    TMath::Clip(fAngleX, -s_fMaxTilt7F1D9410, s_fMaxTilt7F1D9410);
                    TFLOAT fAngleZ = Unk7F311380(-vNormal.x);
                    TMath::Clip(fAngleZ, -s_fMaxTilt7F1D9410, s_fMaxTilt7F1D9410);
                    pParticle->SetAngles(-fAngleX - lbl_801984CC, 0.0f, -fAngleZ - lbl_801984C8);
                    bPlaced = TTRUE;
                }
            }
        }
        if (!bPlaced) {
            vPosition.y += -0.02f;
            pParticle->m_vPosition = vPosition;
        }
    }
}

void AColourMarkers::ShowAll(TINT a_iOn)
{
    if (a_iOn != m_iOn) {
        m_iOn = a_iOn;
        for (TINT i = 0; i < 4; i++) {
            if (m_aSlots[i].m_pEntity != TNULL) {
                m_aSlots[i].m_pParticle->SetAlpha(m_iOn != 0 ? 1.0f : 0.0f);
            }
        }
    }
}

void AColourMarkers::ShowFor(ANTWorldEntity *a_pEntity, TINT a_iOn)
{
    for (TINT i = 0; i < 4; i++) {
        if (m_aSlots[i].m_pEntity != TNULL && m_aSlots[i].m_pEntity == a_pEntity)
            m_aSlots[i].m_pParticle->SetAlpha(a_iOn != 0 ? 1.0f : 0.0f);
    }
}


// Stand-in for the constant of a function stripped from the retail build.
static TSTRIPPED TFLOAT Unk7F1DF694_StrippedMinusOne() { return -1.0f; }
