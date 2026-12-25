#ifndef GAME_ALOADINGSCREENVIEWPORT_H
#define GAME_ALOADINGSCREENVIEWPORT_H

#include "toshi/TViewport.h"

// A GameCube texture cache region (0x10 bytes, Nintendo's GXTexRegion).
struct TUnk7F0613D4Region {
    TUINT8 m_aUnk00[0x10];
};

// The copy-out viewport of the loading screen: a TViewport whose vtable is
// lbl_8004F8D8. Its five pieces of the screen (x, width, y, height, 5 each)
// and the 0x20-byte GX texture objects they are drawn with come after the
// base class (0x440 bytes). The code is in src/game/AModelManager.cpp.
class ALoadingScreenViewport : public TViewport {
public:
    ALoadingScreenViewport();
    // No written destructor: the implicit one (which only calls the
    // base's) is the one in the vtable at fn_7F062264.

    // Slot 2 (BeginSKU), 4, 5 and 6 are empty; slot 3 does the copy.
    virtual void BeginSKU();
    virtual void EndSKU();
    virtual void ChangeSKU(ChangeEvent *a_pEvent);
    virtual void InitialiseSKU();
    virtual void DeinitialiseSKU();

    // Resets the GX texture cache regions and returns them.
    static TUINT8 *ResetTextureRegions();
    // Sets the GX state for the piece drawing.
    void SetUpPieceDrawing();
    // Draws piece a_iIndex with a colour. The alpha comes after the two
    // floats in both helpers: EndSKU sets up f2 before the alpha's register
    // when the two tie in the scheduler, so it comes first in the call.
    void DrawPiece(TINT a_iIndex, TFLOAT a_fU, TFLOAT a_fV, TUINT8 a_ucAlpha);
    // Draws one rectangle as a quad.
    void DrawQuad(TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight, TFLOAT a_fU, TFLOAT a_fV, TINT a_iAlpha);
    // Sets up the copy of piece a_iIndex into texture object a_iObject.
    void CopyPiece(TINT a_iIndex, TINT a_iObject, TINT a_iMode);

    TINT m_aiX[5];             // 0x440
    TINT m_aiWidth[5];         // 0x454
    TINT m_aiY[5];             // 0x468
    TINT m_aiHeight[5];        // 0x47C
    TUINT8 m_aObjects[5][0x20]; // 0x490
    TINT m_iFrameBuffer;            // 0x530
    TINT m_iWidth;             // 0x534
    TINT m_iHeight;            // 0x538
};

// Creates the renderer and its system resources (the two functions at the
// end of the unit, called when the application starts).
class ARendererSetup {
public:
    TBOOL CreateRenderer();
    TBOOL CreateResources();
};

#endif
