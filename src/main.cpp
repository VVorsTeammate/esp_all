#include <ActionController.h>
ActionController* AC;
void setup() {
    Serial.begin(115200);
    void* memoryPool = malloc(70000);
    Serial.println("45454545454");
    AC = new ActionController();
    AC->Start();
}

void loop(){
    AC->Loop();
    delay(3000);
    // Serial.println("45454545454");
}