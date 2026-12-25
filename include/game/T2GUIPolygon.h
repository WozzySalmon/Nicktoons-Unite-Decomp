#ifndef GAME_T2GUIPOLYGON_H
#define GAME_T2GUIPOLYGON_H

#include "game/T2GUIElement.h"

// The GUI element made by T2GUIPolygon::T2GUIPolygon (0x60 bytes). T2GUIPolygon::T2GUIPolygon calls
// T2GUIElement's constructor (T2GUIElement::T2GUIElement) and overwrites the vptr at 0x48,
// so this derives from T2GUIElement.
class T2GUIPolygon : public T2GUIElement {
public:
    T2GUIPolygon();
    virtual ~T2GUIPolygon();
    virtual void Render();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight);
    virtual TBOOL IsPointInside(const TFLOAT *a_pfPoint);
    // Allocates a_iCount positions and a_iCount texture coordinates.
    void CreateBuffers(TINT a_iCount);
    void CreateMetalBackground();
    void CreateMetalOverlay(TFLOAT *a_pfValue);

    void *m_pMaterial;      // 0x4C: the picture's material
    TINT m_iMaxPoints;       // 0x50: how many points the arrays hold
    TFLOAT *m_pVertices; // 0x54: positions (two floats each)
    TFLOAT *m_pUVs; // 0x58: texture coordinates (two floats each)
    TINT m_iSizeValid;       // 0x5C: 1 once the size has been worked out
};

#endif
