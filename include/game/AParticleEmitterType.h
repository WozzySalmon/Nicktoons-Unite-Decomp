#ifndef GAME_APARTICLEEMITTERTYPE_H
#define GAME_APARTICLEEMITTERTYPE_H

#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/T2DList.h"
#include "toshi/TVector2.h"
#include "toshi/T2Vector.h"

class TSkeletonInstance;
class TManagedModel;
class TClass;
class AParticleAffector;
class AParticleEmitStrategy;
class PProperties;

// An entry of AParticleEmitterType's list at 0xD0 (0x18 bytes, allocated
// with TMalloc and freed with TFree): the list node, then four floats read
// from a four-value property array (AParticleEmitterType::Create).
struct ATextureFrame : public T2DList<ATextureFrame>::Node {
    // Copies the rectangle, not the list links.
    ATextureFrame &operator=(const ATextureFrame &a_rOther)
    {
        m_vUV = a_rOther.m_vUV;
        m_fWidth = a_rOther.m_fWidth;
        m_fHeight = a_rOther.m_fHeight;
        return *this;
    }

    TVector2 m_vUV;    // 0x8: the rectangle's corner
    TFLOAT m_fWidth;   // 0x10
    TFLOAT m_fHeight;  // 0x14
};

// An emitter type (0xF0 bytes; its code is in game/AParticleEmitter.cpp). It
// reads its affectors and tests and passes itself to them. The members other
// units read keep their names; the constructor shows the rest.
class AParticleEmitterType : public TObject, public T2DList<AParticleEmitterType>::Node {
    TDECLARE_CLASS();

public:
    typedef T2Vector<AParticleAffector *, 10> AffectorVector;

    AParticleEmitterType();
    virtual ~AParticleEmitterType();

    // Reads the type's properties and makes its emit strategy, affectors and
    // UV entries (AParticleEmitterType::Create).
    void Create(const PProperties *a_pProperties);
    // Tints the two initial colours (into m_uiStartColour and m_uiEndColour) and the
    // affectors by a_uiColour's red, green and blue, unless the type has
    // "DisableAmbientEffect". Called by the "ParticleSystemType" list
    // node's second slot (game/AGenericParticles.cpp).
    void TintColours(TUINT32 a_uiColour);

    // Whether all of a_uiFlags are set in m_uiFlags. TintColours tests
    // "DisableAmbientEffect" this way: the inlined compare is with the mask,
    // not with 0, so the compiler does not reuse the masked value as a zero.
    // Stripped and defined after the class: the original's emitter file has
    // no copy of it.
    TBOOL HasFlags(TUINT32 a_uiFlags) const TSTRIPPED;

    // The emitter's class ("ClassName", from AParticleEmitter's subclasses).
    const TClass *m_pEmitterClass; // 0x0C
    class ASysMaterial *m_pMaterial;     // 0x10: the "MaterialName" index from AParticleManager::FindDefinition
    TFLOAT m_fEmitStartTime;   // 0x14: "EmitStartTime"
    TFLOAT m_fEmitEndTime;   // 0x18: "EmitEndTime"
    // The ranges read from the property arrays of the same names (a single
    // "EmitRate" value fills both of its entries).
    TFLOAT m_afEmitRate[2];          // 0x1C: AProjectileCleft reads the first
    TFLOAT m_afLifeTime[2];          // 0x24: "ParticleLifeTime"
    TFLOAT m_afInitSpeed[2];         // 0x2C: "ParticleInitSpeed"
    TFLOAT m_afInitAngle[6];         // 0x34: "ParticleInitAngle" (0.0f without it)
    TFLOAT m_afInitAngularSpeed[6];  // 0x4C: "ParticleInitAngularSpeed"
    TFLOAT m_afSize[2];              // 0x64: "ParticleSize"
    // "ParticleInitColour" (four or eight 0-255 values): the first colour,
    // and the second (the first again if there are not eight values).
    TUINT32 m_uiBaseStartColour; // 0x6C: 0xFFFFFFFF at first
    TUINT32 m_uiBaseEndColour; // 0x70: 0xFFFFFFFF at first
    TUINT32 m_uiStartColour; // 0x74: a colour (AParticleColour fades from it)
    TUINT32 m_uiEndColour; // 0x78: the colour it fades to
    AffectorVector m_oAffectors; // 0x7C
    TINT m_iNumToPreEmit;     // 0xA8: "NumToPreEmit" (AShieldTimmy, AShieldJimmy, AShieldBob set it)
    AParticleEmitStrategy *m_pEmitStrategy; // 0xAC: the "EmitStrategy" (deleted with the type)
    TINT m_iMaxEmitCount;     // 0xB0: "MaxEmitCount", the most live particles (no limit if not above 0)
    TUINT8 m_aUnkB4[0xC0 - 0xB4];
    TVector4 m_vAxis; // 0xC0: the "Axis" of a "Billboard" type (w 1.0f), copied into new particles
    T2DList<ATextureFrame> m_oFrames; // 0xD0: the "UV" entries the quad and sprite emitters pick from
    TFLOAT m_fFramesPerSecond;   // 0xD8: "UVFramesPerSecond", 30.0f at first
    // Flags: 1 "CanBeCulled", 2 "AnimateUVs", 4 "LoopUVs", 8 "Billboard",
    // 0x10 "SyncToEmitterPos" (AParticleAttractor's position follows the
    // emitter), 0x20 "DisableAmbientEffect".
    TUINT32 m_uiFlags; // 0xDC
    TManagedModel *m_pModel; // 0xE0: the "Model" (the mesh emitter reads a listener list at 0x30)
    TSkeletonInstance *m_pSkeleton; // 0xE4: an instance of the model's skeleton
    TUINT8 m_aUnkE8[0xF0 - 0xE8];
};

inline TBOOL AParticleEmitterType::HasFlags(TUINT32 a_uiFlags) const { return (m_uiFlags & a_uiFlags) == a_uiFlags; }

#endif
