// Unit 0x7F015978-0x7F015BD8: AVideoHudElement (include/game/AVideoHudElement.h).

#include <new>
#include "game/AVideoHudElement.h"

TDEFINE_CLASS(AVideoHudElement, TObject, 0x10000, 16);

AVideoHudElement::AVideoHudElement()
{
    m_uiUnk10 = 0;
    m_vec20 = TVector4::VEC_ZERO;
    m_vec30 = TVector4::VEC_ZERO;
    *(TUINT32 *)&m_aUnk40 = 0;
}

AVideoHudElement::~AVideoHudElement() {}

TBOOL AVideoHudElement::Unk03() { return TTRUE; }
void AVideoHudElement::Unk04() {}
void AVideoHudElement::Unk05() { m_uiUnk0C = 1; }
void AVideoHudElement::Unk06() { m_uiUnk0C = 0; }
void AVideoHudElement::Unk07() {}
void AVideoHudElement::Unk08() {}
