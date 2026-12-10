#ifndef GAME_TUNK7F015BD8_H
#define GAME_TUNK7F015BD8_H

#include "toshi/T2DList.h"
#include "toshi/TDList.h"
#include "toshi/TObject.h"

// Placeholders for the objects the first two source files of the unit destroy.
// The vtable of the first one sits at +0x5A4, after a 0x5A4-byte base; the
// second one's is at +0x50. Every name below is an address from the unit:
// no Toshi decomp has these classes.
class TUnk7F015BD860 {
public:
    TUINT8 m_aUnk00[0x40];
};

// The array at +0x50 of TUnk7F015BD8: a count, then 16 records of 0x40 bytes.
class TUnk7F015BD850 {
public:
    TINT m_iCount;                    // 0x0
    TUINT8 m_aUnk04[0xC];             // 0x4
    TUnk7F015BD860 m_aRecords[16];    // 0x10
    void Unk7F015D04();
};

// The nodes of the lists the first file clears: a TObject vptr at 0 and an
// intrusive node at 4, with two virtual functions after the destructor.
class TUnk7F015C28Node : public TObject, public T2DList<TUnk7F015C28Node>::Node {
public:
    virtual ~TUnk7F015C28Node();
    virtual void Unk03();
    virtual void Unk04();

    // The intrusive node is this class's second base, at offset 4.
    T2GenericDList::Node *GetNode() { return this; }
};

// A list of those nodes. The unit has its own copies of the list's Begin,
// End, IsEmpty, PopFront and DeleteAll (0x7F015DB4-0x7F015E8C).
class TUnk7F015C24 : public T2DList<TUnk7F015C28Node> {
public:
    // Calls every node's Unk04, then deletes them all.
    void Unk7F015C28();
    void Unk7F015CE4();
};

class TStubBase5A4 : public TUnk7F015C24 {
public:
    TUINT8 m_aUnk08[0x50 - 0x8];     // 0x8
    TUnk7F015BD850 m_oRecords;       // 0x50
    TUINT8 m_aUnk460[0x5A4 - 0x460]; // 0x460
};

class TUnk7F015BD8 : public TStubBase5A4 {
public:
    virtual ~TUnk7F015BD8(); // vptr at 0x5A4
    // Stand-ins for functions the original linker removed; their "" and
    // constants remain in TUnk7F015BD8.cpp's .rodata.
    static const TCHAR *UnkStripped0() TSTRIPPED;
    static TFLOAT UnkStripped1(TFLOAT a_fValue) TSTRIPPED;
};

class TUnk7F015E8CItem {
public:
    ~TUnk7F015E8CItem() {}
    TUINT8 m_aUnk00[8];
};

class TStubBase50 {
public:
    TUnk7F015BD8 *m_apNodes[16]; // 0x0
    TUINT8 m_aUnk40[0xC];        // 0x40
    TUnk7F015E8CItem *m_pItems;  // 0x4C
};

class TUnk7F015E8C : public TStubBase50 {
public:
    virtual ~TUnk7F015E8C(); // vptr at 0x50
    void Unk7F015F14();
    // Stand-ins for functions the original linker removed; their strings
    // and constants remain in TUnk7F015E8C.cpp's .rodata.
    static const TCHAR *UnkStripped0(TINT a_iIndex) TSTRIPPED;
    static TFLOAT UnkStripped1(TFLOAT a_fValue) TSTRIPPED;
    static TFLOAT UnkStripped2(TFLOAT a_fValue) TSTRIPPED;
};

#endif
