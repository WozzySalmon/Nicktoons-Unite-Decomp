#ifndef GAME_ASSEQCONTROLLER_H
#define GAME_ASSEQCONTROLLER_H

#include "toshi/Defines.h"
#include "toshi/TObject.h"
#include "toshi/TSingleton.h"
#include "toshi/TString8.h"
#include "toshi/TPString8.h"
#include "toshi/TPString8Static.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/T2RedBlackTree.h"
#include "toshi/T2Allocator.h"
#include "toshi/TFile.h"
#include "game/ASSeq.h"
#include "game/ASSeqFade.h"

class ANTWorldEntity;
class TUnk7F23AB94;
class ASSeqFade;

// The object of a loaded script in the controller's tree: the script's
// number, its name and the file it came from.
struct TUnk7F23B224 {
    TINT m_iUnk00;
    TString8 m_oUnk04;
    TString8 m_oUnk10;

    TUnk7F23B224() : m_iUnk00(0) {}

    static TINT Compare(const TUnk7F23B224 &a_rFirst, const TUnk7F23B224 &a_rSecond)
    {
        return a_rFirst.m_iUnk00 - a_rSecond.m_iUnk00;
    }
};

struct TUnk7F23BF28 {
    TUINT8 m_cUnk00;
    TINT m_iUnk04;
    TUINT8 m_aUnk08[0x48];
    TINT m_iUnk50;
    TUINT8 m_aUnk54[0xC];
};

struct TUnk7F23B5A0 {
    TUINT8 m_aUnk00[0xC];
    TINT m_aiUnk0C[2];
    TINT m_iUnk14;
};

class TUnk7F23C050 : public T2RedBlackTree<TUnk7F23B224, TUnk7F23B224> {
public:
    TUnk7F23C050(T2Allocator *a_pAllocator);
    ~TUnk7F23C050();
};

// The scripted-sequence controller (0x6A0 bytes). The class and the names
// other units use are OpenBarnyard's / main's; the layout is this game's.
class ASSeqController : public TObject, public TSingleton<ASSeqController> {
    TDECLARE_CLASS();

public:
    ASSeqController();
    virtual ~ASSeqController();

    // Main's declarations (no address labels: this unit defines them).
    ANTWorldEntity *GetActor(TINT a_iActor);
    void Unk7F23B018();
    void Unk7F23B078(TINT a_iActor, TINT a_iFlag);
    TBOOL Unk7F23B050(TINT a_iActor, TINT a_iFlag) const;
    void Unk7F23B098(TINT a_iActor, TINT a_iUnk);
    void Unk7F23BFB0(ASSeq *a_pSeq);
    TBOOL Unk7F23AC40();
    ASSeq *Unk7F23AC6C(const TCHAR *a_szName);
    ASSeq *Unk7F23AB94(const TCHAR *a_szName, const TCHAR *a_szFileName = TNULL);

    void Unk7F23A4AC(TFLOAT a_fDeltaTime);
    void Unk7F23A678();
    TBOOL Unk7F23A89C(const TCHAR *a_szFileName);
    ASSeq *Unk7F23ACBC(T2DynamicVector<ASSeq *> &a_rScripts, const TCHAR *a_szName);
    ASSeq *Unk7F23AD7C(T2DynamicVector<ASSeq *> &a_rScripts, const TCHAR *a_szFileName);
    void Unk7F23AE38(TINT a_iCount);
    void Unk7F23AECC();
    void *Unk7F23AF1C(TINT a_iIndex, ANTWorldEntity *a_pActor, TBOOL a_bUpdate);
    void Unk7F23B15C();
    void Unk7F23B224(const TCHAR *a_szFileName);
    void Unk7F23B5A0();
    TUnk7F23BF28 *Unk7F23BF28();
    void Unk7F23BF64(TUnk7F23BF28 *a_pSlot);

    static TUINT8 ms_iNextSlotId __asm__("lbl_80195F04");

    T2DynamicVector<ASSeq *> m_vecUnk08;         // 0x08
    T2DynamicVector<ASSeq *> m_vecUnk20;         // 0x20
    TINT m_iNumActors;                           // 0x38
    ANTWorldEntity **m_apActors;                 // 0x3C
    TUINT *m_apUnk40;                            // 0x40: one bit per actor
    T2DynamicVector<ANTWorldEntity *> m_vecUnk44; // 0x44
    ASSeqFade *m_pFade;                          // 0x5C
    TBOOL m_bUnk60;                              // 0x60
    TString8 m_strUnk64;                         // 0x64
    TINT m_iUnk70;                               // 0x70
    TINT m_iUnk74;                               // 0x74
    TINT m_iUnk78;                               // 0x78
    TINT m_iUnk7C;                               // 0x7C
    TFLOAT m_fUnk80;                             // 0x80
    TFLOAT m_fUnk84;                             // 0x84
    TUnk7F23C050 m_oTree;                        // 0x88
    TUnk7F23BF28 m_aUnkA0[16];               // 0xA0
};

#endif
