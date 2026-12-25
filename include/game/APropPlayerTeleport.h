#ifndef GAME_APROPPLEYERTELEPORT_H
#define GAME_APROPPLEYERTELEPORT_H

#include "game/ANTWorldEntity.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/T2Vector.h"

class TPString8;
class AEntityParams;
class APlayerEntity;

// One entry of the teleport list: a player and its remaining delay.
class ATeleportEntry {
public:
    APlayerEntity *m_pPlayer; // 0x0
    TFLOAT m_fDelay;          // 0x4
};

// A teleport prop (0x140 bytes, alignment 16): its T2Vector holds the players
// waiting to be teleported, with a delay for each. The names of the virtual
// functions are the shared slot names.
class APropPlayerTeleport : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    APropPlayerTeleport();
    virtual ~APropPlayerTeleport();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34
    virtual void PostCreate(); // slot 35
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43


    TVector4 GetPlayerSpot(TINT a_iIndex) const;
    void AddPlayers();
    void UpdateTeleports(TFLOAT a_fDelta, TINT a_iArg);
    void TeleportAll();

    // Sets m_vRespawnPoint (APlayerEntity's slot 11 copies the controller's
    // respawn position in). Taken by value: the copy goes through a
    // temporary. TSTRIPPED and defined after the class, so that this
    // class's unit doesn't emit a copy.
    void SetRespawnPoint(TVector4 a_vPoint) TSTRIPPED;
    static TFLOAT UnkStrippedMinusOne() TSTRIPPED;
    static TFLOAT UnkStrippedZero() TSTRIPPED;

    TVector4 m_vRespawnPoint;                            // 0xD0, "RespawnPoint"
    T2Vector<ATeleportEntry, 8> m_oPlayers;    // 0xE0..0x123
    TINT m_iArmed;                               // 0x124
    TINT m_iTriggerOnce; // 0x128: "TriggerOnce"
    TINT m_iForceUnshadow; // 0x12C: "ForceUnshadow"
    TFLOAT m_fDelay;                             // 0x130, "Delay"
    TUINT8 m_aUnk134[0xC];                        // 0x134..0x13F
};

inline void APropPlayerTeleport::SetRespawnPoint(TVector4 a_vPoint) { m_vRespawnPoint = a_vPoint; }

#endif
