#ifndef TOSHI_TMODELSCENEOBJECT_H
#define TOSHI_TMODELSCENEOBJECT_H

#include "toshi/TTransformObject.h"

class TManagedModel;
class TModelInstance;

// A model instance placed in the world (0x90 bytes), made by
// TManagedModel::CreateSceneObject: OpenBarnyard's TSceneObject (there with
// the transform at 0x8 and a byte for the flags). Here TSceneObject is
// another class (a TObject, toshi/TSceneObject.cpp), so this one has
// a name of ours. The code is in src/toshi/TModelSceneObject.cpp.
class TModelSceneObject {
public:
    enum FLAGS {
        FLAGS_SKELETON_UPDATE = 1,
        FLAGS_DISTANCE_CULLING = 2,
        FLAGS_OPACITY = 4,
        FLAGS_HAS_INSTANCE = 8
    };

    TModelSceneObject();
    ~TModelSceneObject();

    TBOOL Create(TManagedModel *a_pModelRef);
    void DestroyModelInstance();
    void Update(TFLOAT a_fDeltaTime);
    TBOOL RenderIfVisible();
    void Delete();
    // OpenToshi's TModelInstance::SetTextureStages and SetTextureAlphas.
    void SetTextureStages(TINT8 a_iStage0, TINT8 a_iStage1, TINT8 a_iStage2, TINT8 a_iStage3);
    void SetTextureAlphas(TUINT8 a_uiAlpha0, TUINT8 a_uiAlpha1, TUINT8 a_uiAlpha2, TUINT8 a_uiAlpha3);
    // Removed by the linker (TSTRIPPED): only its 0.0f is left.
    void ResetShadeCoeff();

    // OpenBarnyard's TSceneObject::EnableDistanceCulling.
    void EnableDistanceCulling() { m_eFlags |= FLAGS_DISTANCE_CULLING; }
    // The distances the object fades out between (OpenBarnyard's
    // m_vFadeDistances), with the reciprocal of the fade range.
    void SetFadeDistances(TFLOAT a_fStart, TFLOAT a_fEnd)
    {
        m_fFadeStart = a_fStart;
        m_fFadeEnd = a_fEnd;
        m_fFadeRangeInv = 1.0f / (a_fEnd - a_fStart);
    }

    void EnableOpacity() { m_eFlags |= FLAGS_OPACITY; }
    // OpenBarnyard's TSceneObject::SetAlpha.
    void SetOpacity(TFLOAT a_fOpacity)
    {
        m_fOpacity = a_fOpacity;
        m_eFlags |= FLAGS_OPACITY;
    }

    TBOOL IsSkeletonUpdateEnabled() const
    {
        TBOOL bEnabled = TFALSE;
        if (m_eFlags & FLAGS_SKELETON_UPDATE)
            bEnabled = TTRUE;
        return bEnabled;
    }

    TManagedModel *m_pModelRef;         // 0x0
    TModelInstance *m_pModelInstance;   // 0x4
    TUINT8 m_aUnk08[8];                 // 0x8
    TTransformObject m_TransformObject; // 0x10
    TUINT32 m_eFlags;                   // 0x70
    TINT8 m_aTextureStages[4];          // 0x74
    TUINT8 m_aTextureAlphas[4];         // 0x78
    TFLOAT m_fFadeStart;                // 0x7C
    TFLOAT m_fFadeEnd;                  // 0x80
    TFLOAT m_fFadeRangeInv;             // 0x84
    TFLOAT m_fOpacity;                  // 0x88
    TFLOAT m_fShadeCoeff;               // 0x8C
};

#endif
