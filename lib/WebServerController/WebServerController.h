#include <ESPAsyncWebServer.h>
#include <SPIFFS.h>
#include <DeviceController.h>

class WebServerController : public DeviceController{
    private:
        //DeviceController* _allDevice;
        void AppendAll(String stringApAll);
        void Delete(String yourInputString, String yourInputString1);
        uint8_t* MACadd(String mac);
    
    public:
        void StopWebServer();
        WebServerController();
        void StartWebServer();
        void DeleteAdd();
        String ReadWifiPass();
        String ReadWifiName();
        //DeviceController* ReadDevCtrl();
        //void Connecter();
        //void SetWifiConfiguration();
    };