#ifndef GAME_AMULTIVIEWPORTMANAGER_H
#define GAME_AMULTIVIEWPORTMANAGER_H

#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "toshi/TMatrix44.h"
#include "toshi/TObject.h"
#include "toshi/TCameraObject.h"
#include "toshi/TSingleton.h"
#include "toshi/TViewport.h"

// The owner of the split-screen viewports and cameras (0x74 bytes), with
// four viewport/camera pairs, as in OpenToshi's viewport managers.
class AMultiViewportManager : public TObject, public TSingleton<AMultiViewportManager> {
    TDECLARE_CLASS();

public:
    AMultiViewportManager();
    virtual ~AMultiViewportManager();
    // Stand-in for the stripped inline member whose "" follows bad_alloc.
    const TCHAR *UnkStripped() TSTRIPPED;

    void DestroyViewports();
    void Render(TFLOAT a_fDeltaTime);
    TINT GetCurrentViewport() const;
    void SetUpCamera(TCameraObject *a_pCamera, const TMatrix44 &a_rMatrix,
                     const AFreeCamera &a_rInfo);
    virtual void DestroyAll();

    TUINT8 m_aUnk08[0x40];       // 0x8..0x47
    TViewport *m_apViewports[4]; // 0x48
    TCameraObject *m_apCameras[4]; // 0x58
    TINT m_iNumViewports;               // 0x68
    TUINT8 m_aUnk6C[4];          // 0x6C
    TINT m_iCurrentViewport;               // 0x70
};

#endif
