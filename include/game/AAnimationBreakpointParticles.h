#ifndef GAME_AANIMATIONBREAKPOINTPARTICLES_H
#define GAME_AANIMATIONBREAKPOINTPARTICLES_H

#include "game/AAnimationBreakpoint.h"
#include "game/AModelInstance.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"
#include "toshi/TNodeList.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "game/AParticleSystemGeneric.h"

class AAnimatableObject;
class AParticle;

extern TPString8 g_strPickupInvul __asm__("g_strPickupInvul");

// The node types of the manager's lists (defined in game/AGUIMessagePrompt.cpp).
class AParticleMeshNode;
class AParticleLibraryNode;
class AParticleDefinitionNode;
class AParticleMaterialNode;
class AParticleMaterialView;
class AParticleSystemView;
class AParticleManager;
struct AParticleQuadBatch;

// An int that starts at 0 when its owner is made.
struct AZeroInt {
    AZeroInt() { m_iValue = 0; }
    union {
        TINT m_iValue;
        void *m_pValue;
    };
};

// An empty first base: its constructor stores the object's address in the
// singleton before the lists are built, and the destructor clears it after
// they are gone.
class AParticleManagerSingleton {
public:
    inline AParticleManagerSingleton(AParticleManager *a_pManager);
    inline ~AParticleManagerSingleton();
};

// The manager of particle effects (0x160 bytes; AApplication's 0x30). Most of its unit is in
// game/AGUIMessagePrompt.cpp; the other functions keep their address names.
class AParticleManager : public AParticleManagerSingleton {
public:
    AParticleManager();
    ~AParticleManager();
    // Look a list's entry up by name (TNULL: none).
    AParticleLibraryNode *FindLibraryEntry(const TCHAR *a_szName);
    // The object of the a_iIndex-th entry of the list at 0x68.
    AParticleMaterialView *GetDefinitionAt(TINT a_iIndex);
    // The a_iIndex-th entry of the list at 0x24.
    AParticleLibraryNode *GetLibraryEntryAt(TINT a_iIndex);
    // The object of the entry with this name in the list at 0x68, as a number.
    TINT FindDefinition(const TCHAR *a_szName);
    // Makes the material of a texture "NAME.tga" and returns the texture's
    // record (fn_7F21D2C8; it doesn't use the manager).
    class ATextureLibrary *CreateTextureMaterial(class ASysMaterial **a_ppMaterial, const TCHAR *a_szName);
    // Adds a_fDelta to the time at 0x150 and returns 1 (fn_7F21F4C8).
    TINT AddTime(TFLOAT a_fDelta);
    // Steps the running effects by that time and clears it (returns 1).
    TINT UpdateEffects();
    // The update: the view planes, the running effects' particle counts by
    // their distance from the camera, then their batches.
    void Update();
    // Turns the quad's half sizes to the view and sets its four corners.
    void UpdateView();
    // Sizes the free mesh list and makes the effects' nodes.
    void CreateMeshes();
    // A batch with room for a_uiVertices vertices of the effects drawn with
    // a_pMaterial (the particle systems' render functions).
    AParticleQuadBatch *GetBatch(TUINT a_uiMinVertices, TUINT a_uiVertices, AParticleMaterialView *a_pMaterial);
    // Start-up: fills the five block pools of the paged particle arrays
    // and makes the 1024 particles (AApplication calls it).
    TBOOL CreatePools();
    // Sets the four tuning words after the manager's singleton (fn_7F21F6BC).
    void SetLimits(TINT a_iUnk);
    // Loads an effect file and the library inside it (fn_7F21DF2C); the
    // second reads the library from the properties (AParticleManager::ReadLibrary).
    TINT LoadLibrary(const TCHAR *a_szFile);
    TINT ReadLibrary(class PProperties &a_rProperties, TINT a_iUnk);
    void ClearLibrary();
    void Clear();
    void StopAllEffects();
    void Shutdown();
    AParticleSystemGeneric *StartEffect(const TPString8 &a_rName, const TVector4 &a_rcPosition, const TVector4 &a_rcDirection, TBOOL a_bUnk);
    // APickupSolid looks up an effect by name and then a bone inside it.
    AParticleSystemView *TakeEffect(const TCHAR *a_szName, const TCHAR *a_szPart);
    // The entry of the list at 0x68 that holds this object.
    AParticleMaterialNode *FindDefinitionNode(AParticleMaterialView *a_pObj);
    // Puts a finished effect back in its home list.
    void ReturnEffect(AParticleDefinitionNode *a_pNode);
    // Takes back a particle (AParticleEmitter's destructor passes each of
    // its particles to it).
    // Hands out a free particle, or TNULL (AParticleEmitter::NewParticle).
    AParticle *TakeParticle();
    void ReturnParticle(AParticle *a_pParticle);
    // Which kind of effect a type name is (0 to 4, 1 when unknown).
    TINT GetEffectKind(const TPString8 &a_rName);

    TNodeList<AParticleMeshNode> m_oUsedMeshes;      // 0x04
    TNodeList<AParticleMeshNode> m_oFreeMeshes;     // 0x14
    TNodeList<AParticleLibraryNode> m_oLibraries;     // 0x24
    TNodeList<AParticleDefinitionNode> m_oUpdatedSystems;     // 0x34
    TNodeList<AParticleDefinitionNode> m_oOtherSystems;     // 0x44
    AZeroInt m_oParticlePool;                   // 0x54
    TNodeList<AParticle> m_oFreeParticles; // 0x58
    TNodeList<AParticleMaterialNode> m_oMaterials;     // 0x68
    AZeroInt m_oDefinitionNodes;                   // 0x78
    TUINT8 m_aUnk7C[4];
    // 0x80: the six axis directions, then each frame the view's planes
    // turned around (fn_7F21F6E0).
    TVector4 m_avWorldPlanes[6];
    TINT m_iPlaneCount;                    // 0xE0
    TUINT8 m_aUnkE4[0xC];
    TVector4 m_vCornerBottomLeft;   // 0xF0: the four corners of a flat particle
    TVector4 m_vCornerBottomRight;  // 0x100
    TVector4 m_vCornerTopLeft;  // 0x110
    TVector4 m_vCornerTopRight;  // 0x120
    TVector4 m_vHalfRight; // 0x130: the quad's half width, turned to the camera
    TVector4 m_vHalfUp; // 0x140: and its half height
    TFLOAT m_fPendingTime;    // 0x150
    TUINT8 m_aUnk154[0xC];

    static AParticleManager *ms_pSingleton __asm__("g_pParticleManager");
};

inline AParticleManagerSingleton::AParticleManagerSingleton(AParticleManager *a_pManager)
{
    AParticleManager::ms_pSingleton = a_pManager;
}

inline AParticleManagerSingleton::~AParticleManagerSingleton()
{
    AParticleManager::ms_pSingleton = TNULL;
}

// The object at AAnimationBreakpointParticles+0x8. Its three functions only
// need that address, so their names are their addresses.
class AParticleTargetOption {
public:
    AParticleTargetOption();
    TBOOL Create(const PProperties *a_pProperties);
    AAnimatableObject *GetTarget(AAnimatableObject *a_pObject);

    TPooledString8 *m_pUnk00;
    TPString8 m_strUnk04;
};

// Starts a sprite or static particle effect ("Mode" is "Sprite" or "Static")
// at a bone ("Bone", "DoubleSided") of the object, as in OpenBarnyard's
// AAnimationBreakpointSoundParticle's Execute. 0x20 bytes. Its destructor is
// inline (its code is after the static initialiser in the original unit).
class AAnimationBreakpointParticles : public AAnimationBreakpoint {
    TDECLARE_CLASS();

public:
    AAnimationBreakpointParticles();

    virtual TBOOL Create(const PProperties *a_pProperties);
    virtual void Execute(AAnimatableObject *a_pObject, TFLOAT a_fTime);

    AParticleTargetOption m_oTargetOption;             // 0x8
    TINT m_iMode;                      // 0x10
    TPString8 m_strBone;              // 0x14
    TPString8 m_strDoubleSided;              // 0x18
    AParticleSystemGeneric *m_pEffect;           // 0x1C
};

#endif
