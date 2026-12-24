// Unit 0x7F23A0D8-0x7F23A164: ASSeqActor, ANTWorldEntity's first base
// (game/ANTWorldEntity.h). Its own source file: one "bad_alloc" block with
// only the vtable after it.
#include <new>
#include "game/ANTWorldEntity.h"

// The inline virtual functions of ASSeqActor (ANTWorldEntity's first base).
ASSeqActor::~ASSeqActor() {}

TString8 *ASSeqActor::GetActorName() { return &m_strActorName; }

void ASSeqActor::SetActorName(const TCHAR *a_szName) { m_strActorName = a_szName; }

TINT ASSeqActor::Unk7F23A158() { return 0; }

void ASSeqActor::DetachEntity(ANTWorldEntity *a_pEntity) {}
