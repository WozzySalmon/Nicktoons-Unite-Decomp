#ifndef GAME_APARTICLESETTINGSNODE_H
#define GAME_APARTICLESETTINGSNODE_H

// One global vtable and copy of the inline functions, in
// game/AParticleManager.cpp (#pragma implementation): the original writes the
// destructor and V2 there after the static initialiser, and
// game/AGenericParticles.cpp only inlines the destructor.
#pragma interface

#include "toshi/TNodeList.h"
#include "toshi/TString8.h"

class PProperties;

// The list node of the particle manager's effect types (0x1C bytes: vtable
// pointer at 0x18, vtable _vt.21AParticleSettingsNode).
class AParticleSettingsNode : public TNodeList<AParticleSettingsNode>::TNode {
public:
    virtual ~AParticleSettingsNode() {}
    virtual void V1(const PProperties *a_pProperties) = 0;
    virtual void V2(TUINT32 a_uiColour) {}
    TString8 m_strName; // 0xC
};

#endif
