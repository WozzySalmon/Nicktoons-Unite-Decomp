#ifndef GAME_AJOINMANAGER_H
#define GAME_AJOINMANAGER_H

#include "game/AVibrationEntry.h"
#include "toshi/TSingleton.h"

// A TSingleton manager (pointer at AJoinManager::ms_pSingleton; vtable at 0xF0).
class AJoinManager : public TSingleton<AJoinManager> {
public:
    AJoinManager();
    virtual ~AJoinManager();

    // The commands are passed by value (the callers copy them).
    void AddLost(ADeviceCommand a_oCommand, TINT a_iValue);
    TBOOL TakeLost(ADeviceCommand a_oCommand, TINT *a_pOut);
    void AddJoined(const ADeviceCommand *a_pCommand);
    TBOOL HasJoined(ADeviceCommand a_oCommand);
    TBOOL IsLost(ADeviceCommand a_oCommand);
    TBOOL SetJoinedValues(const ADeviceCommand *a_pCommand, TINT a_i0, TINT a_i1, TINT a_i2);
    void Update(TFLOAT a_fDeltaTime);
    void JoinAllDevices(TINT a_iUnk);
    void AssignPlayers();
    void ClearLost();
    void ClearJoined();

    // 0x000: the empty TSingleton base still takes 4 bytes
    TUnk7F02F0BCArray m_oLostDevices; // 0x004
    TUnk7F02F0BCArray m_oJoinedDevices; // 0x078
    TINT m_iJoinMode;              // 0x0EC

};

#endif
