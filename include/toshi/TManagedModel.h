#ifndef TOSHI_TMANAGEDMODEL_H
#define TOSHI_TMANAGEDMODEL_H

#include "toshi/Defines.h"

class TModel;
class TUnk7F2A40E0;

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
    TBOOL Create(const TCHAR *a_szFileName) __asm__("fn_7F2A47C4");
    TBOOL Create2(void *a_pUnk) __asm__("fn_7F2A4874");
    TBOOL CreateFromTRB(const TCHAR *a_szFileName) __asm__("fn_7F2A48D0");
    TBOOL SetModel(TModel *a_pModel) __asm__("fn_7F2A492C");
    void Destroy() __asm__("fn_7F2A4938");
    TUnk7F2A40E0 *CreateSceneObject() __asm__("fn_7F2A498C");

    TModel *GetModel() const { return m_pModel; }

    TModel *m_pModel; // 0x0
};

#endif
