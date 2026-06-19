#include <Device.h>


Device::Device(uint8_t* macAdress){
    _macAdress = new uint8_t[6];
    for (int i = 0; i < 6; i++){
        _macAdress[i] = macAdress[i];
    }
}

void Device::SetControllerState(){
    _connectionState = !_connectionState;
}

bool Device::GetControllerState(){
    return _connectionState;
}

uint8_t* Device::GetMacAdress(){
    return _macAdress;
}

uint16_t Device::GetDirAll(){
    Serial.println("GetDirAll");
    return _DirAll;
}

void Device::SetDirAll(uint16_t dirall){
    _DirAll = dirall;
}

// void Device::SetData(String strDir){
//     std::string str = strDir.c_str();
//     std::vector<std::string> vecStr;
//     std::string det = "\r\n";
//     for(size_t i = 0; i < 8; i++){
//         vecStr.push_back(str.substr(0, str.find(det)));
//         str.erase(0, str.find(det) + 2);
//     }
//     for(size_t i = 0; i < 8; i++){
//         vecStr[i].erase(0, vecStr[i].find(" "));
//     }
//     _SD = atoi(vecStr[0].c_str());
//     _Dir_cur = atoi(vecStr[1].substr(0, vecStr[1].find("/")).c_str());
//     _Dir_all = atoi(vecStr[1].substr(vecStr[1].find("/") + 1, vecStr[1].size()).c_str());
//     _File = atoi(vecStr[2].c_str());
//     _Length = atoi(vecStr[3].c_str());
//     _SPS = atoi(vecStr[4].c_str());
//     _Channels = atoi(vecStr[5].c_str());
//     _Time = vecStr[6].c_str();
//     _Batt = atoi(vecStr[7].erase(vecStr[7].find("%"), vecStr[7].find("%")).c_str());
    
// }