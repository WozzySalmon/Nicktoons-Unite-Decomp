#ifndef GAME_ARIBBONPARTICLESINLINE_H
#define GAME_ARIBBONPARTICLESINLINE_H

#include "game/ARibbonParticles.h"

// ARibbonParticles's type functions. Only the ribbon units include them:
// their name strings are not in the .rodata of the others.
inline TBOOL ARibbonParticles::IsType(const TString8 &a_rName) { return a_rName.Compare("ribbon_particles") == 0; }
inline AParticleSystemBase *ARibbonParticles::Create() { return new ARibbonParticles(); }
inline TINT ARibbonParticles::GetType() { return 20; }

#endif
