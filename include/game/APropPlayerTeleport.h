#ifndef GAME_APROPPLEYERTELEPORT_H
#define GAME_APROPPLEYERTELEPORT_H

#include "game/ANTWorldEntity.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/T2Vector.h"

class AEntityParams;
class APlayerEntity;

// One entry of the teleport list: a player and its remaining delay.
class TUnk7F132398Entry {
public:
    APlayerEntity *m_pPlayer; // 0x0
    TFLOAT m_fDelay;          // 0x4
};

// A teleport prop (0x140 bytes, alignment 16): its T2Vector holds the
// players waiting to be teleported, with a delay for each. The names of the
// virtual functions are the shared slot names; the other functions are named
// after their addresses.
class APropPlayerTeleport : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    APropPlayerTeleport();
    virtual ~APropPlayerTeleport();

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void Unk7F0828CC(AEntityParams *a_pProperties); // slot 34
    virtual void Unk7F084654(); // slot 35
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43


    TVector4 Unk7F13226C(TINT a_iIndex) const;
    void Unk7F132398();
    void Unk7F1324C8(TFLOAT a_fDelta, TINT a_iArg);
    void Unk7F1326CC();

    // Sets m_vUnkD0 (APlayerEntity's slot 11 copies the controller's
    // respawn position in). Taken by value: the copy goes through a
    // temporary. TSTRIPPED and defined after the class, so that this
    // class's unit doesn't emit a copy.
    void SetRespawnPoint(TVector4 a_vPoint) TSTRIPPED;
    static TFLOAT UnkStrippedMinusOne() TSTRIPPED;
    static TFLOAT UnkStrippedZero() TSTRIPPED;

    TVector4 m_vUnkD0;                            // 0xD0, "RespawnPoint"
    T2Vector<TUnk7F132398Entry, 8> m_oPlayers;    // 0xE0..0x123
    TINT m_iUnk124;                               // 0x124
    TINT m_iUnk128;                               // 0x128, "ForceUnshadow"
    TINT m_iUnk12C;                               // 0x12C, "TriggerOnce"
    TFLOAT m_fUnk130;                             // 0x130, "Delay"
    TUINT8 m_aUnk134[0xC];                        // 0x134..0x13F
};

inline void APropPlayerTeleport::SetRespawnPoint(TVector4 a_vPoint) { m_vUnkD0 = a_vPoint; }

#endif
