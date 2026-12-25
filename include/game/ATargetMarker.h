#ifndef GAME_ATARGETMARKER_H
#define GAME_ATARGETMARKER_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"
#include "game/AConsoleVar.h"

// A 0x30-byte object with a position, a float and four ints and a vtable
// (_vt.13ATargetMarker) at 0x24. The int at 0x20 is the kind its callers pass to
// the constructor (0, 1, 2 and 5). Its constructor is
// ATargetMarker::ATargetMarker. GetDistanceScale scales a value between two console-variable
// limits by the distance from this position to the camera.
class ATargetMarker {
public:
    ATargetMarker(TINT a_iKind);
    virtual ~ATargetMarker();

    virtual void SetPosition(const TVector4 &a_rcPos) { m_vPos = a_rcPos; }
    virtual void SetOpacity(TFLOAT a_fOpacity) { m_fOpacity = a_fOpacity; }
    virtual void SetScalesWithDistance(TINT a_iScalesWithDistance) { m_iScalesWithDistance = a_iScalesWithDistance; }
    virtual void SetTarget(TINT a_iTarget) { m_iTarget = a_iTarget; }
    virtual void Reset();
    virtual void Update(TFLOAT a_fDeltaTime) {}
    virtual void UpdateModel() {}
    virtual void SetShown(TINT a_iShown) { m_iShown = a_iShown; }

    TFLOAT GetDistanceScale();

    // The original's TVector4 is 16-aligned: the class is 0x30 bytes and its
    // derived classes' data starts at 0x30.
    TVector4 m_vPos __attribute__((aligned(16))); // 0x00
    TFLOAT m_fOpacity;         // 0x10
    TINT m_iScalesWithDistance;           // 0x14
    TINT m_iShown;           // 0x18
    TINT m_iTarget;           // 0x1C
    TINT m_iKind;           // 0x20

    static AConsoleVar cvIconMaxScale;
    static AConsoleVar cvIconMaxRange;
    static AConsoleVar cvIconMinScale;
    static AConsoleVar cvIconMinRange;
};

#endif
