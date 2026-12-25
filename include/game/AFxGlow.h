#ifndef GAME_AFXGLOW_H
#define GAME_AFXGLOW_H

#include "game/ANTWorldEntityStaticMesh.h"

class AEntityParams;

// A glowing world entity (0x110 bytes, 16-aligned). "GlowOffset",
// "GlowSize", "AABBDimensions" and "StartOn" are read from the properties;
// the last one is toggled by AFxGlow::OnTriggered. The code is in
// src/game/AFxGlow.cpp.
class AFxGlow : public ANTWorldEntityStaticMesh {
    TDECLARE_CLASS();

public:
    AFxGlow();
    virtual ~AFxGlow();

    // Primary vtable slot 34 (the properties callback).
    virtual void ProcessParams(AEntityParams *a_pProperties);
    // Primary vtable slot 43: toggles StartOn and passes it on.
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData);

    const TCHAR *UnkStripped() TSTRIPPED; // stand-in for the original's ""

    TFLOAT m_fGlowSize;           // 0x100: "GlowSize", -1.0f by default
    TINT m_iStartOn;              // 0x104: "StartOn", 1 by default
    TUINT8 m_aUnk108[0x8];        // 0x108
};

inline const TCHAR *AFxGlow::UnkStripped() { return ""; }

#endif
