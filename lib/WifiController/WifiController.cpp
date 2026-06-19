#include"WifiController.h"

void WifiController::PointAcces(){
    Serial.print("Setting AP (Access Point)…");
    WiFi.softAP(_ssid, _password);
    IPAddress IP = WiFi.softAPIP();
    Serial.print("AP IP address: ");
    Serial.println(IP);
}

void WifiController::ConnectToWifi(){
    Serial.printf("[ConnectToWifi] BEFORE WiFi.begin: free=%u, maxBlock=%u\n", ESP.getFreeHeap(), ESP.getMaxAllocHeap());
    Serial.print("Try Connect To Wifi... ...");
    // WiFi.begin(_wifiname, _wifipass);
    WiFi.begin("1122", "11111111");

    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 20) {
        delay(500);
        Serial.print(".");
        attempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\nWiFi connected!");
        Serial.print("IP: ");
        Serial.println(WiFi.localIP());
    } else {
        Serial.println("\nWiFi connection failed!");
    }

    // while(WiFi.status() != WL_CONNECTED){
    //     delay(1000);
    //     Serial.print("Try Connect To Wifi... ...");
    // }
    Serial.printf("[ConnectToWifi] AFTER WiFi.begin: free=%u, maxBlock=%u\n", ESP.getFreeHeap(), ESP.getMaxAllocHeap());
}

String WifiController::GetWifiname(){
    return _wifiname;
}

String WifiController::GetWifipass(){
    return _wifipass;
}

void WifiController::SetWifiname(String wifiname){
    _wifiname = wifiname;
}

void WifiController::SetWifipass(String wifipass){
    _wifipass = wifipass;
}