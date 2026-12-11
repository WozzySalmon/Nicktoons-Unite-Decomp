// Unit 0x7F238680-0x7F2386E0: ASSeq's command-name lookup ("StartMiniGame"), split from game/ASSeq.cpp (its own bad_alloc block).
#include <new>
#include "toshi/TStringManager.h"
#include "game/ASSeq.h"

static const TCHAR *s_apASSeqCommands[] = { "StartMiniGame", TNULL };

TINT ASSeq::Unk7F238680(const TCHAR *a_szName)
{
    TINT i = 0;
    const TCHAR **pName = s_apASSeqCommands;
    for (;;) {
        const TCHAR *szName = *pName++;
        if (TStringManager::String8CompareNoCase(szName, a_szName, -1) != 0) {
            if (++i > 0)
                return 2;
        } else {
            return i;
        }
    }
}
