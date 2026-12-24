// Unit 0x7F23A0D8-0x7F23A164: TUnk7F23A0D8, ANTWorldEntity's first base
// (game/ANTWorldEntity.h). Its own source file: one "bad_alloc" block with
// only the vtable after it.
#include <new>
#include "game/ANTWorldEntity.h"

// The inline virtual functions of TUnk7F23A0D8 (ANTWorldEntity's first base).
TUnk7F23A0D8::~TUnk7F23A0D8() {}

TString8 *TUnk7F23A0D8::GetActorName() { return &m_strUnk8; }

void TUnk7F23A0D8::SetActorName(const TCHAR *a_szName) { m_strUnk8 = a_szName; }

TINT TUnk7F23A0D8::Unk7F23A158() { return 0; }

void TUnk7F23A0D8::DetachEntity(ANTWorldEntity *a_pEntity) {}
