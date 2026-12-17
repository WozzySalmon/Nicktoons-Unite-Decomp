// Unit 0x7F1DF694-0x7F1DFF10: TUnk7F1DF694, the four-slot particle holder (include/game/TUnk7F1D9410.h).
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

// 50 degrees in radians: evaluated by the unit's static initialiser.
static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.0174532942f; }

static const TFLOAT s_fMaxTilt7F1D9410 = DegreesToRadians(50.0f);

TUnk7F1DF694::TUnk7F1DF694()
{
    m_pEmitter = TNULL;
    m_iOn = 1;
    for (TINT i = 0; i < 4; i++) {
        TUnk7F1DF694Slot *pSlot = &m_aSlots[i];
        pSlot->m_pEntity = TNULL;
        pSlot->m_pParticle = TNULL;
    }
}

void TUnk7F1DF694::Unk7F1DF6DC(AParticle *a_pParticle, TINT a_iCharacter)
{
    if (a_iCharacter == 0) {
        a_pParticle->m_uiColour = 0xFFFFFF00;
        return;
    }
    a_pParticle->m_uiColour = TUnk80195D14::ms_pSingleton->Unk7F1C7440(a_iCharacter - 1);
    a_pParticle->SetAlpha(m_iOn != 0 ? 1.0f : 0.0f);
}

void TUnk7F1DF694::Unk7F1DF754(TINT a_iSlot, ANTWorldEntity *a_pEntity, TINT a_iCharacter)
{
    TUnk7F1DF694Slot *pSlot = &m_aSlots[a_iSlot];
    AParticle *pParticle = pSlot->m_pParticle;
    if (pParticle == TNULL) {
        if (m_pEmitter == TNULL) {
            AParticleSystemGeneric *pSystem = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                lbl_801971F4, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
            m_pEmitter = pSystem->GetEmitter(lbl_801971F4);
        }
        pParticle = m_pEmitter->Unk7F233D80();
        pSlot->m_pParticle = pParticle;
    }
    if (pParticle != TNULL) {
        TVector4 vPosition = a_pEntity->m_vTranslation;
        vPosition.y += -0.02f;
        pParticle->m_vUnk10 = vPosition;
        Unk7F1DF6DC(pParticle, a_iCharacter + 1);
    }
    m_aSlots[a_iSlot].m_pEntity = a_pEntity;
}

void TUnk7F1DF694::Unk7F1DF864(TINT a_iSlot)
{
    TUnk7F1DF694Slot *pSlot = &m_aSlots[a_iSlot];
    if (pSlot->m_pEntity != TNULL) {
        pSlot->m_pEntity = TNULL;
        if (pSlot->m_pParticle != TNULL)
            Unk7F1DF6DC(pSlot->m_pParticle, 0);
    }
}

void TUnk7F1DF694::Unk7F1DF8B0()
{
    for (TINT i = 0; i < 4; i++) {
        TUnk7F1DF694Slot *pSlot = &m_aSlots[i];
        ANTWorldEntity *pEntity = pSlot->m_pEntity;
        if (pEntity == TNULL)
            continue;
        AParticle *pParticle = pSlot->m_pParticle;
        if (pParticle == TNULL)
            continue;

        TVector4 vPosition = pEntity->m_vTranslation;
        TBOOL bPlaced = TFALSE;
        TFLOAT fDistance = 10.0f;
        TUnk7F063540Hits oHits;
        TUnk7F068444 *pHit = TUnk801958E8::ms_pSingleton->Unk7F063540(
            vPosition, TVector4::VEC_POSY, fDistance, &oHits, pEntity->m_pUnk20, TNULL, 2, -0xB1, 0x27);
        if (pHit != TNULL && (TUINT)(pHit->m_iUnk3C - 1) <= 1U && !(fDistance < 0.0f)) {
            if (Unk7F069704(pHit)->TestUnkB8(0x80)) {
                TVector4 vGround = vPosition + TVector4::VEC_POSY * fDistance;
                vGround.y += -0.02f;
                pParticle->SetUnk10(vGround);
                TFLOAT fX = -lbl_801984CC;
                if (pParticle->m_uiUnk68 & 1) {
                    pParticle->m_vUnk40.z = 0.0f;
                } else if (!(pParticle->m_uiUnk68 & 4)) {
                    pParticle->m_vUnk40.x = fX;
                    pParticle->m_vUnk40.y = 0.0f;
                    pParticle->m_vUnk40.z = 0.0f;
                }
                bPlaced = TTRUE;
            }
        }
        if (!bPlaced) {
            TFLOAT fDistance2 = 10.0f;
            // The records are cleared by running the constructor again in
            // place: the original's loop starts from the address the first
            // construction left in a register.
            new (&oHits) TUnk7F063540Hits;
            TUnk7F068444 *pHit2 = TUnk801958E8::ms_pSingleton->Unk7F063540(
                vPosition, TVector4::VEC_POSY, fDistance2, &oHits, pEntity->m_pUnk20, TNULL, 1, -0xB1, 0x27);
            TUnk7F063540HitsIterator oCur = oHits.Begin();
            if (pHit2 != TNULL) {
                TUnk7F063540HitsIterator oEnd = oHits.End();
                if (oCur != oEnd) {
                    // FRAMEGAP: the original's frame has 16 more bytes here: one
                    // slot (0x1448, where vNormal goes next) is busy while this
                    // statement's temporaries are placed (0x1458, 0x1468), yet no
                    // instruction touches it, so the slots of everything after it
                    // are 16 bytes lower here. An unused local doesn't reproduce
                    // it (it stays busy); a temporary the original's expression
                    // had and then dropped would.
                    TVector4 vGround = vPosition + TVector4::VEC_POSY * fDistance2;
                    vGround.y += -0.02f;
                    pParticle->SetUnk10(vGround);
                    TUnk7F0649Hit *pHitData = &oCur.m_pHits->m_aHits[oCur.m_iIndex];
                    TVector4 vNormal = Unk7F067D3C(pHitData);
                    TFLOAT fAngleX = Unk7F311380(-vNormal.z);
                    TMath::Clip(fAngleX, -s_fMaxTilt7F1D9410, s_fMaxTilt7F1D9410);
                    TFLOAT fAngleZ = Unk7F311380(-vNormal.x);
                    TMath::Clip(fAngleZ, -s_fMaxTilt7F1D9410, s_fMaxTilt7F1D9410);
                    TFLOAT fX = -fAngleX - lbl_801984CC;
                    TFLOAT fY = 0.0f;
                    TFLOAT fZ = -fAngleZ - lbl_801984C8;
                    if (pParticle->m_uiUnk68 & 1) {
                        pParticle->m_vUnk40.z = fZ;
                    } else if (!(pParticle->m_uiUnk68 & 4)) {
                        pParticle->m_vUnk40.x = fX;
                        pParticle->m_vUnk40.y = fY;
                        pParticle->m_vUnk40.z = fZ;
                    }
                    bPlaced = TTRUE;
                }
            }
        }
        if (!bPlaced) {
            vPosition.y += -0.02f;
            pParticle->m_vUnk10 = vPosition;
        }
    }
}

void TUnk7F1DF694::Unk7F1DFD80(TINT a_iOn)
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

void TUnk7F1DF694::Unk7F1DFDFC(ANTWorldEntity *a_pEntity, TINT a_iOn)
{
    for (TINT i = 0; i < 4; i++) {
        if (m_aSlots[i].m_pEntity != TNULL && m_aSlots[i].m_pEntity == a_pEntity)
            m_aSlots[i].m_pParticle->SetAlpha(a_iOn != 0 ? 1.0f : 0.0f);
    }
}


// Stand-in for the constant of a function stripped from the retail build.
static TSTRIPPED TFLOAT Unk7F1DF694_StrippedMinusOne() { return -1.0f; }
