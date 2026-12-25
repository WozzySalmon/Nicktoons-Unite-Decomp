#ifndef GAME_ASPLASHPARTICLESINLINE_H
#define GAME_ASPLASHPARTICLESINLINE_H

#include "game/ASplashParticles.h"

// ASplashParticles's inline virtual functions. The original pools
// "splash_particles" with the header strings in the units that see these
// (game/ASplashParticles.cpp writes them after its static initialiser, in this
// order), but not in game/AParticleSystemTypes.cpp, which only needs the class.
inline TBOOL ASplashParticles::IsInView() { return IsVisible(&m_vEmitPosition, m_fVisibleRadius); }
inline void ASplashParticles::SetGravityScale(TFLOAT a_fGravityScale) { m_fGravityScale = a_fGravityScale; }
inline void ASplashParticles::SetFlag8(TBOOL a_bSet) { SetFlag(8, a_bSet); }
inline void ASplashParticles::SetFlag10(TBOOL a_bSet) { SetFlag(0x10, a_bSet); }
inline void ASplashParticles::SetFlag20(TBOOL a_bSet) { SetFlag(0x20, a_bSet); }
inline void ASplashParticles::SetDuration(TFLOAT a_fDuration) { m_fDuration = a_fDuration; }
inline TBOOL ASplashParticles::IsType(const TString8 &a_rName) { return a_rName.Compare("splash_particles") == 0; }
inline AParticleSystemBase *ASplashParticles::Create() { return new ASplashParticles(); }
inline TINT ASplashParticles::GetType() { return 10; }

inline TBOOL ASplashParticles::IsFlagSet(TUINT16 a_usFlag) { return (m_usFlags & a_usFlag) != 0; }

#endif
