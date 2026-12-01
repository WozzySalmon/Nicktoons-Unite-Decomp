#ifndef TOSHI_TLIGHTINGNODE_H
#define TOSHI_TLIGHTINGNODE_H

#include "toshi/TSceneObject.h"
#include "toshi/TRenderInterface.h"

// A scene node that installs its own lighting (the renderer's light matrices
// and the context's lighting colours) while its children draw. Its code is in
// game/TLightingNode.cpp.
class TLightingNode : public TSceneObject {
    TDECLARE_CLASS();

public:
    TLightingNode();
    virtual ~TLightingNode();

    virtual TBOOL Render(TScene &a_rScene);

    TMatrix44 m_oLightDirection; // 0x30: given to SetLightDirectionMatrix
    TMatrix44 m_oLightColour;    // 0x70: given to SetLightColourMatrix
    TVector4 m_vAmbientColour;   // 0xB0: the context's ambient colour
    TVector4 m_vUnkC0;           // 0xC0: the context's 0x180
    TVector3 m_vUnkD0;           // 0xD0: the context's 0x190
    TVector2 m_vUnkDC;           // 0xDC: the context's 0x19C
    TUINT8 m_aUnkE4[0xC];        // 0xE4..0xF0: unused here
};

#endif
