#ifndef GAME_TUNK7F05ABDC_H
#define GAME_TUNK7F05ABDC_H

#include "toshi/Defines.h"
#include "game/AModelInstance.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TRef.h"
#include "toshi/TString8.h"
#include "toshi/TVector3.h"
#include "toshi/TFile.h"

class TManagedModel;
class TUnk7F0674F8;
class ACollisionModelSet;

// A loaded model with its list of AModelInstance references (0x58 bytes,
// vtable at 0x54), made from a model file name. Its code is in
// game/Unk7F055728.cpp (fn_7F05ABDC, the constructor with the first
// argument, and fn_7F05AD30, the one without). The name is from the
// address; nothing in the game names it.
class TUnk7F05ABDC {
public:
    typedef T2DynamicVector<TRef<AModelInstance> > RefVector;

    TUnk7F05ABDC(TINT a_iFromFile, const TString8 &a_rPath, const TString8 &a_rName) __asm__("fn_7F05ABDC");
    virtual ~TUnk7F05ABDC();

    // Makes the short (at most 8 characters) model name out of a path.
    void GetShortName(const TString8 &a_rPath, TString8 &a_rOut) __asm__("fn_7F05B3CC");
    TUnk7F05ABDC(TFile *a_pFile, const TString8 &a_rPath) __asm__("fn_7F05AD30");
    // Makes a new model instance of the model and keeps a reference.
    TRef<AModelInstance> CreateInstance() __asm__("fn_7F05B10C");
    void Unk7F05B290(AModelInstance *a_pInstance) __asm__("fn_7F05B290");
    void UpdateInstances(TFLOAT a_fDeltaTime) __asm__("fn_7F05B5C0");
    void RenderInstances() __asm__("fn_7F05B68C");
    // A unique instance name: the short name and a running number below 1000.
    TString8 MakeInstanceName(const TString8 &a_rPath) __asm__("fn_7F05B4E8");
    TManagedModel *LoadModel(TFile *a_pFile, const TString8 &a_rPath) __asm__("fn_7F05AFAC");
    TManagedModel *LoadModel(const TString8 &a_rPath) __asm__("fn_7F05B034");
    void UpdateCollision();
    // Always returns TFALSE.
    TBOOL CreateCollision() __asm__("fn_7F05AF44");

    TINT m_iUnk00;                     // 0x0: a running number
    TManagedModel *m_pModel;           // 0x4
    TString8 m_oName;                  // 0x8
    RefVector m_oRefs;                 // 0x14: vptr at 0x28
    TVector3 m_vUnk2C;                 // 0x2C
    TVector3 m_vUnk38;                 // 0x38
    ACollisionModelSet *m_pCollision;        // 0x44: the 0x94-byte collision set
    TINT m_iUnk48;                     // 0x48
    TINT m_iUnk4C;                     // 0x4C
    TINT m_iUnk50;                     // 0x50
};

// The reference vector's Size() is the template instance AApplication.o
// offers (fn_7F00625C); the entry's users call it out of line.
template <> TINT T2DynamicVector<TRef<AModelInstance> >::Size() const __asm__("fn_7F00625C");

#endif
