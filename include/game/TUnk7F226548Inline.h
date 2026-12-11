#ifndef GAME_TUNK7F226548INLINE_H
#define GAME_TUNK7F226548INLINE_H

#include "game/TUnk7F226548.h"

// TUnk7F226548's inline virtual functions. The original pools
// "splash_particles" with the header strings in the units that see these
// (game/Unk7F226548.cpp writes them after its static initialiser, in this
// order), but not in game/Unk7F21C30C.cpp, which only needs the class.
inline TBOOL TUnk7F226548::IsVisible() { return Unk7F222040(m_fUnk110, &m_vPosition); }
inline void TUnk7F226548::SetUnk98(TFLOAT a_fUnk) { m_fUnk98 = a_fUnk; }
inline void TUnk7F226548::SetFlag8(TBOOL a_bSet) { SetFlag(8, a_bSet); }
inline void TUnk7F226548::SetFlag10(TBOOL a_bSet) { SetFlag(0x10, a_bSet); }
inline void TUnk7F226548::SetFlag20(TBOOL a_bSet) { SetFlag(0x20, a_bSet); }
inline void TUnk7F226548::SetUnkC0(TFLOAT a_fUnk) { m_fUnkC0 = a_fUnk; }
inline TBOOL TUnk7F226548::IsType(const TString8 &a_rName) { return a_rName.Compare("splash_particles") == 0; }
inline TUnk7F221854 *TUnk7F226548::Create() { return new TUnk7F226548(); }
inline TINT TUnk7F226548::GetType() { return 10; }

inline TBOOL TUnk7F226548::IsFlagSet(TUINT16 a_usFlag) { return (m_usFlags & a_usFlag) != 0; }

#endif
