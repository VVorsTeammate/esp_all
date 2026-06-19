#pragma once
#include <vector>
#include <Device.h>

class DeviceController{
protected:
    inline static std::vector<Device*> _devices = std::vector<Device*>(10, nullptr); //std::list
    inline static Device* _currentDevice = nullptr;
    inline static int8_t _indexCurDevice =-1;
    inline static int8_t _realSize = 0;
public:
    DeviceController();
    void Append(uint8_t* macadr);

    Device* GetCurrentDiv();
    size_t GetSize();
    void Next();
    void Clear(uint8_t* mac);
    //virtual void AppendAll(String stringApAll) = 0;

};