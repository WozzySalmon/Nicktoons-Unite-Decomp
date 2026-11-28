#ifndef GAME_ALINESHADER_H
#define GAME_ALINESHADER_H

#include "toshi/TShader.h"
#include "toshi/TMaterial.h"
#include "toshi/TMesh.h"
#include "toshi/TSingleton.h"

class TVector3;

// The shader that draws debug lines (0x10 bytes), its material and its mesh,
// as in OpenBarnyard (one header there too). The platform's classes derive
// from them in another unit (ALineShaderHAL, ALineMaterialHAL,
// ALineMeshHAL), so all three have constructors here. The file defines the
// shader first: the vtables come out in the reverse order. The own
// functions keep their addresses' names (the names are OpenBarnyard's).
// Unlike OpenBarnyard's, FlushLines isn't pure (it does nothing) and
// AddLines is. The code is in src/game/ALineShader.cpp.
//
// The platform shader's slot after FlushLines does nothing, the next one
// draws one line from four arguments (AddLineDirect), and the last does
// nothing. So AddLineDirect is second here, not first as in OpenBarnyard;
// which of the other two is AddLines and which AddTriangle, and their
// arguments, are OpenBarnyard's guesses (nothing else calls them).
class ALineShader : public TShader, public TSingleton<ALineShader> {
    TDECLARE_CLASS();

public:
    ALineShader();
    virtual ~ALineShader();

    virtual TBOOL Create();

    virtual TMaterial *CreateMaterial(const TCHAR *a_szName) = 0;
    virtual TMesh *CreateMesh(const TCHAR *a_szName) = 0;
    // Draws and clears the lines (inline: emitted after the static
    // initialiser, before the mesh's Render).
    virtual void FlushLines() __asm__("fn_7F04CB34");
    virtual void AddLines(const TVector3 *a_pStarts, const TVector3 *a_pEnds, const TUINT32 *a_pStartColours,
                          const TUINT32 *a_pEndColours, TINT a_iNumLines) = 0;
    virtual void AddLineDirect(const TVector3 &a_rcStart, const TVector3 &a_rcEnd, TUINT32 a_uiStartColour,
                               TUINT32 a_uiEndColour) = 0;
    virtual void AddTriangle(const TVector3 *a_pVertices, TUINT32 a_uiColour) = 0;
};

inline void ALineShader::FlushLines() {}

class ALineMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    ALineMaterial();
    virtual ~ALineMaterial();
};

// The destructor stores only TMesh's vtable: the inline ~TMesh stores it
// right after this class's, and GCC removes the first store.
class ALineMesh : public TMesh {
    TDECLARE_CLASS();

public:
    ALineMesh();
    virtual ~ALineMesh();

    virtual TBOOL Render() __asm__("fn_7F04CB38");
};

inline TBOOL ALineMesh::Render() { return TTRUE; }

#endif
