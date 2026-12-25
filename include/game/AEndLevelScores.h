#ifndef GAME_AENDLEVELSCORES_H
#define GAME_AENDLEVELSCORES_H

#include "game/T2GUIElement.h"
#include "game/AGUIFader.h"
#include "toshi/T2Vector.h"
#include "toshi/T2Array.h"

class APlayerEntity;

// A column of one AEndLevelScoreRow per player (0x94 bytes, vtable
// _vt.15AEndLevelScores, only the destructor overridden), the players with the
// highest value first. The code is in game/AEndLevelScores.cpp.
class AEndLevelScores : public T2GUIElement {
public:
    typedef T2Vector<AEndLevelScoreRow *, 4> ItemList;

    // A player, a value read from the huddata for its index and another
    // for its character.
    class Entry {
    public:
        Entry() : m_pPlayer(TNULL), m_fPlayerScale(1.0f), m_iTokens(-1) {}

        Entry operator=(const Entry &a_rOther)
        {
            m_pPlayer = a_rOther.m_pPlayer;
            m_fPlayerScale = a_rOther.m_fPlayerScale;
            m_iTokens = a_rOther.m_iTokens;
            return *this;
        }

        APlayerEntity *m_pPlayer; // 0x0
        TFLOAT m_fPlayerScale;           // 0x4
        TINT m_iTokens;             // 0x8
    };

    AEndLevelScores(TFLOAT a_fSpacing);
    virtual ~AEndLevelScores();

    // Makes the elements and stacks them.
    void CreateItems();
    // The value for the character a_iCharacter (0 when there is none).
    TINT GetTokens(TINT a_iCharacter);
    TFLOAT GetScale(TINT a_iIndex);
    APlayerEntity *GetPlayer(TINT a_iIndex);
    // The first element's size.
    void GetItemSize(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);

    ItemList m_oItems;      // 0x4C
    TFLOAT m_fSpacing;      // 0x60
    T2Array<Entry, 4> m_aEntries; // 0x64
};

#endif
