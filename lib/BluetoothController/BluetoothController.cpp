#include "BluetoothController.h"

void btCallback(esp_spp_cb_event_t event, esp_spp_cb_param_t *param){
    switch (event)
    {
    case ESP_SPP_INIT_EVT:
        Serial.println("ESP_SPP_INIT_EVT");
        break;
    case ESP_SPP_UNINIT_EVT:
        Serial.println("ESP_SPP_UNINIT_EVT");
        break;
    case ESP_SPP_DISCOVERY_COMP_EVT:
        Serial.println("ESP_SPP_DISCOVERY_COMP_EVT");
        break;
    case ESP_SPP_OPEN_EVT:
        //Событие установки соединения
        break;
    case ESP_SPP_CLOSE_EVT:
        BluetoothController::GetInstance()->IsConnect = false;
        Serial.println("ESP_SPP_CLOSE_EVT");
        break;    
    case ESP_SPP_START_EVT:
        Serial.println("ESP_SPP_START_EVT");
        break;  
    case ESP_SPP_CL_INIT_EVT:
        BluetoothController::GetInstance()->IsConnect = true;
        Serial.println("ESP_SPP_CL_INIT_EVT");
        break;  
    case ESP_SPP_DATA_IND_EVT:
        //Событие возникает при получении данных
        break;  
    case ESP_SPP_CONG_EVT:
        Serial.println("ESP_SPP_CONG_EVT");
        break;  
    case ESP_SPP_WRITE_EVT:
        Serial.println("ESP_SPP_WRITE_EVT");
        break;  
    case ESP_SPP_SRV_OPEN_EVT:
        Serial.println("ESP_SPP_SRV_OPEN_EVT");
        break;  
    case ESP_SPP_SRV_STOP_EVT:
        Serial.println("ESP_SPP_SRV_STOP_EVT");
        break; 
    default:
        Serial.println("Exception event");
        break;
    }
}

BluetoothController::BluetoothController(){
        _bs.begin(myName, true);
        _bs.register_callback(btCallback);
        _bufferSize = 1024 * 64;
        _buffer = (uint8_t*)ps_malloc(_bufferSize);
    }

void BluetoothController::Connect(){
    Serial.println("Connect");
    if (DeviceController::GetSize() == 0){
        Serial.println("Connect0");
        return ;
    }
    bool isconnected;

    // uint8_t *address;
    uint8_t address[6] =  {0xd8, 0x80, 0x39, 0xff, 0x81, 0xaf};

    Serial.println("Connect1");
    
    // address = DeviceController::GetCurrentDiv()->GetMacAdress(); // = {0xAA, 0xBB, 0xCC, 0x11, 0x22, 0x33}
    Serial.println("Connect2");
    delay(500);
    isconnected = _bs.connect(address);
    Serial.println("Connect3");
    if(isconnected){
        Serial.println("Connected Successfully!");
        for (int i = 0; i < 6; i++){
            Serial.println(address[i]);
        }
    } else {
        int count = 0;
        while(!_bs.connected(15000) && count != 2){
            Serial.println("Failed to connect. Make sure remote device is available and in range, then restart app.");
            isconnected = _bs.connect(address);
            delay(15000);
            if(isconnected){
                Serial.println("Connected Successfully!");
                for (int i = 0; i < 6; i++){
                    Serial.println(address[i]);
                }
            }
            count++;
        }
    }
}

// void BluetoothController::SetDeviceController(DeviceController* devicecontrl){
//     _devices = devicecontrl;
// }

BluetoothController* BluetoothController::GetInstance(){
    if(_bluetoothController == nullptr){
            _bluetoothController = new BluetoothController();
        }
        return _bluetoothController;
}

bool BluetoothController::IsConnectFl(){
    return _bs.connected();
}

void BluetoothController::GetMsgDir(uint16_t index){
    Serial.println("GetMsgDir");
    if(IsConnectFl()){
        String request1 = "DIR SET " + String(index + 2);
        _bs.println(request1);
        delay(4000);
        _bs.readBytes(_buffer, _bufferSize);
        delay(1000);
    }
}

bool BluetoothController::GetMsgFile(uint16_t index, bool& flag){
    Serial.println("GetMSGFile");
    if(flag){
        Serial.println("flag");
        flag = false;
        String request2 = "GET FILE  " + String(index + 1);
        Serial.println("flag:");
        Serial.print(request2);
        _bs.println(request2);
        delay(100);
        int i = 0;
        if(!(_buffer[0] + _buffer[7] == 143)){
            while (i < _bufferSize){
                _buffer[i] = _bs.read();
                i++;
            }
            return true;
        }
        else{
            return false;
        }
    }
    else{
        Serial.println("No flag");
        int i = 0;
        while (i < _bufferSize){
            _buffer[i] = _bs.read();
            i++;
        }
        flag = false;
        return true;
    }
}

void BluetoothController::GetSizeDir(){
    Serial.println("GetSizeDir");
    if(_bluetoothController->IsConnectFl()){
        _bs.println("DIR ?");
        delay(2000);
        std::string str = (_bs.readString()).c_str();
        std::string otv;
        std::string det = "\r\n";
        uint16_t res;
        for(size_t i = 0; i < 2; i++){
            otv = str.substr(0, str.find(det));
            if (i == 1){
                otv = str.substr(0, str.find(det));
            }
            str.erase(0, str.find(det) + 2);
        }
        otv.erase(0, otv.find(" "));
        res = atoi(otv.substr(otv.find("/") + 1, otv.size()).c_str());
        _currentDevice->SetDirAll(res);
    }
}

// void BluetoothController::GetMsg(){
//     _bs.println("FIND");
//     delay(2000);
//     uint8_t* str = new uint8_t[4];
//     _bs.readBytes(str, 4);
//     int realbytes = 0;
//     //delay(1000);
//     if((str[0] + str[1]) == 154){
//         _bs.println("DIR ?");
//         delay(2000);
//         realbytes = _bs.readBytes(_buffer, _bufferSize);
//         delay(2000);
//     }
//     delete [] str;
//     Serial.print(realbytes);
// }