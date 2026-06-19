#include <BluetoothController.h>
#include <WiFiClient.h>
#include <ESP_SSLClient.h>

class Record : public BluetoothController{
private:
    inline static Record* _record = nullptr;
    Record();
    WiFiClient _tcpClient;
    ESP_SSLClient _client;
    const char* _server = "cardio-lighthouse.ru";
    const int _port = 8443;
    const int _sampleRate = 500;
    const char* _token = "";

    long _currentEcgId = -1;

    String getCurrentTime();
    long createEcg();
    bool appendEcgData(const uint8_t* data, size_t len);
    void processBufferAsEcgPackets(long ecgId, const uint8_t* buffer, size_t bufferSize);

public:
    Record(Record &other) = delete;
    void operator=(const Record &) = delete;
    //void SetDeviceCtrl(DeviceController* allDevices);
    void SendMessage();
    //void SetData(String data);
    static Record* GetInstance();
};