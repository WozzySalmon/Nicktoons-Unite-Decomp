#ifndef GAME_AWATERMESH_H
#define GAME_AWATERMESH_H

#include "toshi/TMesh.h"
#include "toshi/TVector3.h"

// The water mesh (0x24 bytes). Its new functions keep their addresses'
// names; Create takes flags and a vector, as OpenBarnyard's meshes' Create
// takes flags and sizes. The last two are inline (emitted after the
// material's destructor). The destructor stores only TMesh's vtable (as
// AStaticInstanceMesh's). The code is in src/game/AWaterShader.cpp.
class AWaterMesh : public TMesh {
    TDECLARE_CLASS();

public:
    virtual ~AWaterMesh();

    // Keeps the flags and the vector, then creates the mesh if Unk10 can.
    virtual TBOOL Create(TUINT32 a_uiFlags, const TVector3 &a_rVec) __asm__("fn_7F04EB1C");
    // Only calls Unk11.
    virtual void Unk9() __asm__("fn_7F04EAE8");
    virtual TBOOL Unk10() __asm__("fn_7F04ED8C");
    virtual void Unk11() __asm__("fn_7F04ED94");

    TUINT32 m_uiUnk10; // 0x10
    TUINT32 m_uiFlags; // 0x14
    TVector3 m_vUnk18; // 0x18
};

inline TBOOL AWaterMesh::Unk10() { return TTRUE; }
inline void AWaterMesh::Unk11() {}

#endif
