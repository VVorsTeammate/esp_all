#include "Record.h"
#include <time.h>
#include <WiFi.h>

Record::Record(){
    //_BC = BluetoothController::GetInstance(); 
    //_BC->SetDeviceController(_allDevices);
    _bluetoothController = BluetoothController::GetInstance();
    _client.setClient(&_tcpClient);
    _client.setBufferSizes(16384, 512);  // RX в PSRAM, TX маленький
    _client.setInsecure();
    _client.setDebugLevel(1);
}

Record* Record::GetInstance(){
    if(_record == nullptr){
        _record = new Record();
    }
    uint8_t address[6] =  {0xd8, 0x80, 0x39, 0xff, 0x81, 0xaf};
    _currentDevice = new Device(address);
    _realSize +=1 ;
    Serial.println("set_current_device");
    _indexCurDevice = 0;
    return _record;
}

String Record::getCurrentTime() {
    time_t now = time(nullptr);
    struct tm* timeinfo = gmtime(&now);
    char buffer[30];
    strftime(buffer, sizeof(buffer), "%Y-%m-%dT%H:%M:%SZ", timeinfo);
    return String(buffer);
}

// void Record::SetDeviceCtrl(DeviceController* allDevices){
//     _allDevices = allDevices;
//     //_BC->SetDeviceController(_allDevices);
// }

// void Record::SetData(String data){
//     _data = data.c_str();
// }

long Record::createEcg() {
    Serial.printf("Resolving %s... ", _server);
    IPAddress ip;
    if (WiFi.hostByName(_server, ip)) {
        Serial.printf("OK: %s\n", ip.toString().c_str());
    } else {
        Serial.println("FAILED!");
        return -1;
    }

    Serial.printf("Connecting to %s:%d... ", _server, _port);
    if (!_client.connect(_server, _port)) {
        Serial.printf("FAILED!");
        return -1;
    }
    Serial.println("OK");
    // if (!_client.connect(_server, _port)) {
    //     Serial.println("Create ECG: Connection failed");
    //     return -1;
    // }

    Serial.println("Connected, sending request...");
    
    String url = "/api/create_ecg?creation_time=" + getCurrentTime() + 
                 "&sample_rate=" + String(_sampleRate) + 
                 "&type=I";
    
    _client.print("POST " + url + " HTTP/1.1\r\n");
    _client.print("Host: " + String(_server) + ":" + String(_port) + "\r\n");
    _client.print("X-Session:" + String(_token) + "\r\n");
    _client.print("Content-Length: 0\r\n");
    _client.print("\r\n");

    // Serial.println("Connected, sending request...1");
    // unsigned long timeout = millis() + 15000;
    // Serial.print("millis() = ");
    // Serial.println(millis());
    // Serial.print("timeout = ");
    // Serial.println(timeout);
    // Serial.println("Connected, sending request...2");
    // String response = "";
    // while (millis() < timeout) {
    //     Serial.print("цикл?");
    //     if (_client.available()) {
    //         response += _client.readString();
    //         Serial.print(".");
    //     }
    //     delay(1);
    // }
    // Serial.println("Connected, sending request...3");
    _client.flush();
    delay(100);
    _client.stop();
    
    // int lastNewline = response.lastIndexOf("\r\n");
    // if (lastNewline != -1) {
    //     String body = response.substring(lastNewline + 2);
    //     body.trim();
    //     if (body.length() > 0 && isdigit(body.charAt(0))) {
    //         return body.toInt();
    //     }
    // }
    // return -1;
    return 0;
}

bool Record::appendEcgData(const uint8_t* data, size_t len) {
    if (!_client.connect(_server, _port)) return false;
    
    String url = "/api/append_ecg?id=" + String(_currentEcgId);
    
    _client.print("POST " + url + " HTTP/1.1\r\n");
    _client.print("Host: " + String(_server) + ":" + String(_port) + "\r\n");
    _client.print("X-Session:" + String(_token) + "\r\n");
    _client.print("Content-Type: application/octet-stream\r\n");
    _client.print("Content-Length: " + String(len) + "\r\n");
    _client.print("\r\n");
    
    size_t sent = _client.write(data, len);
    _client.stop();
    
    return sent == len;
}

class Integrator {
private:
    double lastValue = 0;
public:
    void processInPlace(uint8_t* data, size_t dataSize) {
        size_t numSamples = dataSize / 2;
        double running = lastValue;
        for (size_t i = 0; i < numSamples; i++) {
            int16_t sample = data[i*2] | (data[i*2+1] << 8);
            running += sample;
            int16_t integrated = (int16_t)running;
            data[i*2] = integrated & 0xFF;
            data[i*2+1] = (integrated >> 8) & 0xFF;
        }
        lastValue = running;
    }
    void clear() { lastValue = 0; }
};

void Record::processBufferAsEcgPackets(long ecgId, const uint8_t* buffer, size_t bufferSize) {
    Serial.println("processBufferAsEcgPackets");
    const char* SEARCH_WORD = "ECG DATA";
    const int SEARCH_LEN = 8;
    const int HEADER_SIZE = 11;
    
    Integrator integrator;
    int match = 0;
    
    for (size_t pos = 0; pos < bufferSize; pos++) {
        uint8_t b = buffer[pos];
        
        if (b == SEARCH_WORD[match]) {
            match++;
            if (match == SEARCH_LEN) {
                pos++;
                if (pos + HEADER_SIZE >= bufferSize) break;
                
                uint8_t header[HEADER_SIZE];
                for (int i = 0; i < HEADER_SIZE; i++) {
                    header[i] = buffer[pos + i];
                }
                pos += HEADER_SIZE;
                
                uint16_t packageLength = header[0] | (header[1] << 8);
                uint16_t dataSize = packageLength - HEADER_SIZE;
                
                if (dataSize > 0 && dataSize <= 2000 && pos + dataSize <= bufferSize) {
                    Serial.printf("Packet found: dataSize=%d\n", dataSize);
                    uint8_t data[2000];
                    for (size_t i = 0; i < dataSize; i++) {
                        data[i] = buffer[pos + i];
                    }
                    pos += dataSize;
                    
                    integrator.processInPlace(data, dataSize);
                    appendEcgData(data, dataSize);
                }
                
                match = 0;
            }
        } else {
            match = (b == SEARCH_WORD[0]) ? 1 : 0;
        }
    }
}

void Record::SendMessage(){
    Serial.println("SendMessage");
     Serial.printf("1. Before Connect: free=%u, maxBlock=%u\n", ESP.getFreeHeap(), ESP.getMaxAllocHeap());
    _bluetoothController->Connect();
    Serial.printf("2. After Connect: free=%u, maxBlock=%u\n", ESP.getFreeHeap(), ESP.getMaxAllocHeap());
    delay(4000);
    _bluetoothController->GetSizeDir();
    Serial.printf("3. After GetSizeDir: free=%u, maxBlock=%u\n", ESP.getFreeHeap(), ESP.getMaxAllocHeap());

    if(_currentDevice == nullptr){
        Serial.println("Where devices?");
        _bs.disconnect();
        DeviceController::Next();
        return;
    }
    
    if(_bluetoothController->IsConnectFl()){
        uint16_t dirCount = _currentDevice->GetDirAll();
        
        for (uint16_t i = 0; i < dirCount; i++) {
            Serial.printf("Free heap before createEcg: %u bytes\n", ESP.getFreeHeap());
            Serial.printf("Largest free block: %u bytes\n", ESP.getMaxAllocHeap());
            _currentEcgId = createEcg();
            if (_currentEcgId < 0) {
                Serial.println("Failed to create ECG, skipping directory");
                continue;
            }
            Serial.printf("Created ECG ID: %ld for directory %d\n", _currentEcgId, i);
            
            _bluetoothController->GetMsgDir(i);
            delay(2000);
            
            uint16_t fileIndex = 0;
            bool hasMoreFiles = true;
            while(hasMoreFiles){
                bool flag = true;
                hasMoreFiles = _bluetoothController->GetMsgFile(fileIndex, flag);
                Serial.println("hasMoreFiles:");
                Serial.print(hasMoreFiles);
                if(hasMoreFiles){
                    processBufferAsEcgPackets(_currentEcgId, _bluetoothController->GetBuffer(), _bluetoothController->GetBufferSize());
                }
                fileIndex++;
                delay(600);
            }
            delay(1000);
        }
    }
    
    _bs.disconnect();
    //DeviceController::Next();
    delay(1000);
}

// void Record::SendMessage(){
//     Serial.println("SendMessage");
    
//     _bluetoothController->Connect();
//     delay(4000);
//     _bluetoothController->GetSizeDir();
//     uint16_t i = 0;
    
//     if(_currentDevice == nullptr){
//         Serial.println("Where devices?");
//         _bs.disconnect();
//         DeviceController::Next();
//         return;
//     }
    
//     if(_bluetoothController->IsConnectFl()){
//         while(i < _currentDevice->GetDirAll()){
//             _bluetoothController->GetMsgDir(i);
//             delay(2000);
            
//             if (_client.connect("192.168.31.54", 12576)) {
//                 Serial.println("Is Connected to server");
//                 _client.write(_buffer, _bufferSize);
//                 _client.stop();
//             }
            
//             bool flag = true;
//             uint16_t j = 0;
//             uint16_t k = 0;
//             while(flag){
//                 j = 0;
//                 bool flagforfile = true;
//                 while (j < 4){
//                     if (j < 3){
//                         flag = _bluetoothController->GetMsgFile(k, flagforfile);
//                     }
//                     else flag = false;
//                     j++;
//                     Serial.println("Send to server");
//                     if (_client.connect("192.168.31.54", 12576)) {
//                         _client.write(_buffer, _bufferSize);
//                         _client.stop();
//                     }
//                     delay(600);
//                 }
//                 k++;
//             }
//             delay(60000);
//             i++;
//         }
//     }
//     _bs.disconnect();
//     DeviceController::Next();
//     delay(1000);
// }