#ifndef GAME_T2GUIRECTANGLE_H
#define GAME_T2GUIRECTANGLE_H

#include "game/T2GUIElement.h"
#include "toshi/TVector2.h"

class T2GUITextureSection;

// A picture: the GUI element that draws one textured rectangle (0x70 bytes;
// the picture of the texture table's records, game/T2GUIRectangle.cpp). The
// vtable pointer is at 0x48.
class T2GUIRectangle : public T2GUIElement {
public:
    T2GUIRectangle();
    // The constructor above and this destructor are what member objects call.
    virtual ~T2GUIRectangle();
    virtual void Render();

    // Sets the width and height (stored at 0x34 and 0x38).
    void Create(TFLOAT a_fWidth, TFLOAT a_fHeight);
    // Sets the texture and the whole texture: (0, 0) to (1, 1).
    void SetWholeTexture(TINT a_iValue);
    // Sets the texture and the four corners' texture coordinates.
    void SetTextureAndUVs(void *a_pTexture, const TFLOAT *a_pf0, const TFLOAT *a_pf1,
                     const TFLOAT *a_pf2, const TFLOAT *a_pf3);
    void SetUV(const TVector2 *a_pUV0, const TVector2 *a_pUV1, const TVector2 *a_pUV2,
                     const TVector2 *a_pUV3);
    // Takes the texture and the four corners from a record of the texture table.
    void SetMaterial(const T2GUITextureSection *a_pEntry);
    void GetUV(TVector2 *a_pUV0, TVector2 *a_pUV1, TVector2 *a_pUV2, TVector2 *a_pUV3);

    void *m_pTexture;       // 0x4C: the texture (a record's 0x18)
    TVector2 m_aUV[4];    // 0x50: the corners' texture coordinates
};

#endif
