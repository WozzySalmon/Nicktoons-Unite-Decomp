#ifndef GAME_A2GUIRENDERER_H
#define GAME_A2GUIRENDERER_H

#include "game/T2GUIRenderer.h"

class AGUIDisplayContext;
class ASpriteShader;

// The game's GUI renderer (0x30 bytes, vtable _vt.13A2GUIRenderer, code in
// game/AGUIAnimatedPicture.cpp): T2GUIRenderer drawn through the sprite shader of a
// GUI display context. Its materials are sprite materials, its textures
// the texture manager's (ATextureLibraryManager::ms_pSingleton).
class A2GUIRenderer : public T2GUIRenderer {
public:
    A2GUIRenderer(AGUIDisplayContext *a_pDisplayContext);
    virtual ~A2GUIRenderer();

    virtual void *CreateMaterial(void *a_pTexture);
    virtual void *CreateMaterialFromName(const TCHAR *a_szName);
    virtual void DestroyMaterial(void *a_pMaterial);
    virtual void *GetTexture(const TCHAR *a_szName);
    virtual TINT GetWidth(void *a_pMaterial);
    virtual TINT GetHeight(void *a_pMaterial);
    // Begin and end a scene: the context's scale is set from the display's
    // size over the root element's for the scene, then put back.
    virtual void BeginScene();
    virtual void EndScene();
    // A_pMaterial, or the shader's fill material for TNULL.
    virtual void SetMaterial(void *a_pMaterial);
    virtual void SetTransform(const T2GUITransform &a_rTransform);
    virtual void RenderRectangle(const TVector2 &a_rMin, const TVector2 &a_rMax, const TVector2 &a_rUV0,
                                 const TVector2 &a_rUV1);
    virtual void RenderTriStrip(TVector2 *a_pVertices, TVector2 *a_pUVs, TUINT32 a_uiCount);

    // Scales a point from the display's pixels into the root element's.
    void ScaleCoords(TFLOAT *a_pfX, TFLOAT *a_pfY);

    AGUIDisplayContext *m_pDisplayContext; // 0x20
    ASpriteShader *m_pShader;              // 0x24
    TFLOAT m_fScaleX;                      // 0x28: the context's own, kept during a scene
    TFLOAT m_fScaleY;                      // 0x2C
};

#endif
