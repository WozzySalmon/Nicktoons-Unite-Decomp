#ifndef TOSHI_TMANAGEDMODEL_H
#define TOSHI_TMANAGEDMODEL_H

#include "toshi/Defines.h"

class TModel;
class TModelSceneObject;

// Holds one model (4 bytes). Named after OpenBarnyard's TManagedModel, whose
// CreateSceneObject is the same; the rest is older (no model manager here).
// The code is in src/toshi/TManagedModel.cpp; the functions whose names are
// unknown keep their address names.
class TManagedModel {
public:
    TManagedModel();
    ~TManagedModel();

    // Loads the model: a ".trb" or ".trz" file with CreateFromTRB, any
    // other name through the renderer.
    TBOOL Create(const TCHAR *a_szFileName);
    TBOOL Create2(void *a_pUnk);
    TBOOL CreateFromTRB(const TCHAR *a_szFileName);
    TBOOL SetModel(TModel *a_pModel);
    void Destroy();
    TModelSceneObject *CreateSceneObject();

    TModel *GetModel() const { return m_pModel; }

    TModel *m_pModel; // 0x0
};

#endif
