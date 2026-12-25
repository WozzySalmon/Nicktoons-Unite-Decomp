#ifndef GAME_AGENERICPARTICLESINLINE_H
#define GAME_AGENERICPARTICLESINLINE_H

#include "game/AGenericParticles.h"

// AGenericParticles' type functions, for its own unit and the particle
// manager's: "ParticleSystemType" is in the .rodata of only these two.
inline TBOOL AGenericParticles::IsType(const TString8 &a_rName) { return a_rName.Compare("ParticleSystemType") == 0; }
inline AParticleSystemBase *AGenericParticles::Create() { return new AGenericParticles(); }
inline TINT AGenericParticles::GetType() { return 0x64; }
inline void *AGenericParticles::CreateSettings() { return new AGenericParticleSettings(); }

#endif
