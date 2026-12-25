#ifndef GAME_ANTWORLDENTITYSTATICMESH_H
#define GAME_ANTWORLDENTITYSTATICMESH_H

#include "game/ANTWorldEntity.h"
#include "game/AStaticMesh.h"
#include "toshi/TPString8.h"

class AEntityParams;

// A world entity with a static mesh (0x100 bytes, 16-byte aligned). Its
// constructor builds the 0x30-byte mesh object at 0xD0 from the owner's
// rotation (0x50) and translation (0x60). Slot 34 reads the "Model" property
// and asks the manager at AStaticMeshManager::ms_pSingleton to attach it; slot 20 tests the
// model's bounding sphere against a list of 0x10-byte planes and changes the
// state word at 0xCC. The main vtable is lbl_80055498 (the overrides
// below are the slots that differ from ANTWorldEntity's); the TObject
// vtable, whose first slot is GetClass, is lbl_800556E0.
class ANTWorldEntityStaticMesh : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    ANTWorldEntityStaticMesh();
    ANTWorldEntityStaticMesh(const TPString8 &a_rName);
    virtual ~ANTWorldEntityStaticMesh(); // slot 1

    virtual void SetMatrix(const TMatrix44 &a_rcTransform); // slot 12
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual TINT IsVisible(); // slot 17
    virtual void SetVisible(TINT a_iVisible); // slot 18
    virtual void PreRenderUpdate(); // slot 22
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34

    virtual void UpdateVisibility(void *a_pPlanes, TINT a_iCount); // slot 20
    virtual void SetOpacity(TFLOAT a_fOpacity); // slot 23

    AStaticMesh m_oStaticMesh; // 0xD0..0xFF
};

#endif
