#ifndef GAME_AWORLDPROPSTATIC_H
#define GAME_AWORLDPROPSTATIC_H

#include "game/ANTWorldEntityStaticMesh.h"
#include "game/ATriggerUtil.h"

// A world prop with a static mesh (0x110 bytes), with ATriggerUtil at 0x100.
// Its source is src/game/AWorldPropStatic.cpp; the default constructor is
// AWorldPropStatic::AWorldPropStatic. Its main vtable is _vt.16AWorldPropStatic (the slots below
// differ from ANTWorldEntityStaticMesh's; tools/vtdecl.py), and
// _vt.16AWorldPropStatic.12ATriggerUtil is its table for ATriggerUtil, whose second slot is slot
// 34's function.
class AWorldPropStatic : public ANTWorldEntityStaticMesh, public ATriggerUtil {
    TDECLARE_CLASS();

public:
    AWorldPropStatic();
    // Takes the entity's pooled name (AWorldPropStatic::AWorldPropStatic calls
    // ANTWorldEntityStaticMesh::ANTWorldEntityStaticMesh).
    AWorldPropStatic(const TPString8 &a_rName);
    virtual ~AWorldPropStatic(); // slot 1

    virtual void SetMatrix(const TMatrix44 &a_rcTransform); // slot 12
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34

    TUINT8 m_aUnk108[0x110 - 0x108]; // 0x108..0x10F
};

#endif
