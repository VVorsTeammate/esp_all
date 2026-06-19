#include <WiFi.h>
#include <string>

class WifiController{
    private:
      const char* _ssid = "111";
      const char* _password = "123456789";
      String _wifiname;
      String _wifipass;
    
    public:
      WifiController(){};
      void PointAcces();
      void ConnectToWifi();
      String GetWifiname();
      String GetWifipass();
      void SetWifiname(String wifiname);
      void SetWifipass(String wifipass);
    };