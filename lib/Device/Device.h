#pragma once
#include <Arduino.h>
#include <BluetoothSerial.h>

class Device{
private:
    uint8_t* _macAdress;
    bool _connectionState = false;
    uint16_t _DirAll;
public:
    Device(uint8_t* macAdress);
    void SetControllerState();
    bool GetControllerState();
    uint8_t* GetMacAdress();
    uint16_t GetDirAll();
    void SetDirAll(uint16_t dirall);
};