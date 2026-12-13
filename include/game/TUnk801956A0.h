#ifndef GAME_TUNK801956A0_H
#define GAME_TUNK801956A0_H

#include "toshi/Defines.h"
#include "toshi/TSingleton.h"
#include "toshi/TInputInterface.h"
#include "toshi/TInputDeviceMouse.h"
#include "toshi/TInputDeviceKeyboard.h"
#include "toshi/TInputGCDeviceController.h"
#include "toshi/T2DList.h"
#include "toshi/TEvent.h"
#include "toshi/T2Array.h"

class TUnk7F2ABEBCEntry;

// The command fn_7F027BF4 gives for a device (16 bytes, returned by value):
// word 0 the controller's index (-1 unless the device is a
// TInputGCDeviceController), word 1 -1, word 2 the command (7 when there is
// no device) and word 3 the device itself.
struct TUnkCommand {
    TINT m_iUnk00;   // 0x0
    TINT m_iUnk04;   // 0x4
    TINT m_iCommand; // 0x8
    TInputDevice *m_pUnk0C; // 0xC: the device the command came from

    // The same device and index (the command queue compares copies).
    TBOOL operator==(TUnkCommand a_oOther) const
    {
        return m_iUnk00 == a_oOther.m_iUnk00 && m_iUnk04 == a_oOther.m_iUnk04;
    }
    TUnkCommand GetCommand() const { return *this; }
    // Returns by value: every assignment also copies the result to a stack
    // temporary nobody reads (the command queue in game/TUnk801956B4.cpp,
    // TUnk7F1C8B04::Unk7F1C9470).
    TUnkCommand operator=(const TUnkCommand &a_rOther)
    {
        m_iUnk00 = a_rOther.m_iUnk00;
        m_iUnk04 = a_rOther.m_iUnk04;
        m_iCommand = a_rOther.m_iCommand;
        m_pUnk0C = a_rOther.m_pUnk0C;
        return *this;
    }
};

// A command from no device (as Unk7F012F1C returns). Callers store the
// words through the command's address (the first through its base).
inline void ClearCommand(TUnkCommand *a_pCommand)
{
    a_pCommand->m_iUnk00 = -1;
    a_pCommand->m_iUnk04 = -1;
    a_pCommand->m_iCommand = 7;
    a_pCommand->m_pUnk0C = TNULL;
}

// The input map singleton at lbl_801956A0 (its unit is game/Unk7F026E40.cpp),
// with only what the game states call.
class TUnk801956A0 : public TSingleton<TUnk801956A0> { // 0x70 bytes, vtable at 0x6C
public:
    class DeviceNode : public T2DList<DeviceNode>::Node {
    public:
        DeviceNode() : m_pDevice(TNULL), m_iFlag(0) {}
        TInputDevice *m_pDevice; // 0x8
        TINT m_iFlag;            // 0xC
    };

    class DeviceList : public T2DList<DeviceNode> {
    public:
        Iterator Unk7F013368() const __asm__("Unk7F013368__CQ212TUnk801956A010DeviceList");
        Iterator Unk7F013378() const __asm__("Unk7F013378__CQ212TUnk801956A010DeviceList");
        void Unk7F028064(DeviceNode *a_pNode);
        TBOOL Unk7F028090() const;
        DeviceNode *Unk7F0280A4();
        void Unk7F0280D8();
        DeviceNode *Unk7F028128();
        DeviceNode *Unk7F02815C() const;
    };

    struct DeviceEvent {
        TINT m_iStatus;          // 0x0
        TInputDevice *m_pDevice; // 0x4
    };

    // This unit defines these; other units use the renamed symbols.
    TUnk801956A0(); // fn_7F0274D8
    virtual ~TUnk801956A0(); // fn_7F027638
    TBOOL Init();    // fn_7F0276E4
    void Shutdown(); // fn_7F02779C
    void Update(TFLOAT a_fDeltaTime); // fn_7F0277D4

    void Unk7F0278CC(TInputDevice *a_pDevice); // fn_7F0278CC, defined here

    TBOOL Unk7F02783C(TInputDevice *a_pDevice) const;
    void Unk7F027944(TInputDevice *a_pDevice);
    TInputDevice *Unk7F0279E0() const;
    // Registered as plain callbacks through TGenericListener::Connect (with
    // a cast to its TBOOL(void *, void *, void *) type). The receiver comes
    // first, the event last.
    typedef TBOOL t_DeviceStatusCallback(TUnk801956A0 *, void *,
                                         TInputInterface::DeviceStatusEvent *);
    typedef TBOOL t_InputCallback(TUnk801956A0 *, void *,
                                  const TInputInterface::InputEvent *);
    static t_DeviceStatusCallback Unk7F027A38;
    static t_InputCallback Unk7F027B70;
    TUnkCommand Unk7F027BF4(TInputDevice *a_pDevice); // this unit's definition
    void Unk7F027CD8(TInputDevice *a_pDevice, TINT a_iIndex);
    TINT Unk7F027D10(const TUnkCommand &a_rCommand);
    TUnk7F2ABEBCEntry *Unk7F027D18(TInputDevice *a_pDevice);
    void Unk7F2AC144(void *a_pUnk1, void *a_pUnk2) __asm__("Unk7F2AC144__17TUnk7F2ABEBCEntryPQ224TInputGCDeviceController12MotorCommandi");
    static TINT Unk7F027DA0();
    // The same function called as a member with the device (TUnk80195D14::Unk7F1C6060 does).
    TINT Unk7F027DA0Dev(TInputDevice *a_pDevice) __asm__("Unk7F027DA0__12TUnk801956A0");
    TINT Unk7F027DA8(TInputDevice *a_pDevice);
    // The first argument isn't used (the menu passes a command's second word).
    TInputDevice *Unk7F027E24(TINT a_iUnk, TINT a_iPort);
    TBOOL Unk7F027F20(TUINT a_uiIndex) const;
    void Unk7F027F50(TINT a_iUnk, TUINT a_uiIndex);
    TInputDevice *Unk7F027F8C() const;
    // Counts the enabled GameCube controllers (`this` is not used).
    TINT Unk7F027FD4();

    static TINT ms_iUnk00;
    static TINT ms_iUnk04;

    // 0x00: the empty TSingleton base still takes 4 bytes
    TInputDeviceMouse *m_pMouse;              // 0x04
    TInputDeviceKeyboard *m_pKeyboard;        // 0x08
    DeviceList m_oActiveDevices;              // 0x0C
    DeviceList m_oFreeNodes;                  // 0x14
    TGenericListener m_oInputListener;        // 0x1C
    TGenericListener m_oDeviceStatusListener; // 0x30
    TFLOAT m_fDeltaTime;                      // 0x44
    TINT m_iUnk48;                            // 0x48
    TGenericEmitter m_oEmitter;               // 0x4C
    T2Array<TUnk7F2ABEBCEntry *, 4> m_apCommands;  // 0x58
    TFLOAT m_fUnk68;                          // 0x68

};

#endif
