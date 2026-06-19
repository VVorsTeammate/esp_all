#include "ActionController.h"

ActionController::ActionController(){
    Serial.println("055555555555550");
    SPIFFS.begin(true);
    Serial.printf("After SPIFFS: %u bytes\n", ESP.getFreeHeap());
    Serial.println("xsssssssssssssssssssss");
    _WC = new WifiController();
    Serial.printf("After WifiController: %u bytes\n", ESP.getFreeHeap());
    // Serial.println("00");
    // // _WSC = new WebServerController();
    // Serial.printf("After WebServerController: %u bytes\n", ESP.getFreeHeap());
    
    _Rec = Record::GetInstance();
    Serial.printf("After Record: %u bytes\n", ESP.getFreeHeap());
    Serial.printf("Largest free block After Record: %u bytes\n", ESP.getMaxAllocHeap());
}

void ActionController::Start(){
    // _WC->PointAcces();
    // _WSC->StartWebServer();

    // delay(1000);
    // _WC->SetWifiname(_WSC->ReadWifiName());
    // _WC->SetWifipass(_WSC->ReadWifiPass());
    // _WC->ConnectToWifi();

    //_Rec->SetDeviceCtrl(_WSC->ReadDevCtrl());
}

void ActionController::Loop(){
    _WC->ConnectToWifi();
    
    if(WiFi.status() == WL_CONNECTED){
            configTime(0, 0, "pool.ntp.org", "time.nist.gov");
            Serial.print("Syncing time");
            int retry = 0;
            while (time(nullptr) < 100000 && retry < 30) {
                delay(1000);
                retry++;
                Serial.print(".");
            }
            Serial.println();
        }
    // if((_WC->GetWifiname() != _WSC->ReadWifiName()) || (_WC->GetWifipass() != _WSC->ReadWifiPass())){
    //     _WC->SetWifiname(_WSC->ReadWifiName());
    //     _WC->SetWifipass(_WSC->ReadWifiPass());
    //     _WC->ConnectToWifi();

    //     if(WiFi.status() == WL_CONNECTED){
    //         configTime(0, 0, "pool.ntp.org", "time.nist.gov");
    //         Serial.print("Syncing time");
    //         int retry = 0;
    //         while (time(nullptr) < 100000 && retry < 30) {
    //             delay(1000);
    //             retry++;
    //             Serial.print(".");
    //         }
    //         Serial.println();
    //     }
    // }
    
    if(WiFi.status() == WL_CONNECTED){
        // _WSC->StopWebServer();
        // Serial.printf("before WiFi.softAPdisconnect(true);: free=%u, maxBlock=%u\n", ESP.getFreeHeap(), ESP.getMaxAllocHeap());
        // WiFi.softAPdisconnect(true);  // отключить AP
        // Serial.printf("after WiFi.softAPdisconnect(true);: free=%u, maxBlock=%u\n", ESP.getFreeHeap(), ESP.getMaxAllocHeap());
        // delay(500);
        // _WSC->DeleteAdd();
        // delay(100);
        _Rec->SendMessage();
        // _WSC->StartWebServer();
    }
    delay(1000);
    Serial.println("loop");
}