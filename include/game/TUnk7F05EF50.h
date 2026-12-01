#ifndef GAME_TUNK7F05EF50_H
#define GAME_TUNK7F05EF50_H

#include "toshi/TString8.h"
#include "toshi/TFile.h"
#include "toshi/TTRB.h"
#include "game/AModelInstance.h"

// 0x24 bytes, at AApplication+0x40. The two functions here are the ones the
// ghost weapons' unit calls; the rest of the class is still the original's
// code, so they keep their addresses' names.
class TUnk7F021D50Model;

class TUnk7F05EF50 {
public:
    TUnk7F05EF50() __asm__("fn_7F05EF50");
    ~TUnk7F05EF50(); // fn_7F05EFD4

    static TUnk7F05EF50 *ms_pUnk801958A0 __asm__("lbl_801958A0");
    static TUnk7F05EF50 *ms_pUnk801958B8 __asm__("lbl_801958B8");
    // Finds a model by its name; the caller passes the result's slot in r3.
    TUnk7F021D50Model *Unk7F05F088(TString8 &a_rResult) __asm__("fn_7F05F088");
    AModelInstance *Unk7F05F15C(const TString8 &a_rName) __asm__("fn_7F05F15C");

    AModelInstance *Unk7F05F25C(const TString8 &a_rName) __asm__("fn_7F05F25C");
    void Unk7F05F410(AModelInstance *a_pModel) __asm__("fn_7F05F410");
    // TTRUE while it still has work; AGameLoader calls it until it is done.
    TBOOL Unk7F05F9DC() __asm__("fn_7F05F9DC");
    TBOOL Unk7F05F710(TFile *a_pFile, const TString8 &a_rName) __asm__("fn_7F05F710");
    AModelInstance *Unk7F060BF0(TTRB *a_pTRB, const TCHAR *a_szName) __asm__("fn_7F060BF0");

    static TUnk7F05EF50 *ms_pSingleton __asm__("lbl_801958A0");
    TINT m_unk00[0x24 / 4];
};

#endif
