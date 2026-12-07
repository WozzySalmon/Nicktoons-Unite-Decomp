#ifndef GAME_TUNK80195D14_H
#define GAME_TUNK80195D14_H

#include "toshi/TInputDeviceController.h"
#include "toshi/TVector4.h"
#include "toshi/T2Array.h"
#include "game/TUnk7F0958F0.h"

class APlayerEntity;
class ANTWorldEntity;

// The object at the players' 0x2B0 (its size is unknown). It holds four
// (flag, effect) pairs from 0x0 and a mode at 0x24; TUnk7F1DF694::Unk7F1DFD80 sets the
// mode and, when it changes, passes each flagged effect one of two floats
// (fn_7F22C340).
class TUnk80195D142B0 {
public:
    void Unk7F1DFD80(TINT a_iMode) __asm__("Unk7F1DFD80__12TUnk7F1DF694i");
    // AGiantClam passes the target and a grab/release flag.
    void Unk7F1DFDFC(ANTWorldEntity *a_pTarget, TINT a_iUnk) __asm__("Unk7F1DFDFC__12TUnk7F1DF694ii");
    // TUnk7F1DF694::Unk7F1DF8B0 (its per-frame update).
    void Unk7F1DF8B0() __asm__("fn_7F1DF8B0");

    TUINT8 m_aUnk00[0x24];
    TINT m_iMode; // 0x24
};

// The players and their controllers: the object in lbl_80195D14 (its unit
// is not decompiled yet). Only the members decompiled units use.
// One player's claim slots, 0x90 bytes apart: TUnk7F0958F0 is 0x84 bytes
// here and is followed by 0xC unknown bytes, as in AEnemy's copy at 0x310.
struct TUnk80195D14Slots {
    TUnk7F0958F0 m_oSlots;  // 0x00
    TUINT8 m_aUnk84[0xC];   // 0x84..0x8F
};

struct TUnk80195D14Device {
    TINT m_iUnk0; // Unk7F027DA8
    TINT m_iUnk4; // Unk7F027DA0Dev
};

class TUnk80195D14 {
public:
    TBOOL Unk7F1C5B08(TInputDevice *a_pDevice) __asm__("fn_7F1C5B08");
    // Returns TTRUE when a player was told (fn_7F0A2758).
    TBOOL Unk7F1C7358();
    TBOOL Unk7F1C6B18();
    TBOOL Unk7F1C6BE0();
    TBOOL Unk7F1C6D38();
    TBOOL Unk7F1C6E40();
    // The per-frame update (Unk7F06ADE0 calls it).
    void Unk7F1C63F8(TFLOAT a_fDeltaTime);
    // True when any player's Unk7F080388 is true (no null check).
    TBOOL Unk7F1C64D0();
    TBOOL Unk7F1C653C(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    void Unk7F1C7568();
    // Called with a controller when a device changes (game/AControllerRemovedState.cpp).
    void Unk7F1C5E64(TInputDeviceController *a_pController);
    void Unk7F1C60F4(TINT a_iValue);
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    // Walks m_apPlayers and returns the first one whose slot 81 succeeds.
    APlayerEntity *Unk7F1C73CC();
    void Unk7F1C5D64(TObject *a_pObject, TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2,
                     void *a_pEntry, TINT a_iUnk3, TINT a_iIndex) __asm__("fn_7F1C5D64");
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
    void Unk7F1C6110(TINT a_iPlayer, TINT a_iValue) __asm__("fn_7F1C6110");
    // The average of the players' positions, in a_rOut.
    static TVector4 &Unk7F1C7134(TVector4 &a_rOut, TUnk80195D14 *a_pPlayers);
    // The claim slot of a player nearest a position (-1 without the player).
    TINT Unk7F1C7450(TINT a_iPlayer, const TVector4 &a_rcPos);
    void Unk7F1C7218(TINT a_iPlayer);
    // The player found near a_rPos (ACrocker aims its toy blast at it).
    APlayerEntity *Unk7F1C6644(const TVector4 &a_rPos, TBOOL a_bActive);
    // The number of players in play (unsigned: callers compare it with cmplwi).
    TUINT Unk7F1C6A0C();
    APlayerEntity *Unk7F1C67D4(const TVector4 &a_rPosition, TBOOL a_bCheck81,
                               TBOOL a_bCheck45, TFLOAT a_fMaxDistance);
    // The player with the fewest claimed slots (AAIBehaviour::Unk7F1B79E8).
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
    void Unk7F1C5EB0(TINT a_iIndex) __asm__("fn_7F1C5EB0");
    // Gives out the first free slot of m_aiUnk2A0 (4 when there is none).
    TINT Unk7F1C6A7C();
    void Unk7F1C6AD0(TINT a_iSlot);

    // The player in slot a_iIndex, or TNULL past the last one (inline: its
    // index test is in AFlyThroughState::OnInsertion).
    APlayerEntity *GetPlayer(TINT a_iIndex) const { return (a_iIndex <= 3) ? m_apPlayers[a_iIndex] : TNULL; }

    TUINT32 m_uiUnk00;
    // A T2Array: indexing it with a variable computes the array's address
    // before the index (lwzx base, index), unlike a plain array.
    T2Array<APlayerEntity *, 4> m_apPlayers; // 0x4
    T2Array<TINT, 4> m_aiControllers; // 0x14
    // 0x24: per player, two words from TUnk801956A0 for its input device
    // (-1 for none; set by Unk7F1C6060).
    T2Array<TUnk80195D14Device, 4> m_aDevices;
    TUINT8 m_aUnk44[0x60 - 0x44];
    // 0x60: per player, the slots around that player that enemies claim
    // (AAIBehaviour::Unk7F1B79E8).
    T2Array<TUnk80195D14Slots, 4> m_aUnk60;
    T2Array<TINT, 4> m_aiUnk2A0;   // 0x2A0: which of the four slots Unk7F1C6A7C has given out
    TUnk80195D142B0 m_Unk2B0;      // 0x2B0
    TUINT8 m_aUnk2D8[0x2E0 - 0x2D8];
    TINT m_iUnk2E0;                // 0x2E0: the player whose nearby AI nodes Unk7F1C63F8 marks next
    TFLOAT m_fUnk2E4;              // 0x2E4: time left before the next marking
    TUINT8 m_aUnk2E8[0x2F0 - 0x2E8];
    TVector4 m_vecUnk2F0;          // 0x2F0: APropSectionRespawnPoint's slot 43 copies its spawn position here
    TUINT8 m_aUnk300[0xC];         // 0x300..0x30B
    TINT *m_piUnk30C;              // 0x30C: the characters' colours (Unk7F1C7440)

    static TUnk80195D14 *ms_pSingleton __asm__("lbl_80195D14");
};

#endif
