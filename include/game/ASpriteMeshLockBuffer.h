#ifndef GAME_ASPRITEMESHLOCKBUFFER_H
#define GAME_ASPRITEMESHLOCKBUFFER_H

#include "toshi/TVertexPoolResourceInterface.h"
#include "toshi/TIndexPoolResourceInterface.h"

// What Lock fills in (OpenToshi's ASpriteMeshLockBuffer): the vertex streams
// and the index buffer of the shader's current mesh.
struct ASpriteMeshLockBuffer {
    // The shader's constructor builds it in place; the two locks' own
    // constructors clear them.
    TVertexPoolResourceInterface::LockBuffer oVertices; // 0x0
    TIndexPoolResourceInterface::LockBuffer oIndices;   // 0x28
};

#endif
