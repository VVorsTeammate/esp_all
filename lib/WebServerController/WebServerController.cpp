#include "WebServerController.h"
//String yourInputString = "d8:80:39:ff:81:af";
//String yourInputString = "d8:80:39:ff:80:3d";
AsyncWebServer server(80);
//add/delete MAC
const char* _TEXT_INPUT1 = "HTML_STR_INPUT1";
const char* _TEXT_INPUT2 = "HTML_STR_INPUT2";
//wifi configuration
const char* _TEXT_INPUT3 = "HTML_STR_INPUT3";
const char* _TEXT_INPUT4 = "HTML_STR_INPUT4";
//server ip
const char* _TEXT_INPUT5 = "HTML_STR_INPUT5";

const char _index_html[] PROGMEM = R"rawliteral(
    <!DOCTYPE HTML><html><head>
    <title>ESP Input Form</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <script>
        function submitMessage() {
        setTimeout(function(){ document.location.reload(false); }, 500);   
        }
    </script></head><body>
    <form action="/get" target="hidden-form">
        Append MAC: (current value: %HTML_STR_INPUT1%): <input type="text" name="HTML_STR_INPUT1">
        <input type="submit" value="Send" onclick="submitMessage()">
    </form><br>
    <form action="/get" target="hidden-form">
        Delete MAC: (current value: %HTML_STR_INPUT2%): <input type="text" name="HTML_STR_INPUT2">
        <input type="submit" value="Send" onclick="submitMessage()">
    </form><br>
     <form action="/get" target="hidden-form">
        Set name Wifi: (current value: %HTML_STR_INPUT3%): <input type="text" name="HTML_STR_INPUT3">
        <input type="submit" value="Send" onclick="submitMessage()">
    </form><br>
     <form action="/get" target="hidden-form">
        Set password Wifi: (current value: %HTML_STR_INPUT4%): <input type="text" name="HTML_STR_INPUT4">
        <input type="submit" value="Send" onclick="submitMessage()">
    </form><br>
    <form action="/get" target="hidden-form">
        Set IP server: (current value: %HTML_STR_INPUT5%): <input type="text" name="HTML_STR_INPUT5">
        <input type="submit" value="Send" onclick="submitMessage()">
    </form>
    <iframe style="display:none" name="hidden-form"></iframe>
    </body></html>)rawliteral";

String readFile(fs::FS &fs, const char * path){
    Serial.printf("Reading file: %s\r\n", path);
    File file = fs.open(path, "r");
    if(!file || file.isDirectory()){
        Serial.println("- empty file or failed to open file");
        return String();
    }
    Serial.println("- read from file:");
    String fileContent;
    while(file.available()){
        fileContent+=String((char)file.read());
    }
    file.close();
    Serial.print(fileContent);
    return fileContent;
}

void writeFile(fs::FS &fs, const char * path, const char * message, bool flag){
    Serial.printf("Writing file: %s\r\n", path);
    File file;
    if(flag) file = fs.open(path, "a");
    else file = fs.open(path, "w");
    if(!file){
        Serial.println("- failed to open file for writing");
        return;
    }

    if(file.print(message)){
        Serial.println("- file written");
    }
    else {
        Serial.println("- write failed");
    }

    file.close();
}

void notFound(AsyncWebServerRequest *request){
    request->send(404, "text/plain", "Not found");
}
 

WebServerController::WebServerController(){
    //_devices = new DeviceController();
    Serial.println("01");
    String stringApAll = readFile(SPIFFS, "/HTML_STR_INPUT1.txt");
    Serial.println("02");
    delay(2000);
    AppendAll(stringApAll);
}

String processor(const String& var){
    if(var == "HTML_STR_INPUT1"){
        return readFile(SPIFFS, "/HTML_STR_INPUT1.txt");
    }

    else if (var == "HTML_STR_INPUT2"){
        return readFile(SPIFFS, "/HTML_STR_INPUT2.txt");
    }

    else if (var == "HTML_STR_INPUT3"){
        return readFile(SPIFFS, "/HTML_STR_INPUT3.txt");
    }

    else if (var == "HTML_STR_INPUT4"){
        return readFile(SPIFFS, "/HTML_STR_INPUT4.txt");
    }

    else if (var == "HTML_STR_INPUT5"){
        return readFile(SPIFFS, "/HTML_STR_INPUT5.txt");
    }

    return String();
}

void WebServerController::StartWebServer(){
    #ifdef ESP32
    if(!SPIFFS.begin(true)){
        Serial.println("An Error has occurred while mounting SPIFFS");
        return;
    }
    #else
    if(!SPIFFS.begin()){
        Serial.println("An Error has occurred while mounting SPIFFS");
        return;
    }
    #endif

    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send_P(200, "text/html", _index_html, processor);
    });

    server.on("/get", HTTP_GET, [] (AsyncWebServerRequest *request) {
    String inputMessage;

    if (request->hasParam(_TEXT_INPUT1)) {
        inputMessage = request->getParam(_TEXT_INPUT1)->value();
        writeFile(SPIFFS, "/HTML_STR_INPUT1.txt", inputMessage.c_str(), true);
    }

    else if (request->hasParam(_TEXT_INPUT2)) {
        inputMessage = request->getParam(_TEXT_INPUT2)->value();
        writeFile(SPIFFS, "/HTML_STR_INPUT2.txt", inputMessage.c_str(), false);
    }

    else if (request->hasParam(_TEXT_INPUT3)) {
        inputMessage = request->getParam(_TEXT_INPUT3)->value();
        writeFile(SPIFFS, "/HTML_STR_INPUT3.txt", inputMessage.c_str(), false);
    }

    else if (request->hasParam(_TEXT_INPUT4)) {
        inputMessage = request->getParam(_TEXT_INPUT4)->value();
        writeFile(SPIFFS, "/HTML_STR_INPUT4.txt", inputMessage.c_str(), false);
    }

    else if (request->hasParam(_TEXT_INPUT5)) {
        inputMessage = request->getParam(_TEXT_INPUT5)->value();
        writeFile(SPIFFS, "/HTML_STR_INPUT5.txt", inputMessage.c_str(), false);
    }

    else {
        inputMessage = "No message sent";
    }

    Serial.println(inputMessage);
    request->send(200, "text/text", inputMessage);
    });
    server.onNotFound(notFound);
    // Serial.printf("Free heap before AsyncTCP begin(): %u bytes\n", esp_get_free_heap_size());
    server.begin();
}

void WebServerController::StopWebServer(){
    server.end();
    delay(500);
}

void WebServerController::AppendAll(String stringApAll){
    Serial.println("AppendAll");
    if(stringApAll.length() < 1) return ;
    Serial.println("AppendAll111111111");
    for(int i = 0; i < stringApAll.length(); i+=17){
        String str = "";
        for(int j = 0; j < 17; j++){
            str += stringApAll[i + j];
        }
        Serial.println(str);
        DeviceController::Append(MACadd(str));
    }
}

void WebServerController::Delete(String yourInputString, String yourInputString1){
    Serial.println("Delete");
    std::string str = yourInputString.c_str();
    std::string str1 = yourInputString1.c_str();
    size_t startpos = str.find(str1);
    if(std::string::npos == startpos){
        writeFile(SPIFFS, "/HTML_STR_INPUT2.txt", "xxx", false);
        return ;
    }
    str.erase(startpos, 17);
    yourInputString = str.c_str();
    writeFile(SPIFFS, "/HTML_STR_INPUT1.txt", str.c_str(), false);
    writeFile(SPIFFS, "/HTML_STR_INPUT2.txt", "xxx", false);
    DeviceController::Clear(MACadd(yourInputString1));
    //AppendAll(yourInputString, AllDev);
}

uint8_t* WebServerController::MACadd(String mac){
    std::string str = mac.c_str();
    str.erase(0, str.length() - 17);
    char* macAdr = const_cast<char*>(str.c_str());
    uint8_t *adress = new uint8_t [6];
    int values[6];
    int i;
    if( 6 == sscanf(macAdr, "%x:%x:%x:%x:%x:%x%*c",&values[0], &values[1], &values[2],&values[3], &values[4], &values[5] ) ){
        for( i = 0; i < 6; ++i ){
            adress[i] = (uint8_t) values[i];
        }
    } 
    return adress;
}

void WebServerController::DeleteAdd(){
    Serial.printf("DeleteAdd BEFORE: free=%u, maxBlock=%u\n", ESP.getFreeHeap(), ESP.getMaxAllocHeap());
    Serial.println("DeleteAdd");
    String stringAp = readFile(SPIFFS, "/HTML_STR_INPUT1.txt");
    String stringDel = readFile(SPIFFS, "/HTML_STR_INPUT2.txt");
    Delete(stringAp, stringDel);
    delay(1000);
    stringAp = readFile(SPIFFS, "/HTML_STR_INPUT1.txt");
    delay(1000);
    DeviceController::Append(MACadd(stringAp));
    Serial.printf("DeleteAdd AFTER: free=%u, maxBlock=%u\n", ESP.getFreeHeap(), ESP.getMaxAllocHeap());
}

String WebServerController::ReadWifiName(){
    return readFile(SPIFFS, "/HTML_STR_INPUT3.txt");
}

String WebServerController::ReadWifiPass(){
    return readFile(SPIFFS, "/HTML_STR_INPUT4.txt");
}

// DeviceController* WebServerController::ReadDevCtrl(){
//     return _devices;
// }
// void WebServerController::SetWifiConfiguration(){
//     String Wifiname = readFile(SPIFFS, "/HTML_STR_INPUT3.txt");
//     String Wifipass = readFile(SPIFFS, "/HTML_STR_INPUT4.txt");
//     if((Wifipass != Wf.GetWifipass()) || (Wifiname != Wf.GetWifiname())){
//         Wf.SetWifiname(Wifiname);
//         Wf.SetWifipass(Wifipass);
//         Wf.ConnectToWifi();
//     }
// }