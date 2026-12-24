#ifndef GAME_AINPUTDEVICEMANAGER_H
#define GAME_AINPUTDEVICEMANAGER_H

#include "toshi/Defines.h"
#include "toshi/TSingleton.h"
#include "toshi/TInputInterface.h"
#include "toshi/TInputDeviceMouse.h"
#include "toshi/TInputDeviceKeyboard.h"
#include "toshi/TInputGCDeviceController.h"
#include "toshi/T2DList.h"
#include "toshi/TEvent.h"
#include "toshi/T2Array.h"

class TVibrator;

// The command fn_7F027BF4 gives for a device (16 bytes, returned by value):
// word 0 the controller's index (-1 unless the device is a
// TInputGCDeviceController), word 1 -1, word 2 the command (7 when there is
// no device) and word 3 the device itself.
struct ADeviceCommand {
    TINT m_iUnk00;   // 0x0
    TINT m_iUnk04;   // 0x4
    TINT m_iCommand; // 0x8
    TInputDevice *m_pDevice; // 0xC: the device the command came from

    // The same device and index (the command queue compares copies).
    TBOOL operator==(ADeviceCommand a_oOther) const
    {
        return m_iUnk00 == a_oOther.m_iUnk00 && m_iUnk04 == a_oOther.m_iUnk04;
    }
    ADeviceCommand GetCommand() const { return *this; }
    // Returns by value: every assignment also copies the result to a stack
    // temporary nobody reads (the command queue in game/AJoinManager.cpp,
    // AControllerMessageScreen::RejoinDevice).
    ADeviceCommand operator=(const ADeviceCommand &a_rOther)
    {
        m_iUnk00 = a_rOther.m_iUnk00;
        m_iUnk04 = a_rOther.m_iUnk04;
        m_iCommand = a_rOther.m_iCommand;
        m_pDevice = a_rOther.m_pDevice;
        return *this;
    }
};

// A command from no device (as MakeNoDeviceCommand returns). Callers store the
// words through the command's address (the first through its base).
inline void ClearCommand(ADeviceCommand *a_pCommand)
{
    a_pCommand->m_iUnk00 = -1;
    a_pCommand->m_iUnk04 = -1;
    a_pCommand->m_iCommand = 7;
    a_pCommand->m_pDevice = TNULL;
}

// The input map singleton at lbl_801956A0 (its unit is game/Unk7F026E40.cpp),
// with only what the game states call.
class AInputDeviceManager : public TSingleton<AInputDeviceManager> { // 0x70 bytes, vtable at 0x6C
public:
    class DeviceNode : public T2DList<DeviceNode>::Node {
    public:
        DeviceNode() : m_pDevice(TNULL), m_iFlag(0) {}
        TInputDevice *m_pDevice; // 0x8
        TINT m_iFlag;            // 0xC
    };

    class DeviceList : public T2DList<DeviceNode> {
    public:
        Iterator Begin() const __asm__("Begin__CQ219AInputDeviceManager10DeviceList");
        Iterator End() const __asm__("End__CQ219AInputDeviceManager10DeviceList");
        void PushBack(DeviceNode *a_pNode);
        TBOOL IsEmpty() const;
        DeviceNode *PopFront();
        void DeleteAll();
        DeviceNode *PopBack();
        DeviceNode *Back() const;
    };

    struct DeviceEvent {
        TINT m_iStatus;          // 0x0
        TInputDevice *m_pDevice; // 0x4
    };

    // This unit defines these; other units use the renamed symbols.
    AInputDeviceManager(); // fn_7F0274D8
    virtual ~AInputDeviceManager(); // fn_7F027638
    TBOOL Init();    // fn_7F0276E4
    void Shutdown(); // fn_7F02779C
    void Update(TFLOAT a_fDeltaTime); // fn_7F0277D4

    void AddDevice(TInputDevice *a_pDevice); // fn_7F0278CC, defined here

    TBOOL IsActive(TInputDevice *a_pDevice) const;
    void RemoveDevice(TInputDevice *a_pDevice);
    TInputDevice *GetFirstDevice() const;
    // Registered as plain callbacks through TGenericListener::Connect (with
    // a cast to its TBOOL(void *, void *, void *) type). The receiver comes
    // first, the event last.
    typedef TBOOL t_DeviceStatusCallback(AInputDeviceManager *, void *,
                                         TInputInterface::DeviceStatusEvent *);
    typedef TBOOL t_InputCallback(AInputDeviceManager *, void *,
                                  const TInputInterface::InputEvent *);
    static t_DeviceStatusCallback DeviceStatusCallback;
    static t_InputCallback InputCallback;
    ADeviceCommand GetCommandFor(TInputDevice *a_pDevice); // this unit's definition
    void TakeVibrator(TInputDevice *a_pDevice, TINT a_iIndex);
    TINT GetPort(const ADeviceCommand &a_rCommand);
    TVibrator *GetVibrator(TInputDevice *a_pDevice);
    void RunScript(void *a_pUnk1, void *a_pUnk2) __asm__("RunScript__9TVibratorPQ224TInputGCDeviceController12MotorCommandi");
    static TINT Unk7F027DA0();
    // The same function called as a member with the device (APlayerManager::SetController does).
    TINT Unk7F027DA0Dev(TInputDevice *a_pDevice) __asm__("Unk7F027DA0__19AInputDeviceManager");
    TINT GetPortOf(TInputDevice *a_pDevice);
    // The first argument isn't used (the menu passes a command's second word).
    TInputDevice *FindDevice(TINT a_iUnk, TINT a_iPort);
    TBOOL IsVibrationOn(TUINT a_uiIndex) const;
    void SetVibration(TINT a_iUnk, TUINT a_uiIndex);
    TInputDevice *GetLastDevice() const;
    // Counts the enabled GameCube controllers (`this` is not used).
    TINT CountControllers();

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
    T2Array<TVibrator *, 4> m_apCommands;  // 0x58
    TFLOAT m_fUnk68;                          // 0x68

};

#endif
