#include <cassert>
#include <cstring>
#include <map>
#include <string>
#include "../src/core/TemperatureUnit.h"
struct Store {
    std::map<std::string,uint8_t> values; bool fail=false;
    uint8_t getUChar(const char* key,uint8_t fallback){auto it=values.find(key);return it==values.end()?fallback:it->second;}
    size_t putUChar(const char* key,uint8_t value){if(fail)return 0;values[key]=value;return 1;}
};
int main() {
    using namespace spark; Store store;
    loadTemperatureUnit(store); assert(!celsiusTemperature() && !strcmp(temperatureUnit(),"F")); // default stays F
    assert(shownDegrees(52.4f)==52 && shownDegrees(-3.6f)==-4);
    assert(saveTemperatureUnit(store,true) && celsiusTemperature() && !strcmp(temperatureUnit(),"C"));
    assert(shownDegrees(32)==0 && shownDegrees(212)==100 && shownDegrees(-40)==-40);
    assert(shownDegrees(50)==10 && shownDegrees(98.6f)==37 && shownDegrees(14)==-10 && shownDegrees(31.5f)==0);
    celsiusTemperature()=false; loadTemperatureUnit(store); assert(celsiusTemperature()); // simulated reboot
    store.fail=true; assert(!saveTemperatureUnit(store,false) && celsiusTemperature());  // failed save keeps C
    store.fail=false; assert(saveTemperatureUnit(store,false)); loadTemperatureUnit(store); assert(!celsiusTemperature());
    store.values["tempC"]=7; loadTemperatureUnit(store); assert(!celsiusTemperature());  // corrupt value: F
}
