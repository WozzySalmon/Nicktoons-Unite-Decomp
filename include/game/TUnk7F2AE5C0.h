#ifndef GAME_TUNK7F2AE5C0_H
#define GAME_TUNK7F2AE5C0_H

#include "game/TUnkGUIElement.h"
#include "toshi/TVector2.h"

class TUnk7F2AECAC;

// A picture: the GUI element that draws one textured rectangle (0x70 bytes;
// the picture of the texture table's records, game/Unk7F2AE5C0.cpp). The
// vtable pointer is at 0x48.
class TUnk7F2AE5C0 : public TUnkGUIElement {
public:
    TUnk7F2AE5C0();
    // The constructor above and this destructor are what member objects call.
    virtual ~TUnk7F2AE5C0();
    virtual void Render();

    // Sets the width and height (stored at 0x34 and 0x38).
    void Unk7F2AE640(TFLOAT a_fWidth, TFLOAT a_fHeight);
    // Sets the texture and the whole texture: (0, 0) to (1, 1).
    void Unk7F2AE64C(TINT a_iValue);
    // Sets the texture and the four corners' texture coordinates.
    void Unk7F2AE684(void *a_pUnk, const TFLOAT *a_pf0, const TFLOAT *a_pf1,
                     const TFLOAT *a_pf2, const TFLOAT *a_pf3);
    void Unk7F2AE6CC(const TVector2 *a_pUV0, const TVector2 *a_pUV1, const TVector2 *a_pUV2,
                     const TVector2 *a_pUV3);
    // Takes the texture and the four corners from a record of the texture table.
    void Unk7F2AE710(const TUnk7F2AECAC *a_pEntry);
    void Unk7F2AE748(TVector2 *a_pUV0, TVector2 *a_pUV1, TVector2 *a_pUV2, TVector2 *a_pUV3);

    void *m_pUnk4C;       // 0x4C: the texture (a record's 0x18)
    TVector2 m_aUV[4];    // 0x50: the corners' texture coordinates
};

#endif
