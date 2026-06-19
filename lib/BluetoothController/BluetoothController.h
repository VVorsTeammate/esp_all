#pragma once
#include "BluetoothSerial.h"
#include <DeviceController.h>

class BluetoothController : public DeviceController{
    protected:
        inline static BluetoothController* _bluetoothController = nullptr;
        String myName = "ESP32-BT-Master";
        BluetoothSerial _bs;
        //DeviceController* _devicecontrl = nullptr;
        BluetoothController();
        uint8_t* _buffer = nullptr;
        size_t _bufferSize = 1024 * 64; 
    public:
        bool IsConnect = false;
        void Connect();
        BluetoothController(BluetoothController &other) = delete;
        void operator=(const BluetoothController &) = delete;
        static BluetoothController* GetInstance();
        //void SetDeviceController(DeviceController* devicecontrl);
        // void GetMsg();
        void GetMsgDir(uint16_t index);
        bool GetMsgFile(uint16_t index, bool& flag);
        void GetSizeDir();
        bool IsConnectFl();
        uint8_t* GetBuffer() { return _buffer; }
        int GetBufferSize() { return _bufferSize; }
    };