#ifndef TOSHI_TINPUTINTERFACE_H
#define TOSHI_TINPUTINTERFACE_H

#include "toshi/TObject.h"
#include "toshi/TSingleton.h"
#include "toshi/TNodeList.h"
#include "toshi/TEvent.h"
#include "toshi/TArray.h"

class TInputDevice;

// Toshi's input system (OpenBarnyard's TInputInterface.h). TInputInterface
// (0x34 bytes) keeps the devices and the event emitters; the code is in
// src/toshi/TInputInterface.cpp. It has no inline member functions: GCC
// would write a copy of each one TInputInterface.cpp uses.
class TInputInterface : public TObject, public TSingleton<TInputInterface> {
    TDECLARE_CLASS();

public:
    enum EVENT_TYPE {
        EVENT_TYPE_GONE_DOWN,
        EVENT_TYPE_GONE_UP,
        EVENT_TYPE_REPEAT,
        EVENT_TYPE_VIRTUAL,
        EVENT_TYPE_MOVED
    };

    // One input event (0x24 bytes).
    class InputEvent {
    public:
        InputEvent(TInputDevice *a_pDevice, TINT a_iDoodad, EVENT_TYPE a_eEventType);
        InputEvent(TInputDevice *a_pDevice, TINT a_iDoodad, EVENT_TYPE a_eEventType, TFLOAT a_fMagnitude1,
                   TFLOAT a_fMagnitude2);

        TINT GetMagnitudeInt(TINT a_iAxis) const;
        TFLOAT GetMagnitudeFloat(TINT a_iAxis) const;
        TBOOL StartRepeat(TFLOAT a_fFirstRepeatTime, TFLOAT a_fRepeatTime) const;
        TBOOL StartRepeat() const;

        TINT m_iDoodad;            // 0x00
        EVENT_TYPE m_eEventType;   // 0x04
        TBOOL m_bIsMagnitudeFloat; // 0x08
        TINT8 m_iAxisCount;        // 0x0C
        TInputDevice *m_pSource;   // 0x10
        TWCHAR m_wszString[4];     // 0x14
        union {
            TFLOAT Floats[2];
            TINT Ints[2];
        } m_Magnitude; // 0x1C
    };

    typedef TEmitter<TInputInterface, InputEvent> EventEmitter;

    enum DEVICESTATUS {
        DEVICESTATUS_CONNECTED,
        DEVICESTATUS_DISCONNECTED
    };

    struct DeviceStatusEvent {
        DeviceStatusEvent(TInputDevice *a_pDevice, DEVICESTATUS a_eStatus);

        TInputDevice *pDevice; // 0x0
        DEVICESTATUS eStatus;  // 0x4
    };

    typedef TEmitter<TInputInterface, DeviceStatusEvent> DeviceStatusEmitter;

    TInputInterface();
    virtual ~TInputInterface() = 0;

    virtual TBOOL Initialise() = 0;
    virtual TBOOL Deinitialise() = 0;
    virtual TBOOL AcquireAll();
    virtual TBOOL UnacquireAll();
    virtual TBOOL FlushAll();
    virtual void SetExclusiveMode(TBOOL a_bIsExclusive);
    virtual TBOOL GetExclusiveMode() const;
    virtual TINT ProcessEvents(TFLOAT a_fDeltaTime);
    virtual void StopAllRepeats();

    void AddDevice(TInputDevice *a_pDevice);
    TBOOL ReleaseAllDevices();
    TInputDevice *GetDeviceByIndex(const TClass *a_pClass, TUINT a_uiIndex);

    TBOOL m_bIsExclusiveMode;                  // 0x08
    TNodeList<TInputDevice> m_DeviceList;      // 0x0C
    EventEmitter m_InputEventEmitter;          // 0x1C
    DeviceStatusEmitter m_DeviceStatusEmitter; // 0x28
};

// The base of the input devices (0x40 bytes), as in OpenBarnyard without
// the GetAxisInt2/GetAxisFloat2 functions. The code is in
// src/toshi/TInputDevice.cpp.
class TInputDevice : public TObject, public TNodeList<TInputDevice>::TNode {
    TDECLARE_CLASS();

public:
    typedef TInputInterface::EventEmitter EventEmitter;
    typedef TINT Doodad;

    struct DoodadProperties {
        TINT m_iNumAxes;
        TBOOL m_bFlag;
    };

    struct RepeatInfo {
        Doodad iDoodad;     // 0x0
        TFLOAT fLeftTime;   // 0x4
        TFLOAT fRepeatTime; // 0x8
    };

    TInputDevice();
    virtual ~TInputDevice() = 0;

    virtual TBOOL Acquire() = 0;
    virtual TBOOL Unacquire() = 0;
    virtual void Release() = 0;
    virtual void Update(TFLOAT a_fDeltaTime) = 0;
    virtual TBOOL Flush() { return TTRUE; }
    virtual TINT ProcessEvents(EventEmitter &a_rEmitter, TFLOAT a_fDeltaTime) = 0;
    virtual TINT GetButtonCount() const = 0;
    virtual TINT GetAxisCount() const = 0;
    virtual TBOOL GetDoodadProperties(Doodad a_iDoodad, DoodadProperties &a_rProperties) const = 0;
    virtual TBOOL StartRepeat(Doodad a_iDoodad, TFLOAT a_fFirstRepeatTime, TFLOAT a_fRepeatTime);
    virtual void StopRepeat(Doodad a_iDoodad);
    virtual void StopAllRepeats();
    virtual TBOOL IsForceFeedbackDevice() { return TFALSE; }
    virtual const TCHAR *GetButtonFromDoodad(Doodad a_iDoodad) const = 0;
    virtual TBOOL IsDown(Doodad a_iDoodad) const = 0;
    virtual TINT GetAxisInt(Doodad a_iDoodad, TINT a_iAxis) const = 0;
    virtual TFLOAT GetAxisFloat(Doodad a_iDoodad, TINT a_iAxis) const = 0;
    virtual TBOOL IsEnabled() const = 0;
    virtual void ThrowRepeatEvent(EventEmitter &a_rEmitter, RepeatInfo *a_pRepeatInfo, TFLOAT a_fDeltaTime);

    // Stripped from the retail binary (the vtable unit would emit a copy).
    TSTRIPPED TBOOL IsAcquired() const;
    void SetInputInterface(TInputInterface *a_pInterface);

protected:
    TINT ProcessRepeats(EventEmitter &a_rEmitter, TFLOAT a_fDeltaTime);

public:
    TUINT m_uiDeviceIndex;                 // 0x10
    TArray<RepeatInfo> m_Repeats;          // 0x14
    TArray<void *> m_Array2;               // 0x24
    TBOOL m_bUnknown;                      // 0x34
    TBOOL m_bIsAcquired;                   // 0x38
    TInputInterface *m_pInputInterface;    // 0x3C
};

inline TBOOL TInputDevice::IsAcquired() const
{
    return m_bIsAcquired;
}

#endif
