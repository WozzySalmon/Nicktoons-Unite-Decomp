#ifndef GAME_AINPUTMAPMANAGER_H
#define GAME_AINPUTMAPMANAGER_H

#include "toshi/TObject.h"
#include "toshi/TSingleton.h"
#include "toshi/TPString8.h"
#include "toshi/T2Map.h"
#include "toshi/T2Vector.h"
#include "toshi/TStack.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TInputInterface.h"
#include "game/AInputMap.h"

// The key comparison of the manager's three maps (a - b).
struct AInputMapManagerComparator {
    static TINT Compare(TINT a_iA, TINT a_iB) { return a_iA - a_iB; }
};

// OpenBarnyard's AInputCommandArray: here a growable vector of commands
// (0x18 bytes). Clear and Size are in game/Unk7F0115C4.cpp; the vector's
// Capacity and PushBack are emitted in this unit.
class AInputCommandArray {
public:
    // On a buffer of a_iSize commands (the state controller's). Inline,
    // defined in game/Unk7F0115C4.cpp: defined here, it would make the
    // vector's destructor come before the controller event's ThrowGlobal.
    AInputCommandArray(TINT *a_pBuffer, TINT a_iSize);

    void Clear() __asm__("Clear__t15T2DynamicVector1Zi");
    TINT Size() const __asm__("Size__Ct15T2DynamicVector1Zi");
    // Inline; defined in game/AInputMapManager.cpp after the vector's
    // explicit specialisations.
    void AddCommand(TINT a_iCommand);

    T2DynamicVector<TINT> m_oCommands; // 0x0
};

// AInputMapManager (0xFC bytes), as in OpenBarnyard's Input/AInputMapManager.h
// but with three maps, 20 input maps and a stack of pushed maps.
class AInputMapManager : public TObject, public TSingleton<AInputMapManager> {
    TDECLARE_CLASS();

public:
    typedef TInputDevice::Doodad Doodad;

    struct Command {
        Command() {}
        Command(const TPString8 &a_rName, TINT a_iCode, TINT a_iEventType)
            : m_Name(a_rName), m_iCode(a_iCode), m_iEventType(a_iEventType)
        {
        }

        TPString8 m_Name;  // 0x0
        TINT m_iCode;      // 0x4: localised text index
        TINT m_iEventType; // 0x8: bit flags
    };

    typedef T2Map<Doodad, TPString8, AInputMapManagerComparator> DoodadNameMap;
    typedef T2Map<Doodad, TINT, AInputMapManagerComparator> KeyMap;
    typedef T2Map<TINT, Command, AInputMapManagerComparator> CommandMap;
    typedef T2Vector<AInputMap *, 20> InputMapVector;
    typedef TStack<AInputMap *, 20> InputMapStack;

    AInputMapManager();
    virtual ~AInputMapManager();

    AInputMap *FindMap(const TPString8 &a_rName);
    TBOOL ReadControlsData();
    void InitGamepadDoodads();
    void InitCommandMap();
    void BindDoodad(Doodad a_iDoodad, TPString8 a_oName, TINT a_iAction);
    // The action BindDoodad stored for a doodad (0 and false if none).
    TBOOL Unk7F02CD4C(Doodad a_iDoodad, TINT &a_rAction);
    TBOOL GetCommandLocalisedName(TINT a_iCommand, const TWCHAR *&a_rwszOutName);
    TINT GetCommandCode(const TPString8 &a_rName);
    Doodad GetDoodadFromKey(const TPString8 &a_rName);
    TINT Unk7F02D18C(TINT a_iCommand) const;
    void Unk7F02D1B0(AInputMap *a_pInputMap);
    void GetEventCommands(const TInputInterface::InputEvent *a_pEvent, AInputCommandArray &a_rCommands);
    void PushInputMap(AInputMap *a_pInputMap);
    AInputMap *PopInputMap();

    InputMapVector m_InputMaps;          // 0x08
    AInputMap *m_pActiveInputMap;        // 0x5C
    DoodadNameMap m_oDoodadToNameMap;    // 0x60
    KeyMap m_oKeyMap;                    // 0x78
    CommandMap m_oCommandMap;            // 0x90
    InputMapStack m_oPushedInputMaps;    // 0xA8
};

#endif
