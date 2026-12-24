#ifndef GAME_TUNK80195D14_H
#define GAME_TUNK80195D14_H

#include "toshi/TInputDeviceController.h"
#include "toshi/TVector4.h"
#include "toshi/T2Array.h"
#include "game/TUnk7F0958F0.h"
#include "game/TUnkSingletonBase.h"
#include "game/TUnk7F1DF694.h"
#include "toshi/TArray.h"

class APlayerEntity;
class ANTWorldEntity;

// The players and their controllers: the object in lbl_80195D14 (its unit
// is not decompiled yet). Only the members decompiled units use.
struct TUnk80195D14Device {
    TINT m_iUnk0; // Unk7F027DA8
    TINT m_iUnk4; // Unk7F027DA0Dev
};

// 0x320 bytes (16-aligned); its vtable pointer, at 0x310, holds only the
// destructor.
class TUnk80195D14 : public TUnkSingletonBaseD<TUnk80195D14> {
public:
    TUnk80195D14() __asm__("fn_7F1C55BC");
    virtual ~TUnk80195D14();
    // Gives a_pDevice to the first player in the world that has none
    // (TFALSE when the device already has a player or none is free).
    TBOOL Unk7F1C5B08(TInputDevice *a_pDevice) __asm__("fn_7F1C5B08");
    // Returns TTRUE when a player was told (fn_7F0A2758).
    TBOOL Unk7F1C7358();
    TBOOL Unk7F1C6B18();
    TBOOL Unk7F1C6BE0();
    TBOOL Unk7F1C6D38();
    TBOOL Unk7F1C6E40();
    // The per-frame update (Unk7F06ADE0 calls it).
    void Unk7F1C63F8(TFLOAT a_fDeltaTime);
    // True when any player's IsPlayerControlled is true (no null check).
    TBOOL Unk7F1C64D0();
    TBOOL Unk7F1C653C(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    void Unk7F1C7568();
    // Called with a controller when a device changes (game/AControllerRemovedState.cpp).
    void Unk7F1C5E64(TInputDeviceController *a_pController);
    void Unk7F1C60F4(TINT a_iValue);
    // This and the four inlines below are TSTRIPPED and defined after the
    // class: the unit emits the vtable, so GCC would write out copies the
    // original doesn't have.
    TSTRIPPED static TBOOL IsSingletonCreated();
    // Walks m_apPlayers and returns the first one whose slot 81 succeeds.
    APlayerEntity *Unk7F1C73CC();
    // Gives player a_iPlayer the device and slot a_iSlot (TUnk801956B4's
    // command entries: 0x10, 0x14 and 0x18).
    void Unk7F1C5D64(TInputDevice *a_pDevice, TINT a_iPlayer, TINT a_iSlot, TINT a_iUnk18);
    // The character (APlayerEntity's 0x314) of the player on a controller, or 4.
    TINT Unk7F1C6990(TINT a_iController);
    // The colour of a character (the table at 0x30C).
    TINT Unk7F1C7440(TINT a_iCharacter);
    // Searches the four players for a position.
    TFLOAT Unk7F1C6710(const TVector4 &a_rcPos, TBOOL a_bActive);
    // Returns the index of the controller in m_aiControllers (5 if absent).
    TINT Unk7F1C69C4(void *a_pController);
    // Sets the controller of slot a_iIndex (and its two input words from the device).
    void Unk7F1C6060(TINT a_iIndex, TInputDevice *a_pDevice);
    // Moves player a_iFrom's device to player a_iTo (a sound when a_iTo
    // can't take it).
    void Unk7F1C6110(TINT a_iFrom, TINT a_iTo);
    // The average of the players' positions (returned by value: the caller
    // passes the result's address in r3 and this in r4).
    TVector4 Unk7F1C7134();
    // The claim slot of a player nearest a position (-1 without the player).
    TINT Unk7F1C7450(TINT a_iPlayer, const TVector4 &a_rcPos);
    void Unk7F1C7218(TINT a_iPlayer);
    // The player found near a_rPos (ACrocker aims its toy blast at it).
    APlayerEntity *Unk7F1C6644(const TVector4 &a_rPos, TBOOL a_bActive);
    // The number of players in play (unsigned: callers compare it with cmplwi).
    TUINT Unk7F1C6A0C();
    APlayerEntity *Unk7F1C67D4(const TVector4 &a_rPosition, TBOOL a_bCheck81,
                               TBOOL a_bCheck45, TFLOAT a_fMaxDistance);
    // The player with the fewest claimed slots (AAIBehaviour::GetFollowPosition).
    APlayerEntity *Unk7F1C68D4(TBOOL a_bActive, TINT *a_piIndex, TINT a_iFewest);
    APlayerEntity *Unk7F1C6AEC(TINT a_iId);
    // True when the player of controller a_iController has a_iUnk3A0 at 0x3A0 (5 means none).
    TBOOL Unk7F1C708C(TINT a_iController, TINT a_iUnk3A0);
    // Tells controller a_iController that player a_iUnk3A0 is its choice.
    void Unk7F1C6ED8(TINT a_iController, TINT a_iUnk3A0);
    void Unk7F1C6ED4(TINT a_iPair);
    void Unk7F1C70C4();
    void Unk7F1C7650();
    // Sets the players that are not null (slots 0 to 3).
    void Unk7F1C5AD4(APlayerEntity *a_pUnk0, APlayerEntity *a_pUnk1, APlayerEntity *a_pUnk2,
                     APlayerEntity *a_pUnk3);
    // Takes player a_iIndex's device away (Unk7F1C5B08 in reverse).
    void Unk7F1C5EB0(TINT a_iIndex);
    // Gives out the first free slot of m_aiUnk2A0 (4 when there is none).
    TINT Unk7F1C6A7C();
    void Unk7F1C6AD0(TINT a_iSlot);

    // The player in slot a_iIndex, or TNULL past the last one (inline: its
    // index test is in AFlyThroughState::OnInsertion).
    TSTRIPPED APlayerEntity *GetPlayer(TINT a_iIndex) const;

    // The index of the m_aUnk2DC entry holding a_iPlayer, or 4 (inline: the
    // destructor truncates the result once, after the loop).
    // Stores a_uiPlayer in the first free (4) m_aUnk2DC entry and returns
    // its index, or 4 when there is none.
    TSTRIPPED TUINT8 ClaimUnk2DC(TUINT8 a_uiPlayer);

    // Puts a_uiNew in the m_aUnk2DC entry holding a_iPlayer (inline: a
    // `break` in Unk7F1C5EB0 itself makes GCC peel the loop's first test).
    TSTRIPPED void ReplaceUnk2DC(TINT a_iPlayer, TUINT8 a_uiNew);

    TSTRIPPED TUINT8 FindUnk2DC(TINT a_iPlayer) const;

    // A T2Array: indexing it with a variable computes the array's address
    // before the index (lwzx base, index), unlike a plain array.
    T2Array<APlayerEntity *, 4> m_apPlayers; // 0x4
    T2Array<TINT, 4> m_aiControllers; // 0x14
    // 0x24: per player, two words from TUnk801956A0 for its input device
    // (-1 for none; set by Unk7F1C6060).
    T2Array<TUnk80195D14Device, 4> m_aDevices;
    T2Array<TINT, 4> m_aiUnk44;    // 0x44: cleared by the constructor
    TUINT8 m_aUnk54[0x60 - 0x54];
    // 0x60: per player, the slots around that player that enemies claim
    // (AAIBehaviour::GetFollowPosition).
    T2Array<TUnk7F0958F0, 4> m_aUnk60;
    T2Array<TINT, 4> m_aiUnk2A0;   // 0x2A0: which of the four slots Unk7F1C6A7C has given out
    TUnk7F1DF694 m_Unk2B0;        // 0x2B0
    T2Array<TUINT8, 4> m_aUnk2DC;  // 0x2DC: Unk7F1C5D64 stores the player index here
    TINT m_iUnk2E0;                // 0x2E0: the player whose nearby AI nodes Unk7F1C63F8 marks next
    TFLOAT m_fUnk2E4;              // 0x2E4: time left before the next marking
    TUINT8 m_aUnk2E8[0x2F0 - 0x2E8];
    TVector4 m_vecUnk2F0;          // 0x2F0: APropSectionRespawnPoint's slot 43 copies its spawn position here
    TArray<TINT> m_aColours;       // 0x300: the characters' colours (Unk7F1C7440)

    static TUnk80195D14 *ms_pSingleton __asm__("lbl_80195D14");
};

inline TBOOL TUnk80195D14::IsSingletonCreated() { return ms_pSingleton != TNULL; }

inline APlayerEntity *TUnk80195D14::GetPlayer(TINT a_iIndex) const
{
    if (a_iIndex <= 3)
        return m_apPlayers[a_iIndex];
    return TNULL;
}

inline TUINT8 TUnk80195D14::ClaimUnk2DC(TUINT8 a_uiPlayer)
{
    for (TUINT8 i = 0; i <= 3; i++) {
        if (m_aUnk2DC[i] == 4) {
            m_aUnk2DC[i] = a_uiPlayer;
            return i;
        }
    }
    return 4;
}

inline void TUnk80195D14::ReplaceUnk2DC(TINT a_iPlayer, TUINT8 a_uiNew)
{
    for (TUINT8 i = 0; i <= 3; i++) {
        if (m_aUnk2DC[i] == a_iPlayer) {
            m_aUnk2DC[i] = a_uiNew;
            return;
        }
    }
}

inline TUINT8 TUnk80195D14::FindUnk2DC(TINT a_iPlayer) const
{
    for (TUINT8 i = 0; i <= 3; i++) {
        if (m_aUnk2DC[i] == a_iPlayer)
            return i;
    }
    return 4;
}

#endif
