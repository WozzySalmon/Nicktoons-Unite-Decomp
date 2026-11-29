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

// A 4-byte first base puts the intrusive node at 0x4, exactly where the
// original stores it in the pointer array.
class TStubBase4 {
public:
    TUINT32 m_uiUnk00;
};

class TUnk7F015BD8;

class TStubBase5A4 : public TStubBase4, public T2DList<TUnk7F015BD8>::Node {
public:
    TUINT8 m_aUnk0C[0x50 - 0xC];     // 0xC
    TUnk7F015BD850 m_oRecords;       // 0x50
    TUINT8 m_aUnk460[0x5A4 - 0x460]; // 0x460
};

class TUnk7F015BD8 : public TStubBase5A4 {
public:
    virtual ~TUnk7F015BD8(); // vptr at 0x5A4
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

// A one-word iterator: the list functions copy its next pointer, set it and
// compare it with the list's own address. It is the game's intrusive node.
class TUnk7F015DB0 : public T2DList<TUnk7F015C28Node>::Node {
public:
    void Unk7F015DB4(const TUnk7F015DB0 &a_rOther);
    void Unk7F015DC4(void *a_pNode);
    TBOOL Unk7F015DCC() const;
    TUnk7F015C28Node *Unk7F015DE0();
};

// The list root is an iterator whose next pointer is the head node.
class TUnk7F015C24 : public TUnk7F015DB0 {
public:
    void Unk7F015C28();
    void Unk7F015CE4();
    void Unk7F015E24();
};

class TUnk7F015E8CItem {
public:
    ~TUnk7F015E8CItem() {}
    TUINT8 m_aUnk00[8];
};

class TStubBase50 {
public:
    TUnk7F015C24 *m_apNodes[16]; // 0x0
    TUINT8 m_aUnk40[0xC];        // 0x40
    TUnk7F015E8CItem *m_pItems;  // 0x4C
};

class TUnk7F015E8C : public TStubBase50 {
public:
    virtual ~TUnk7F015E8C(); // vptr at 0x50
    void Unk7F015F14();
};

#endif
