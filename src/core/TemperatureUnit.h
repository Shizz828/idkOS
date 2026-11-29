#pragma once
#include <math.h>
#include <stdint.h>
namespace spark {
// Display preference only, like the 12/24-hour clock. Weather is still fetched,
// validated and cached in Fahrenheit; Celsius is converted when drawn.
inline bool& celsiusTemperature(){static bool enabled=false;return enabled;}
template<typename Store> void loadTemperatureUnit(Store& store){celsiusTemperature()=store.getUChar("tempC",0)==1;}
template<typename Store> bool saveTemperatureUnit(Store& store,bool celsius){
    if(store.putUChar("tempC",celsius?1:0)!=1)return false;
    celsiusTemperature()=celsius;return true;
}
inline int shownDegrees(float fahrenheit){
    return int(lroundf(celsiusTemperature()?(fahrenheit-32.0f)*5.0f/9.0f:fahrenheit));
}
inline const char* temperatureUnit(){return celsiusTemperature()?"C":"F";}
}
