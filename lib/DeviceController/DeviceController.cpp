#include "DeviceController.h"

void DeviceController::Append(uint8_t* macadr){
    Serial.println("Append");
    Serial.println("a00");
    if(_realSize == 0){
        Serial.println("a001");
        Device* newDevice = new Device(macadr);
        Serial.println("a002");
        _devices[_realSize] = newDevice;
        Serial.println("a003");
        _realSize++;
        Serial.println("a01");
        _currentDevice = _devices[0];
        _indexCurDevice = 0;
        return;
    }
    if(_realSize == 10){
        Serial.println("a02");
        return;
    } 
    for (int i = 0; i < _realSize; i ++){
        Serial.println("afor001");
        int count = 0;
        for (int j = 0; j < 6; j ++){
            Serial.println("aforfor001");
            if (_devices[i]->GetMacAdress()[j] == macadr[j]){
                Serial.println("aaaaaaaaaaa");
                count++;
            }
        }
        if (count == 6){
            Serial.println("pizdec");
            return ;
        }
    }
    Serial.println("a025");
    Device* NewDevice = new Device(macadr);
    Serial.println("a03");
    _devices[_realSize] = NewDevice;
    Serial.println("a04");
    _realSize++;
    // if (_currentDevice == nullptr && _indexCurDevice == -1){
    //     Serial.println("a05");
    //     _currentDevice = _devices[0];
    //     _indexCurDevice = 0;
    // }
}

size_t DeviceController::GetSize(){
    return _realSize;
}

DeviceController::DeviceController(){
    //Serial.println("DeviceController constr");
    // _currentDevice = nullptr;
    // _indexCurDevice = -1;
}

Device* DeviceController::GetCurrentDiv(){
    return _currentDevice; //Проверенно Иваном
}

void DeviceController::Next(){
    Serial.println("Next");
    if (_indexCurDevice == (_realSize - 1)){
        _indexCurDevice = 0;
        
    }
    else {
        _indexCurDevice ++;
    }
    _currentDevice = _devices[_indexCurDevice];
}

void DeviceController::Clear(uint8_t* mac){
    Serial.println("Clear");
    for (int i = 0; i < _realSize; i ++){
        int count = 0;
        for (int j = 0; j < 6; j ++){
            if (_devices[i]->GetMacAdress()[j] == mac[j]){
                count++;
            }
        }
        if (count == 6){
            delete _devices[i];
            //_devices.erase(_devices.begin() + i);
            _devices[i] = nullptr;
            i--;
            _realSize--;
        }
    }
}