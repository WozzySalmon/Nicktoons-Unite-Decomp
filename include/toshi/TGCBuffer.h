#ifndef TOSHI_TGCBUFFER_H
#define TOSHI_TGCBUFFER_H

#include "toshi/Defines.h"
#include "toshi/TMemory.h"

// The index-data buffers the GameCube TIndexPoolResource creates (the code
// is in game/Unk7F2B38EC.cpp). The first 0x18 bytes are an intrusive list
// node; the virtual functions start after it, at 0x18. The names of the
// overrides come from the calls in TIndexPoolResource/TVertexPoolResource
// (Unk08, Unk18, Unk10) and the vtable slots used there (Unk20, Unk28).
class TGCBuffer;

// The intrusive list node at 0, with the vptr of the polymorphic part at 0x18.
class TGCBufferNode {
public:
    TGCBuffer *m_pNext; // 0x0
    TGCBuffer *m_pPrev; // 0x4
    TUINT8 *m_pData;       // 0x8
    TUINT32 m_uiUnk0C;     // 0xC
    TUINT32 m_uiSize;      // 0x10
    TUINT32 m_uiFlags;     // 0x14
};

class TGCBuffer : public TGCBufferNode {
public:
    TGCBuffer();
    virtual void *Lock() = 0;
    virtual void Unlock() = 0;
    virtual void *GetData() = 0;
    virtual void Destroy();
    virtual void Unk28();
    virtual ~TGCBuffer();

    void ClearData(); // zeroes the current data buffer
    static void Unk7F2B3964();
};

// The single buffer: 0x1C bytes.
class TGCSingleBuffer : public TGCBuffer {
public:
    TGCSingleBuffer(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag);
    virtual ~TGCSingleBuffer();

    virtual void *Lock();
    virtual void Unlock();
    virtual void *GetData();
};

// Two buffers, alternating; the pointers are at 0x20 and 0x28.
class TGCDoubleBuffer : public TGCBuffer {
public:
    TGCDoubleBuffer(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag);
    virtual ~TGCDoubleBuffer();

    virtual void *Lock();
    virtual void Unlock();
    virtual void *GetData();
    virtual void Destroy();
    virtual void Unk28();

    TINT16 m_uiNumBuffers; // 0x1C
    TINT16 m_uiCurrent;    // 0x1E
    struct Buffer {
        TUINT8 *m_pData; // 0x0
        TUINT32 m_uiPad; // 0x4
    };
    Buffer m_aBuffers[2]; // 0x20
};

// One buffer, with a second 0x1C-byte field (as in the constructor).
class TGCImmediateBuffer : public TGCBuffer {
public:
    TGCImmediateBuffer(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag);
    virtual ~TGCImmediateBuffer();

    virtual void *Lock();
    virtual void Unlock();
    virtual void *GetData();
    virtual void Destroy();
    virtual void Unk28();

    TUINT32 m_uiAlignment; // 0x1C
    TUINT32 m_uiUnk20; // 0x20
};

#endif
