#ifndef GAME_APLAYERMANAGER_H
#define GAME_APLAYERMANAGER_H

#include "toshi/TInputDeviceController.h"
#include "toshi/TVector4.h"
#include "toshi/T2Array.h"
#include "game/AAttackSlots.h"
#include "game/TStaticSingleton.h"
#include "game/AColourMarkers.h"
#include "toshi/TArray.h"

class APlayerEntity;
class ANTWorldEntity;

// Where a player's controller is plugged in.
struct AInputDevicePort {
    TINT m_iPort; // AInputDeviceManager::GetPortOf
    TINT m_iSubPort; // AInputDeviceManager::GetSubPortOf: -1 on the GameCube
};

// The players and their controllers: the object in APlayerManager::ms_pSingleton.
// 0x320 bytes (16-aligned); its vtable pointer, at 0x310, holds only the
// destructor.
class APlayerManager : public TStaticSingletonCleared<APlayerManager> {
public:
    APlayerManager();
    virtual ~APlayerManager();
    // Gives a_pDevice to the first player in the world that has none
    // (TFALSE when the device already has a player or none is free).
    TBOOL AssignDevice(TInputDevice *a_pDevice);
    // Returns TTRUE when a player was told (APlayerEntity::Respawn).
    TBOOL RespawnDead();
    TBOOL AreAllDead();
    TBOOL AreAllControlledDead();
    TBOOL IsOnlyDannyPossessing();
    TBOOL IsAnyInChains();
    // The per-frame update (Update calls it).
    void Update(TFLOAT a_fDeltaTime);
    // True when any player's IsPlayerControlled is true (no null check).
    TBOOL IsAnyControlled();
    TBOOL ProcessInput(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    void ReleaseAllButtons();
    // Called with a controller when a device changes (game/AControllerRemovedState.cpp).
    void OnDeviceRemoved(TInputDeviceController *a_pController);
    void ClearController(TINT a_iValue);
    // This and the four inlines below are TSTRIPPED and defined after the
    // class: the unit emits the vtable, so GCC would write out copies the
    // original doesn't have.
    TSTRIPPED static TBOOL IsSingletonCreated();
    // Walks m_apPlayers and returns the first one whose slot 81 succeeds.
    APlayerEntity *GetFirstControlled();
    // Gives player a_iPlayer the device and slot a_iSlot (AJoinManager's
    // command entries: 0x10, 0x14 and 0x18).
    void JoinPlayer(TInputDevice *a_pDevice, TINT a_iPlayer, TINT a_iSlot, TINT a_iCharacter);
    // The character (APlayerEntity's 0x314) of the player on a controller, or 4.
    TINT GetCharacterOfController(TInputDevice *a_pController);
    // The colour of a character (the table at 0x30C).
    TINT GetColour(TINT a_iCharacter);
    // Searches the four players for a position.
    TFLOAT GetClosestPlayerDistanceSq(const TVector4 &a_rcPos, TBOOL a_bActive);
    // Returns the index of the controller in m_apDevices (5 if absent).
    TINT GetPlayerIndex(TInputDevice *a_pController);
    // Sets the controller of slot a_iIndex (and its two input words from the device).
    void SetController(TINT a_iIndex, TInputDevice *a_pDevice);
    // Moves player a_iFrom's device to player a_iTo (a sound when a_iTo
    // can't take it).
    void SwapPlayer(TINT a_iFrom, TINT a_iTo);
    // The average of the players' positions (returned by value: the caller
    // passes the result's address in r3 and this in r4).
    TVector4 GetCentre();
    // The claim slot of a player nearest a position (-1 without the player).
    TINT GetClosestSlot(TINT a_iPlayer, const TVector4 &a_rcPos);
    void MarkClosestNodes(TINT a_iPlayer);
    // The player found near a_rPos (ACrocker aims its toy blast at it).
    APlayerEntity *GetClosestPlayer(const TVector4 &a_rPos, TBOOL a_bActive);
    // The number of players in play (unsigned: callers compare it with cmplwi).
    TUINT GetNumControlled();
    APlayerEntity *GetClosestPlayerWithin(const TVector4 &a_rPosition, TBOOL a_bCheck81,
                               TBOOL a_bCheck45, TFLOAT a_fMaxDistance);
    // The player with the fewest claimed slots (AAIBehaviour::GetFollowPosition).
    APlayerEntity *GetLeastFollowedPlayer(TBOOL a_bActive, TINT *a_piIndex, TINT a_iFewest);
    APlayerEntity *FindByCharacter(TINT a_iId);
    // True when the player of controller a_iController has a_iUnk3A0 at 0x3A0 (5 means none).
    TBOOL HasChosen(TINT a_iController, TINT a_iUnk3A0);
    // Tells controller a_iController that player a_iUnk3A0 is its choice.
    void SetSwapChoice(TINT a_iController, TINT a_iUnk3A0);
    void Unk7F1C6ED4(TINT a_iPair);
    void TeleportAIPlayers();
    void TickPlayers();
    // Sets the players that are not null (slots 0 to 3).
    void SetPlayers(APlayerEntity *a_pPlayers, APlayerEntity *a_pUnk1, APlayerEntity *a_pUnk2,
                     APlayerEntity *a_pUnk3);
    // Takes player a_iIndex's device away (AssignDevice in reverse).
    void ReleasePlayer(TINT a_iIndex);
    // Gives out the first free slot of m_aiColourSlots (4 when there is none).
    TINT TakeColourSlot();
    void FreeColourSlot(TINT a_iSlot);

    // The player in slot a_iIndex, or TNULL past the last one (inline: its
    // index test is in AFlyThroughState::OnInsertion).
    TSTRIPPED APlayerEntity *GetPlayer(TINT a_iIndex) const;

    // The index of the m_aJoinOrder entry holding a_iPlayer, or 4 (inline: the
    // destructor truncates the result once, after the loop).
    // Stores a_uiPlayer in the first free (4) m_aJoinOrder entry and returns
    // its index, or 4 when there is none.
    TSTRIPPED TUINT8 ClaimJoinPlace(TUINT8 a_uiPlayer);

    // Puts a_uiNew in the m_aJoinOrder entry holding a_iPlayer (inline: a
    // `break` in ReleasePlayer itself makes GCC peel the loop's first test).
    TSTRIPPED void ReplaceInJoinOrder(TINT a_iPlayer, TUINT8 a_uiNew);

    TSTRIPPED TUINT8 FindJoinPlace(TINT a_iPlayer) const;

    // A T2Array: indexing it with a variable computes the array's address
    // before the index (lwzx base, index), unlike a plain array.
    T2Array<APlayerEntity *, 4> m_apPlayers; // 0x4
    T2Array<TInputDevice *, 4> m_apDevices; // 0x14: each player's controller
    // 0x24: per player, two words from AInputDeviceManager for its input device
    // (-1 for none; set by SetController).
    T2Array<AInputDevicePort, 4> m_aDevices;
    T2Array<TINT, 4> m_aiUnk44;    // 0x44: cleared by the constructor
    TUINT8 m_aUnk54[0x60 - 0x54];
    // 0x60: per player, the slots around that player that enemies claim
    // (AAIBehaviour::GetFollowPosition).
    T2Array<AAttackSlots, 4> m_aAttackSlots;
    T2Array<TINT, 4> m_aiColourSlots;   // 0x2A0: which of the four slots TakeColourSlot has given out
    AColourMarkers m_oColourMarkers;        // 0x2B0
    T2Array<TUINT8, 4> m_aJoinOrder;  // 0x2DC: JoinPlayer stores the player index here
    TINT m_iMarkedPlayer;                // 0x2E0: the player whose nearby AI nodes Update marks next
    TFLOAT m_fMarkTime;              // 0x2E4: time left before the next marking
    TUINT8 m_aUnk2E8[0x2F0 - 0x2E8];
    TVector4 m_vSpawnPosition;          // 0x2F0: APropSectionRespawnPoint's slot 43 copies its spawn position here
    TArray<TINT> m_aColours;       // 0x300: the characters' colours (GetColour)

    static APlayerManager *ms_pSingleton;
};

inline TBOOL APlayerManager::IsSingletonCreated() { return ms_pSingleton != TNULL; }

inline APlayerEntity *APlayerManager::GetPlayer(TINT a_iIndex) const
{
    if (a_iIndex <= 3)
        return m_apPlayers[a_iIndex];
    return TNULL;
}

inline TUINT8 APlayerManager::ClaimJoinPlace(TUINT8 a_uiPlayer)
{
    for (TUINT8 i = 0; i <= 3; i++) {
        if (m_aJoinOrder[i] == 4) {
            m_aJoinOrder[i] = a_uiPlayer;
            return i;
        }
    }
    return 4;
}

inline void APlayerManager::ReplaceInJoinOrder(TINT a_iPlayer, TUINT8 a_uiNew)
{
    for (TUINT8 i = 0; i <= 3; i++) {
        if (m_aJoinOrder[i] == a_iPlayer) {
            m_aJoinOrder[i] = a_uiNew;
            return;
        }
    }
}

inline TUINT8 APlayerManager::FindJoinPlace(TINT a_iPlayer) const
{
    for (TUINT8 i = 0; i <= 3; i++) {
        if (m_aJoinOrder[i] == a_iPlayer)
            return i;
    }
    return 4;
}

#endif
