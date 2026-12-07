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
#include "toshi/TBitField.h"
#include "toshi/TMatrix44.h"
#include "game/ASSeq.h"
#include "game/ASSeqFade.h"

class ANTWorldEntity;
class TUnk7F23A0D8;
class TUnk7F23AB94;
class ASSeqFade;

// An actor of the actor list (Actors.ini): its id and its mesh.
struct TUnk7F23B224Value {
    // Inline accessors: the copies Unk7F23B5A0 reads through them keep their
    // stack slots until the end of the statement.
    const TString8 &GetId() const { return m_strId; }
    const TString8 &GetMesh() const { return m_strMesh; }

    TString8 m_strId;   // 0x0
    TString8 m_strMesh; // 0xC
};

// The controller's tree element: the actor's index in the list and its
// value. Insert and the tree's Insert copy-construct both strings.
struct TUnk7F23B224 {
    TINT m_iIndex;                // 0x0
    TUnk7F23B224Value m_oValue;   // 0x4

    TUnk7F23B224(const TINT &a_rIndex, const TUnk7F23B224Value &a_rValue)
        : m_iIndex(a_rIndex), m_oValue(a_rValue)
    {
    }

    // By value, like T2Pair's GetSecond (ASSeqController::Unk7F23B5A0
    // copies both strings each time it reads one).
    TUnk7F23B224Value GetSecond() const { return m_oValue; }

    static TINT Compare(const TUnk7F23B224 &a_rFirst, const TUnk7F23B224 &a_rSecond)
    {
        return a_rFirst.m_iIndex == a_rSecond.m_iIndex ? 0 : (a_rFirst.m_iIndex < a_rSecond.m_iIndex ? -1 : 1);
    }
};

// One of the controller's 16 slots (0x60 bytes). Each takes the next id.
// An entity's slot 6 saves its transform (0x10) and a bit per component
// (0x50: was the component's 0x10 set) here while a sequence runs.
struct TUnk7F23BF28 {
    inline TUnk7F23BF28();

    TUINT8 m_cUnk00;
    TINT m_iUnk04;
    TUINT8 m_aUnk08[0x8];
    TMatrix44 m_oUnk10;
    TBitField<32> m_oUnk50;
    TINT m_iUnk54;           // 0x54: the entity's 0x24 flags, kept for the end
    TUINT8 m_aUnk58[0x8];
};

struct TUnk7F23B5A0 {
    TUINT8 m_aUnk00[0xC];
    TINT m_aiUnk0C[2];
    TINT m_iUnk14;
};

class TUnk7F23C050 : public T2RedBlackTree<TUnk7F23B224, TUnk7F23B224> {
public:
    typedef T2RedBlackTree<TUnk7F23B224, TUnk7F23B224> Tree;

    TUnk7F23C050(T2Allocator *a_pAllocator);
    ~TUnk7F23C050();

    // Out of line in the original (Clear calls Begin and End).
    Iterator Begin();
    Iterator End();
    void Clear();
    Iterator Insert(const TINT &a_rIndex, const TUnk7F23B224Value &a_rValue);
    TINT Size() const;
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
    void Unk7F23AF1C(TINT a_iIndex, ANTWorldEntity *a_pActor, TBOOL a_bUpdate);
    void Unk7F23B15C();
    void Unk7F23B224(const TCHAR *a_szFileName);
    void Unk7F23B5A0();
    TUnk7F23BF28 *Unk7F23BF28();
    void Unk7F23BF64(TUnk7F23BF28 *a_pSlot);

    static TUINT8 ms_iNextSlotId __asm__("lbl_80195F04");

    T2DynamicVector<ASSeq *> m_vecUnk08;         // 0x08
    T2DynamicVector<ASSeq *> m_vecUnk20;         // 0x20
    TINT m_iNumActors;                           // 0x38
    TUnk7F23A0D8 **m_apActors;                   // 0x3C: the actors' sequence interfaces (their entities)
    TUINT *m_apUnk40;                            // 0x40: one bit per actor
    T2DynamicVector<TUnk7F23A0D8 *> m_vecUnk44; // 0x44: the actors taking part (their sequence interface)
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

// The original clears m_apUnk50 with a counter and a pointer that walks
// down from the first element (subic. / bge); an indexed loop compares the
// pointer instead.
inline TUnk7F23BF28::TUnk7F23BF28()
{
    m_cUnk00 = ASSeqController::ms_iNextSlotId++;
    m_iUnk04 = 0;
}

#endif
