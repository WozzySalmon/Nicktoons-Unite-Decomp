#ifndef GAME_TUNK7F05EF50_H
#define GAME_TUNK7F05EF50_H

#include "toshi/TString8.h"
#include "toshi/TFile.h"
#include "toshi/TTRB.h"
#include "toshi/T2Map.h"
#include "toshi/T2SList.h"
#include "toshi/TRef.h"
#include "game/AModelInstance.h"
#include "game/ASaveLoadJobs.h"

// 0x24 bytes, at AApplication+0x40. The two functions here are the ones the
// ghost weapons' unit calls; the rest of the class is still the original's
// code, so they keep their addresses' names.
class TUnk7F021D50Model;
class TManagedModel;

// The part of an entry at 0x14 (0x34 bytes) that fn_7F00625C reads.
class TUnk7F05ABDC14 {
public:
    TBOOL Unk7F00625C() const __asm__("fn_7F00625C");
    TUINT8 m_aUnk00[0x34];
};

// One entry of the manager's model map (0x58 bytes, its vtable pointer at
// 0x54). Its constructors and the rest of the class are in the previous
// unit's code, so they keep their address names.
class TUnk7F05ABDC {
public:
    TUnk7F05ABDC(TBOOL a_bUnk, const TString8 &a_rFirst, const TString8 &a_rSecond) __asm__("fn_7F05ABDC");
    TUnk7F05ABDC(TFile *a_pFile, const TString8 &a_rName) __asm__("fn_7F05AD30");
    virtual ~TUnk7F05ABDC();

    TRef<AModelInstance> Unk7F05B10C() __asm__("fn_7F05B10C");
    void Unk7F05AF0C() __asm__("fn_7F05AF0C");
    void Unk7F05B290(AModelInstance *a_pModel) __asm__("fn_7F05B290");
    void Unk7F05B5C0(TFLOAT a_fUnk) __asm__("fn_7F05B5C0");
    void Unk7F05B68C() __asm__("fn_7F05B68C");

    TUINT8 m_aUnk00[4];     // 0x0
    TManagedModel *m_pUnk04; // 0x4
    TUINT8 m_aUnk08[0xC];   // 0x8
    TUnk7F05ABDC14 m_oUnk14; // 0x14
    TINT m_iUnk48;          // 0x48
    TINT m_iUnk4C;          // 0x4C
    TINT m_iUnk50;          // 0x50
    // 0x54: the vtable pointer
};

// Orders the model map's TString8 keys with TString8::Compare.
struct Unk7F05EF50Comparator {
    static TINT Compare(const TString8 &a_rFirst, const TString8 &a_rSecond)
    {
        return a_rFirst.Compare(a_rSecond, -1);
    }
};

// The 4 bytes at 0 are a singleton base like TSingleton, but its pointer is
// the main program's lbl_801958A0, not a template static.
class TUnk7F05EF50;
class TUnk7F05EF50Base {
public:
    TUnk7F05EF50Base();
    ~TUnk7F05EF50Base();
};

class TUnk7F05EF50 : public TUnk7F05EF50Base {
public:
    typedef T2Map<TString8, TUnk7F05ABDC *, Unk7F05EF50Comparator> ModelMap;

    TUnk7F05EF50() __asm__("fn_7F05EF50");
    ~TUnk7F05EF50(); // fn_7F05EFD4

    static TUnk7F05EF50 *ms_pUnk801958A0 __asm__("lbl_801958A0");
    static TUnk7F05EF50 *ms_pUnk801958B8 __asm__("lbl_801958B8");
    // Finds a model by its name; the caller passes the result's slot in r3.
    TUnk7F021D50Model *Unk7F05F088(TString8 &a_rResult) __asm__("fn_7F05F088");
    // TTRUE if a model of that name is in the map.
    TBOOL Unk7F05F15C(const TString8 &a_rName) __asm__("fn_7F05F15C");

    AModelInstance *Unk7F05F25C(const TString8 &a_rName) __asm__("fn_7F05F25C");
    AModelInstance *Unk7F05F37C(TUnk7F05ABDC *a_pEntry) __asm__("fn_7F05F37C");
    void Unk7F05F45C() __asm__("fn_7F05F45C");
    TUnk7F05ABDC *Unk7F05F5A4(const TString8 &a_rFirst, const TString8 &a_rSecond) __asm__("fn_7F05F5A4");
    TUnk7F05ABDC *Unk7F05F5F4(TFile *a_pFile, const TString8 &a_rName) __asm__("fn_7F05F5F4");
    void Unk7F05F640(TUnk7F05ABDC *a_pEntry) __asm__("fn_7F05F640");
    ModelMap::Iterator Unk7F05F680(ModelMap *a_pMap, TUnk7F05ABDC *a_pEntry) __asm__("fn_7F05F680");
    TBOOL Unk7F05F858(const TString8 &a_rName, const TString8 &a_rFile) __asm__("fn_7F05F858");
    TUnk7F05ABDC *Unk7F05FAA0(const TString8 &a_rName, const TString8 &a_rFile, TTRB::t_MemoryFuncAlloc a_fnAlloc, TTRB::t_MemoryFuncDealloc a_fnDealloc) __asm__("fn_7F05FAA0");
    void Unk7F05FC38(const TString8 &a_rName) __asm__("fn_7F05FC38");
    void Unk7F05FD70(TFLOAT a_fUnk) __asm__("fn_7F05FD70");
    void Unk7F05FE2C() __asm__("fn_7F05FE2C");
    void Unk7F05FF4C(void (*a_pFunc)(TUnk7F05ABDC *)) __asm__("fn_7F05FF4C");
    void Unk7F05F410(AModelInstance *a_pModel) __asm__("fn_7F05F410");
    // TTRUE while it still has work; AGameLoader calls it until it is done.
    TBOOL Unk7F05F9DC() __asm__("fn_7F05F9DC");
    TBOOL Unk7F05F710(TFile *a_pFile, const TString8 &a_rName) __asm__("fn_7F05F710");
    static void Unk7F060400() __asm__("fn_7F060400");
    AModelInstance *Unk7F060BF0(TTRB *a_pTRB, const TCHAR *a_szName) __asm__("fn_7F060BF0");

    static TUnk7F05EF50 *ms_pSingleton __asm__("lbl_801958A0");

    // A node of the two job lists: a list link, a model loader job and the
    // entry the job loads (0x80 bytes).
    class JobNode : public T2SList<JobNode>::Node {
    public:
        AModelLoaderJob m_oJob;      // 0x4
        TUnk7F05ABDC *m_pEntry;      // 0x7C
    };

    ModelMap m_oModels;      // 0x4
    T2SList<JobNode> m_oActive; // 0x1C: the jobs that are loading
    T2SList<JobNode> m_oFree;   // 0x20: spare jobs
};

inline TUnk7F05EF50Base::TUnk7F05EF50Base()
{
    TUnk7F05EF50::ms_pSingleton = static_cast<TUnk7F05EF50 *>(this);
}

inline TUnk7F05EF50Base::~TUnk7F05EF50Base()
{
    TUnk7F05EF50::ms_pSingleton = TNULL;
}

#endif
