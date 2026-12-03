// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFadeTransitionState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ANTGameState : public TObject {
public:
    virtual ~ANTGameState();
    static TClass ms_oClass;
};

class AFadeTransitionState : public ANTGameState {
    TDECLARE_CLASS();

public:
    virtual ~AFadeTransitionState();

    TUINT8 m_aUnk[0x60];
};

TDEFINE_CLASS_NORUNTIME(AFadeTransitionState, ANTGameState, 0x10000, 1);

AFadeTransitionState::~AFadeTransitionState() {}

#include "game/TUnk7F1C27E4.h"

void TUnk7F1C27E4Record::Unk7F1C27E4(TINT a_iUnk, const void *a_pUnk0, TINT a_iUnk1,
                                     const void *a_pUnk2, TINT a_iUnk2, const void *a_pName)
{
    m_aiUnk[1] = a_iUnk1;
    m_aiUnk[0] = (TINT)a_pUnk0;
    m_aiUnk[2] = (TINT)a_pName;
    if (a_pUnk2 != TNULL) {
        m_aiUnk[4] = a_iUnk2;
        m_aiUnk[3] = (TINT)a_pUnk2;
    } else {
        m_aiUnk[4] = 0;
        m_aiUnk[3] = 0;
    }
}

TUnk7F1C2810::TUnk7F1C2810()
{
    m_iUnk0 = 0;
    m_pUnk4 = TNULL;
    m_iUnk8 = -1;
    m_fUnkC = 0.0f;
}

void TUnk7F1C2810::Unk7F1C2844(TFLOAT a_fDelta)
{
    m_fUnkC += a_fDelta;
}

void TUnk7F1C2810::Unk7F1C2854()
{
    m_iUnk0 = 0;
    m_fUnkC = 0.0f;
}

void TUnk7F1C2810::Unk7F1C286C()
{
    if (IsLastTask())
        return;
    m_iUnk0++;
    m_fUnkC = 0.0f;
}

void TUnk7F1C2810::Unk7F1C28BC(const TUnk7F1C2378Pair **a_ppUnk4, TINT a_iUnk8)
{
    m_pUnk4 = a_ppUnk4;
    m_iUnk8 = a_iUnk8;
    Unk7F1C2854();
}

void TUnk7F1C2810::Unk7F1C28E8()
{
    m_fUnkC = Unk7F0E8424() + 0.01f;
}

#include "game/TUnk7F1C2928.h"

TUnk7F1C2928::TUnk7F1C2928()
{
}

TUnk7F1C2928::~TUnk7F1C2928()
{
}

void TUnk7F1C2928::Unk7F1C296C()
{
    for (TINT i = 0; i < 8; i++) {
        TUnk7F1C2928Node *pNode = new TUnk7F1C2928Node;
        pNode->m_pUnk8 = TNULL;
        pNode->m_iUnkC = 0;
        pNode->m_iUnk10 = 0;
        m_oSpare.PushBack(pNode);
    }
}

void TUnk7F1C2928::Unk7F1C29DC()
{
    m_oSpare.DeleteAll();
    m_oUsed.DeleteAll();
}

TBOOL TUnk7F1C2928::Unk7F1C2A14(ANTCharEntity *a_pEntity)
{
    T2DList<TUnk7F1C2928Node>::Iterator it = m_oUsed.Begin();
    T2DList<TUnk7F1C2928Node>::Iterator itEnd = m_oUsed.End();
    for (; it != itEnd; it++) {
        if (it->m_pUnk8 == a_pEntity)
            return TTRUE;
    }
    return TFALSE;
}

TINT TUnk7F1C2928::Unk7F1C2AA4(ANTCharEntity *a_pEntity)
{
    T2DList<TUnk7F1C2928Node>::Iterator it = m_oUsed.Begin();
    T2DList<TUnk7F1C2928Node>::Iterator itEnd = m_oUsed.End();
    for (; it != itEnd; it++) {
        if (it->m_pUnk8 == a_pEntity)
            return it->m_iUnkC;
    }
    return 0;
}

TINT TUnk7F1C2928::Unk7F1C2B34(ANTCharEntity *a_pEntity)
{
    T2DList<TUnk7F1C2928Node>::Iterator it = m_oUsed.Begin();
    T2DList<TUnk7F1C2928Node>::Iterator itEnd = m_oUsed.End();
    for (; it != itEnd; it++) {
        if (it->m_pUnk8 == a_pEntity)
            return it->m_iUnk10;
    }
    return 0;
}

void TUnk7F1C2928::Unk7F1C2BC4(ANTCharEntity *a_pEntity, TINT a_iState)
{
    T2DList<TUnk7F1C2928Node>::Iterator it = m_oUsed.Begin();
    T2DList<TUnk7F1C2928Node>::Iterator itEnd = m_oUsed.End();
    for (; it != itEnd; it++) {
        if (it->m_pUnk8 == a_pEntity) {
            it->m_iUnk10 = a_iState;
            return;
        }
    }
}

void TUnk7F1C2928::Unk7F1C2C54(ANTCharEntity *a_pEntity)
{
    if (m_oSpare.IsEmpty())
        return;
    if (!Unk7F1C2A14(a_pEntity)) {
        TUnk7F1C2928Node *pNode = m_oSpare.PopBack();
        pNode->m_pUnk8 = a_pEntity;
        pNode->m_iUnkC = 1;
        m_oUsed.PushBack(pNode);
    } else {
        T2DList<TUnk7F1C2928Node>::Iterator it = m_oUsed.Begin();
        T2DList<TUnk7F1C2928Node>::Iterator itEnd = m_oUsed.End();
        for (; it != itEnd; it++) {
            if (it->m_pUnk8 == a_pEntity)
                it->m_iUnkC++;
        }
    }
}

void TUnk7F1C2928::Unk7F1C2D34(ANTCharEntity *a_pEntity)
{
    T2DList<TUnk7F1C2928Node>::Iterator it = m_oUsed.Begin();
    T2DList<TUnk7F1C2928Node>::Iterator itEnd = m_oUsed.End();
    for (; it != itEnd; it++) {
        if (it->m_pUnk8 == a_pEntity) {
            it->m_iUnkC--;
            if (it->m_iUnkC <= 0) {
                it->m_iUnkC = 0;
                it->m_iUnk10 = 0;
                T2DList<TUnk7F1C2928Node>::Iterator itErase = it;
                m_oUsed.Erase(itErase);
                m_oSpare.PushBack(it);
            }
            return;
        }
    }
}
