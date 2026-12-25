#ifndef GAME_AINTERPRIBBONPARTICLESINLINE_H
#define GAME_AINTERPRIBBONPARTICLESINLINE_H

#include "game/AInterpRibbonParticles.h"
#include "game/ARibbonParticlesInline.h"

// AInterpRibbonParticles's type functions. Only the ribbon units include them:
// their name strings are not in the .rodata of the others.
inline TBOOL AInterpRibbonParticles::IsType(const TString8 &a_rName) { return a_rName.Compare("interp_ribbon_particles") == 0; }
inline AParticleSystemBase *AInterpRibbonParticles::Create() { return new AInterpRibbonParticles(); }
inline TINT AInterpRibbonParticles::GetType() { return 30; }

#endif
