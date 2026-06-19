#include <WebServerController.h>
#include <Record.h>
#include <WifiController.h>



class ActionController{
private:
    WifiController* _WC;
    WebServerController* _WSC;
    Record* _Rec;
public:
    ActionController();
    void Start();
    void Loop();
};