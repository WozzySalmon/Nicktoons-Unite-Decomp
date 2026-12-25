// Unit 0x7F15FB5C-0x7F1603D4 (was game/AHardDeathZone.cpp): AHardDeathZone.
// The strings after "bad_alloc" in this unit's .rodata come from
// TTextureFactory.h, as in game/AParticleGravity.cpp.
#include <new>
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "toshi/TColor.h"
#include "game/AHardDeathZone.h"
#include "game/APlayerEntity.h"
#include "game/AApplication.h"
#include "game/AGameState.h"
#include "game/APlayerManager.h"
#include "game/ASSeqController.h"
#include "toshi/TPString8.h"
#include "game/AGameStateController.h"

extern TINT g_iDeathZonesOff;
extern const TINT g_uiCharacterCollisionFlags __asm__("_22ADefaultCollisionFlags.ms_iFlags");

// Loaded into f30/f31 in AHardDeathZone::RespawnPlayers.
static const TFLOAT s_fZero = 0.0f;
static const TFLOAT s_fOne = 1.0f;

TDEFINE_CLASS(AHardDeathZone, ADeathZone, 0x10000, 16);

AHardDeathZone::AHardDeathZone()
{
    m_fTimer = 0.0f;
    m_pEntity1D4 = TNULL;
}

AHardDeathZone::~AHardDeathZone() {}

void AHardDeathZone::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (!m_oList.IsEmpty())
        return;
    if (!a_rObject.IsA(&APlayerEntity::ms_oClass))
        return;
    APlayerEntity *pPlayer = &static_cast<APlayerEntity &>(a_rObject);
    if (!pPlayer->IsPlayerControlled())
        return;

    TDeathZoneNodeRef it = m_oList.Begin();
    TBOOL bFound = TFALSE;
    TDeathZoneNodeRef end = m_oList.End();
    while (it != end) {
        TINT iCompare = TPString8(static_cast<ANTWorldEntity &>(a_rObject).m_strEntityName).GetString8().CompareNoCase(
            TPString8(it.m_pNode->m_pVictim->m_strEntityName).GetString8().m_pBuffer, -1);
        if (iCompare == 0) {
            if (it.m_pNode->m_iState == 2)
                bFound = TTRUE;
            else {
                it.m_pNode->m_iState = 2;
                it.m_pNode->m_pVictim->m_iCollisionFlags = 0;
            }
        }
        it.m_pNode = it.m_pNode->NextEntry();
    }

    if (m_iState1C8 == 3 && !bFound) {
        APlayerEntity *pVictim = &static_cast<APlayerEntity &>(a_rObject);
        m_pEntity1D4 = pVictim;
        m_iState1C8 = 2;
        pVictim->m_uiFlags528 = 1;
        AGameStateController::ms_pSingleton->GetCurrentState()->SetColourIndex(1);
    }
}

void AHardDeathZone::Tick(TFLOAT a_fDeltaTime)
{
    ANTWorldEntity::Tick(a_fDeltaTime);
    if (ASSeqController::ms_pSingleton->IsPlaying() != 0) {
        if (g_iDeathZonesOff == 0)
            RemovePlayers();
        return;
    }

    AGameState *pState = AGameStateController::ms_pSingleton->GetCurrentState();
    if (m_iState1C8 == 2) {
        m_fTimer += a_fDeltaTime * 5.0f;
        if (m_fTimer >= 1.0f)
            m_iState1C8 = 1;
        else
            AGameState::SetColour(1, Unk7F211480Colour(0.0f, 0.0f, 0.0f, m_fTimer));
    } else if (m_iState1C8 == 1) {
        RespawnPlayers();
        m_fTimer -= a_fDeltaTime;
        if (m_fTimer <= 0.0f) {
            pState->SetColourIndex(0);
            m_iState1C8 = 3;
        } else {
            AGameState::SetColour(1, Unk7F211480Colour(0.0f, 0.0f, 0.0f, TMath::Min(1.0f, m_fTimer)));
        }
    }
    Unk7F15F814();
}

void AHardDeathZone::RespawnPlayers()
{
    if (!m_pEntity1D4)
        return;

    m_pEntity1D4->m_uiFlags528 = 0;
    m_pEntity1D4->m_iCollisionFlags = g_uiCharacterCollisionFlags | 0x108;
    TVector4 vPos = GetClosestRespawnPoint();
    APlayerManager::ms_pSingleton->m_apPlayers[0]->SetPosition(vPos);
    APlayerManager::ms_pSingleton->m_apPlayers[1]->SetPosition(vPos + TVector4(0.0f, 0.0f, 1.0f, 1.0f));
    APlayerManager::ms_pSingleton->m_apPlayers[2]->SetPosition(vPos + TVector4(1.0f, 0.0f, 0.0f, 1.0f));
    APlayerManager::ms_pSingleton->m_apPlayers[3]->SetPosition(vPos + TVector4(1.0f, 0.0f, 1.0f, 1.0f));
    while (!m_oList.IsEmpty())
        s_aADeathZoneFreeList80197404.PushBack(m_oList.PopFront());
    m_pEntity1D4 = TNULL;
}

void AHardDeathZone::PostCreate()
{
    ADeathZone::PostCreate();
    for (TINT i = 0; i < 15; i++)
        ;
}
