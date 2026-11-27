#ifndef TOSHI_TFIFO_H
#define TOSHI_TFIFO_H

#include "toshi/TMutex.h"
#include "toshi/TSemaphore.h"

// Toshi's fixed-size queue (names and layout as in OpenBarnyard; 0x48 bytes).
// The code is in src/toshi/TString.cpp.
class TGenericFifo {
public:
    typedef TUINT8 Flags;
    enum Flags_ {
        Flags_None = 0,
        Flags_PollSemaphore = 1, // don't wait: fail when the queue is full/empty
    };

    TBOOL Create(TCHAR *a_pBuffer, TINT a_iMaxItems, TINT a_iItemSize);
    TBOOL Destroy();
    TBOOL Push(void *a_pItem, Flags a_iFlags);
    TBOOL Pop(void *a_pOut, Flags a_iFlags);

    TMutex m_oMutex;               // 0x00
    TSemaphore m_semNumFreeItems;  // 0x18
    TSemaphore m_semNumUsedItems;  // 0x24
    TINT m_iItemSize;              // 0x30
    TINT m_iMaxItems;              // 0x34
    TCHAR *m_pDataBegin;           // 0x38
    TCHAR *m_pDataEnd;             // 0x3C
    TCHAR *m_pDataPopCursor;       // 0x40
    TCHAR *m_pDataPushCursor;      // 0x44
};

// A queue of MaxItems items of type T with its buffer (OpenBarnyard's TFifo).
template <class T, TINT MaxItems>
class TFifo : public TGenericFifo {
public:
    TFifo() { TGenericFifo::Create(m_Buffer, MaxItems, sizeof(T)); }
    ~TFifo() { TGenericFifo::Destroy(); }

    TBOOL Push(T *a_pElement, Flags a_iFlags = Flags_None) { return TGenericFifo::Push(a_pElement, a_iFlags); }
    TBOOL Pop(T &a_rOut, Flags a_iFlags = Flags_None) { return TGenericFifo::Pop(&a_rOut, a_iFlags); }

    TCHAR m_Buffer[sizeof(T) * MaxItems];
};

#endif
