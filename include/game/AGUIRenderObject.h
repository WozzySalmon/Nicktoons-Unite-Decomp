#ifndef GAME_AGUIRENDEROBJECT_H
#define GAME_AGUIRENDEROBJECT_H

#include "toshi/TResource.h"
#include "toshi/TViewport.h"

class TGUIScreen;


class AGUIRenderObject;

// The 8-byte object at AGUIRenderObject+0x2c: its 0x4 points back to the
// render object. Its functions are in this unit.
class AGUIRenderHandler {
public:
    ~AGUIRenderHandler() {}
    void SetRenderObject(AGUIRenderObject *a_pRenderObject);
    AGUIRenderObject *GetRenderObject();
    TINT BeginGUI(TViewport *a_pViewport);
    TINT PaintGUI(TViewport *a_pViewport);
    TINT EndGUI(TViewport *a_pViewport);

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
    virtual TBOOL CreateWithIndex(TUINT32 a_uiIndex);

    TViewport *GetViewport();
    TViewport *SetViewport(TViewport *a_pViewport);
    TGUIScreen *SetGUISystem(TGUIScreen *a_pScreen);
    TGUIScreen *GetGUISystem();

    AGUIRenderHandler m_oRenderHandler;          // 0x2c
    TViewport *m_pViewport;      // 0x34
    TGUIScreen *m_pScreen;       // 0x38
    TUINT32 m_uiIndex;             // 0x3c
};

#endif
