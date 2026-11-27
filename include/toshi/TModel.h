#ifndef TOSHI_TMODEL_H
#define TOSHI_TMODEL_H

#include "toshi/Defines.h"

class TModelInstance;

// A loaded model (OpenBarnyard's TModel), with only what the scene objects
// and TManagedModel use. Its vtable pointer is at 0xDC. The code is in
// game/Unk7F2A4DB4.cpp, not decompiled yet: the functions keep their address
// names.
class TModel {
public:
    TModelInstance *CreateInstance() __asm__("fn_7F2A566C");

    TUINT8 m_aUnk00[8];         // 0x0
    TINT m_iNumLODs;            // 0x8
    TUINT8 m_aUnk0C[0x14];      // 0xC
    TFLOAT m_aBoundingSphere[4]; // 0x20: the first LOD's (centre, radius)
    TUINT8 m_aUnk30[0x90];      // 0x30
    TFLOAT m_aLODDistances[7];  // 0xC0: LOD i + 1 is used beyond distance i
    // 0xDC: the vtable pointer.

    virtual void Unk00();
    virtual void Unk01();
    // Called by TManagedModel::Destroy; the name is unknown.
    virtual void Unk02();
};

// One instance of a model (OpenToshi's TModelInstance), with only what the
// scene objects use.
class TModelInstance {
public:
    void Delete() __asm__("fn_7F2A5748");
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F2A57B4");
    void Render() __asm__("fn_7F2A57D8");

    TModel *GetModel() const { return m_pModel; }
    void SetLOD(TINT a_iLOD) { m_iCurrentLOD = a_iLOD; }

    TModel *m_pModel;      // 0x0
    TUINT8 m_aUnk04[0x10]; // 0x4
    TINT m_iCurrentLOD;    // 0x14
};

#endif
