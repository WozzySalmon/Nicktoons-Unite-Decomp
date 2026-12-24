#ifndef GAME_AGUIDISPLAYCONTEXT_H
#define GAME_AGUIDISPLAYCONTEXT_H

#include "toshi/TGUIDisplayContext.h"
#include "toshi/TMatrix44.h"

class AGUITextureFactory;
class ASpriteShader;
class TResource;
class TGUITextureSection;
class TGUIFont;
class TString16;

enum { AGUI_MAX_TRANSFORMS = 32, AGUI_MAX_COLOURS = 16 };

// The transform stack (32 matrices, 0x40 bytes each) at 0x230. The two
// words before the matrices and the three after the top are gaps in the
// original layout; they are kept as data so the offsets stay exact.
class AGUIDisplayContextTransformStack {
public:
    TINT m_iTop;                       // 0x0 (0x230 in the context)
    TUINT32 m_iUnk234;                 // 0x4
    TUINT32 m_iUnk238;                 // 0x8
    TUINT32 m_iUnk23C;                 // 0xC
    TMatrix44 m_aMatrices[AGUI_MAX_TRANSFORMS]; // 0x10

    AGUIDisplayContextTransformStack() : m_iTop(0) {}

    TMatrix44 *Top();
    void Push(const TMatrix44 &a_rcMatrix);
    TMatrix44 *Pop();
};

// One of the two colour stacks (16 packed colours) at 0xA40 and 0xA84.
class AGUIDisplayContextColourStack {
public:
    TINT m_iTop;                       // 0x0 (0xA40 / 0xA84 in the context)
    TGUIColour m_aColours[AGUI_MAX_COLOURS]; // 0x4

    AGUIDisplayContextColourStack() : m_iTop(0) {}

    TGUIColour *Top();
};

// The game's GUI display context (0xAD0 bytes), the platform half of
// TGUIDisplayContext. It draws the GUI with the sprite shader, with stacks
// of transforms and of modulate/additive colours. The names of the drawing
// functions are OpenBarnyard's PGUITRDisplayContext (which describes the
// same class); the remaining functions are named after their addresses.
// The code is in src/game/AGUIDisplayContext.cpp.
class AGUIDisplayContext : public TGUIDisplayContext {
    TDECLARE_CLASS();

public:
    AGUIDisplayContext();
    virtual ~AGUIDisplayContext();

    void Create(AGUITextureFactory *a_pTextureFactory);

    // TGUIDisplayContext
    virtual void PushRotation(TFLOAT a_fAngle, TINT a_iCentreX, TINT a_iCentreY);
    virtual void PushScale(TFLOAT a_fScaleX, TFLOAT a_fScaleY);
    virtual void PopTransform();
    virtual void PushModulateColour(const TGUIColour &a_rcColour);
    virtual void PopModulateColour();
    virtual void PushAdditiveColour(const TGUIColour &a_rcColour);
    virtual void PopAdditiveColour();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void BeginPostpone();
    virtual void EndPostpone();
    virtual void DrawPostpone();
    virtual void DrawLine(TINT a_iX1, TINT a_iY1, TINT a_iX2, TINT a_iY2, const TGUIColour &a_rcColour);
    virtual void DrawTexturePie(const TGUITextureSection *a_pTextureSection, const TGUIColour &a_rcColour, TINT a_iX,
                                TINT a_iY, TFLOAT a_fStartAngle, TFLOAT a_fEndAngle);
    virtual void DrawLabel(const TGUIRectangle *a_pRect, const TGUIFont *a_pFont, const TGUIColour &a_rcColour,
                           const TWCHAR *a_wszLabel);
    virtual void DrawLabel(const TGUIRectangle *a_pRect, const TGUIFont *a_pFont, const TGUIColour &a_rcColour,
                           const TWCHAR *a_wszLabel, const TGUIRectangle *a_pOffset);
    // Inline in the original: emitted after the static initialiser.
    virtual void Unknown_0x64() {}
    virtual void Imp_DrawTextureSection(const TGUITextureSection *a_pTextureSection, const TGUIColour &a_rcColour,
                                        TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight, TGUIAlignment a_eAlignX,
                                        TGUIAlignment a_eAlignY);
    virtual void Imp_DrawFilledRectangle(TINT a_iX1, TINT a_iY1, TINT a_iX2, TINT a_iY2,
                                         const TGUIColour &a_rcColour);
    virtual void Imp_DrawOutlineRectangle(TINT a_iX1, TINT a_iY1, TINT a_iX2, TINT a_iY2,
                                          const TGUIColour &a_rcColour);

    virtual TFLOAT GetBackDepth();
    virtual TFLOAT GetFrontDepth();
    virtual TFLOAT GetDepthIncrement();
    virtual TINT Unk31();

    void CreateResources();
    // Neither function reads a_iDirection, so only the calls show where it goes:
    // it comes after at least two floats (DrawTiledSection's calls to DrawTexturedQuad
    // and DrawPartialTiledSection's first top-row call to DrawTexturedRectangle set f2 up before r4).
    // Any later place gives the same code; last, in both, is a guess.
    void DrawTexturedRectangle(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fDepth, TFLOAT a_fU1,
                     TFLOAT a_fV1, TFLOAT a_fU2, TFLOAT a_fV2, TINT a_iDirection);
    void DrawTexturedQuad(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fDepth, TFLOAT a_fU1,
                     TFLOAT a_fV1, TFLOAT a_fU2, TFLOAT a_fV2, TINT a_iDirection);
    void DrawTiledSection(const TGUITextureSection *a_pTextureSection, const TGUIColour &a_rcColour, TINT a_iX, TINT a_iY,
                     TINT a_iWidth, TINT a_iHeight, TINT a_iOffsetX, TINT a_iOffsetY);
    void DrawPartialTiledSection(const TGUITextureSection *a_pTextureSection, const TGUIColour &a_rcColour, TINT a_iX, TINT a_iY,
                     TINT a_iWidth, TINT a_iHeight, TINT a_iOffsetX, TINT a_iOffsetY);

    AGUITextureFactory *m_pTextureFactory; // 0x210
    ASpriteShader *m_pShader;              // 0x214
    TResource *m_pGUIRoot;                 // 0x218
    TFLOAT m_fScaleX;                      // 0x21C
    TFLOAT m_fScaleY;                      // 0x220
    TUINT32 m_iUnk224;                   // 0x224
    TUINT32 m_iUnk228;                   // 0x228
    TUINT32 m_iUnk22C;                   // 0x22C
    AGUIDisplayContextTransformStack m_oTransformStack; // 0x230
    AGUIDisplayContextColourStack m_oModulateStack;     // 0xA40
    AGUIDisplayContextColourStack m_oAdditiveStack;     // 0xA84
    TINT m_iDepth;                         // 0xAC8
    TUINT32 m_iUnkACC;                     // 0xACC
};

#endif
