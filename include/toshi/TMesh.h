#ifndef TOSHI_TMESH_H
#define TOSHI_TMESH_H

#include "toshi/TObject.h"

class TMaterial;
class TShader;

// A mesh (0x10 bytes), as in OpenBarnyard. Its virtual functions are all
// inline: they are emitted after the static initialiser of
// src/toshi/TShader.cpp, which defines GetClass. The constructor is inline
// too: the derived meshes' constructors (game/ALineShader.cpp) inline it,
// and the linker removed TShader.cpp's copy (TSTRIPPED).
class TMesh : public TObject {
    TDECLARE_CLASS();

public:
    enum {
        State_Created = 1,
        State_Validated = 2,
    };

    TMesh() TSTRIPPED;

    // OpenBarnyard's. Inline; TShader.cpp's copy was removed by the linker.
    TBOOL IsCreated() const TSTRIPPED;

    virtual TBOOL Validate()
    {
        m_State |= State_Validated;
        return TTRUE;
    }
    virtual void Invalidate() { m_State &= ~State_Validated; }
    virtual TBOOL Create()
    {
        m_State |= State_Created;
        return TTRUE;
    }
    virtual TBOOL Render() { return TTRUE; }
    virtual void OnDestroy() { m_State &= ~State_Created; }

    virtual ~TMesh() {}

    TMaterial *m_pMaterial;  // 0x4
    TShader *m_pOwnerShader; // 0x8
    TUINT32 m_State;         // 0xC
};

// OpenBarnyard's, but in field order (ALineMesh's constructor).
inline TMesh::TMesh()
{
    m_pMaterial = TNULL;
    m_pOwnerShader = TNULL;
    m_State = 0;
}

inline TBOOL TMesh::IsCreated() const
{
    return m_State & State_Created;
}

#endif
