#ifndef GAME_T2GUIRENDERER_H
#define GAME_T2GUIRENDERER_H

#include "toshi/Defines.h"
#include "toshi/T2GUITransform.h"

// The abstract base of the GUI renderer (0x20 bytes; the vtable _vt.13T2GUIRenderer
// has 14 slots, most of them pure virtual). It holds the renderer's current
// transform and one value after it. Code in game/T2GUIRenderer.cpp.
class T2GUIRenderer {
public:
    T2GUIRenderer();
    virtual ~T2GUIRenderer();

    // Makes the material of a texture (and drops it again), looks a texture
    // up by name and tells the size of a material.
    virtual void *CreateMaterial(void *a_pTexture) = 0;
    virtual void *CreateMaterialFromName(const TCHAR *a_szName) = 0;
    virtual void DestroyMaterial(void *a_pMaterial) = 0;
    virtual void *GetTexture(const TCHAR *a_szName) = 0;
    virtual TINT GetWidth(void *a_pMaterial) = 0;
    virtual TINT GetHeight(void *a_pMaterial) = 0;
    virtual void BeginScene() = 0;
    virtual void EndScene() = 0;
    virtual void SetMaterial(void *a_pMaterial) = 0;
    // Copies the transform into the renderer.
    virtual void SetTransform(const T2GUITransform &a_rTransform);
    // Stores the value at 0x18.
    virtual void SetColour(TINT a_iColour);
    // Draws the rectangle between two corners with the texture coordinates of
    // two opposite corners.
    virtual void RenderRectangle(const TVector2 &a_rMin, const TVector2 &a_rMax, const TVector2 &a_rUV0,
                                 const TVector2 &a_rUV1) = 0;
    virtual void RenderTriStrip(TVector2 *a_pVertices, TVector2 *a_pUVs, TUINT32 a_uiCount) = 0;

    T2GUITransform m_oTransform; // 0x0
    TINT m_iColour;               // 0x18
};

#endif
