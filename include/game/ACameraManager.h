#ifndef GAME_ACAMERAMANAGER_H
#define GAME_ACAMERAMANAGER_H

#include "toshi/Defines.h"
#include "toshi/TSingleton.h"
#include "toshi/TString8.h"

// The camera manager, at AApplication+0x34 (ACameraManager::ms_pSingleton holds it). Kept
// out of AApplication.h so ACameraHelper can use it without pulling in
// <new> (its .rodata has no "bad_alloc").
class AFreeCamera;
class ACameraHelper;
class ACameraManager : public TSingleton<ACameraManager> { // 0x38 bytes
public:
    ACameraManager();
    ~ACameraManager();
    TBOOL Init();
    void Shutdown();
    void Update(TFLOAT a_fDeltaTime);
    AFreeCamera *GetCurrentCamera();
    AFreeCamera *GetCamera(TINT a_iIndex);

    AFreeCamera *m_pCurrentCamera;         // 0x4
    AFreeCamera *m_apCameras[4];  // 0x8
    ACameraHelper *m_pCurrentHelper;      // 0x18
    ACameraHelper *m_apHelpers[4];  // 0x1C
    TString8 m_strUnk2C;          // 0x2C
};

#endif
