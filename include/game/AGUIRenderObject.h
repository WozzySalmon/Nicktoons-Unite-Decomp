#ifndef GAME_AGUIRENDEROBJECT_H
#define GAME_AGUIRENDEROBJECT_H

#include "toshi/TResource.h"
#include "toshi/TViewport.h"

class TGUIScreenView;
class TGUIDisplayContextView;

class TGUIWidget;

// The object at AGUIRenderObject+0x38, most likely a TGUIScreen (its 0x144,
// TGUIScreen::m_pPaintContinuation, is passed to TGUIScreen::Paint):
// its shorts at 0x6c/0x6e divide the two floats written at 0x21c/0x220 of
// the object at its 0xcc.
class TGUIScreenView {
public:
    void Paint(TGUIWidget *a_pWidget)
        __asm__("Paint__10TGUIScreenP10TGUIWidget");

    TUINT8 m_aUnk00[4];          // 0x0
    TUINT8 m_aUnk04[0x68];       // 0x4
    TINT16 m_iWidth;             // 0x6c
    TINT16 m_iHeight;             // 0x6e
    TUINT8 m_aUnk70[0x5C];       // 0x70
    TGUIDisplayContextView *m_pDisplayContext;    // 0xcc
    TUINT8 m_aUnkD0[0x74];       // 0xd0
    TGUIWidget *m_pPaintContinuation;      // 0x144
};

// The object at that resource's 0xcc: the two floats at 0x21c/0x220 are
// written here, and virtual slots 13 and 14 are called.
class TGUIDisplayContextViewBase {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
};

class TGUIDisplayContextView : public TGUIDisplayContextViewBase {
public:
    TUINT8 m_aUnk04[0x218];       // 0x4
    TFLOAT m_fScaleX;             // 0x21c
    TFLOAT m_fScaleY;             // 0x220
};

class AGUIRenderObject;

// The 8-byte object at AGUIRenderObject+0x2c: its 0x4 points back to the
// render object. Its functions are in this unit.
class AGUIRenderHandler {
public:
    void SetRenderObject(AGUIRenderObject *a_pUnk4);
    AGUIRenderObject *GetRenderObject();
    TINT BeginGUI();
    TINT PaintGUI();
    TINT EndGUI();

    TUINT8 m_aUnk00[4];            // 0x0
    AGUIRenderObject *m_pRenderObject;    // 0x4
};

// AGUIRenderObject (0x40 bytes): a TResource with an object at 0x2c that
// points back to it, two pointers at 0x34 and 0x38 and a word at 0x3c. Not
// OpenJPOG's AGUIRenderObject (a GUI component with a scene and viewport). The
// code is in src/game/AGUIRenderObject.cpp.
class AGUIRenderObject : public TResource {
    TDECLARE_CLASS();

public:
    AGUIRenderObject();
    virtual ~AGUIRenderObject();

    // Slot 7 replaces TResource::OnDestroy with an empty function; slot 8
    // (new) keeps its argument at 0x3c and calls TResource::Create.
    virtual void OnDestroy();
    virtual TBOOL CreateWithIndex(TUINT32 a_uiUnk3C);

    TViewport *GetViewport();
    TViewport *SetViewport(TViewport *a_pUnk34);
    TGUIScreenView *SetGUISystem(TGUIScreenView *a_pUnk38);
    TGUIScreenView *GetGUISystem();

    AGUIRenderHandler m_oUnk2C;          // 0x2c
    TViewport *m_pViewport;      // 0x34
    TGUIScreenView *m_pScreen;       // 0x38
    TUINT32 m_uiIndex;             // 0x3c
};

#endif
