#include <cassert>
#include <cstring>
#include "../src/services/WeatherData.h"
// One saved location decides what Home and Weather show (both draw snapshot.location):
// a manual city wins over automatic detection, the New York placeholder is never shown
// as a real place, and weather fetched for one city is never labeled as another.
using namespace spark;
static WeatherLocation place(const char* label,double lat,double lon,bool approximate=false){
    WeatherLocation l;strcpy(l.label,label);l.latitude=lat;l.longitude=lon;l.approximate=approximate;return l;
}
static WeatherData fetched(float temperature){WeatherData w;w.valid=true;w.temperature=temperature;w.updatedAt=ClockMinimum+100;return w;}
int main(){
    const WeatherLocation denver=place("Denver, CO",39.7392,-104.9903),boston=place("Boston, MA",42.3601,-71.0589);
    const WeatherLocation nycByIp=place("New York, NY",40.7128,-74.0060,true);

    // Fresh device, Auto: nothing found yet, so no city is named and nothing is fetched.
    {LocationConfig c;WeatherLocation out;assert(!activeLocation(c,out) && !homeSaved(c) && !autoFound(c));
     WeatherSnapshot s;assert(!showLocation(s,c) && !s.hasLocation && !strcmp(s.location.label,"Finding location"));
     assert(!s.weather.valid);}

    // Manual Denver: Denver everywhere, even with an IP lookup saying New York.
    LocationConfig c;c.mode=LocationMode::Manual;c.manual=denver;c.last=nycByIp;
    {WeatherLocation out;assert(activeLocation(c,out) && !strcmp(out.label,"Denver, CO") && out.latitude==39.7392);}
    WeatherSnapshot s;
    // A cache saved for New York (the old fallback) is dropped at start, not shown as Denver.
    s.location=place("New York, NY",40.7128,-74.0060);s.weather=fetched(50);s.fromDisk=true;s.alerts.known=true;
    assert(showLocation(s,c) && !strcmp(s.location.label,"Denver, CO"));
    assert(!s.weather.valid && !s.fromDisk && !s.alerts.known);
    // Denver's own weather arrives; a later re-show keeps it (same place).
    s.weather=fetched(41);assert(showLocation(s,c) && s.weather.valid && s.weather.temperature==41);
    // Renaming the same coordinates keeps the weather and takes the new name.
    c.manual=place("Denver",39.7392,-104.9903);assert(showLocation(s,c) && s.weather.valid && !strcmp(s.location.label,"Denver"));
    // Another city: the label and weather both switch (Denver's numbers are not shown as Boston's).
    c.manual=boston;assert(showLocation(s,c) && !strcmp(s.location.label,"Boston, MA") && !s.weather.valid);
    assert(s.locationMode==LocationMode::Manual && !s.homeSaved);

    // Home: only a saved Home counts. The untouched placeholder is "Home not set", not New York.
    {LocationConfig h;h.mode=LocationMode::Home;WeatherSnapshot hs;
     assert(!homeSaved(h) && !showLocation(hs,h) && !strcmp(hs.location.label,"Home not set") && !hs.homeSaved);
     h.home=denver;assert(homeSaved(h) && showLocation(hs,h) && !strcmp(hs.location.label,"Denver, CO"));
     assert(hs.homeSaved && !strcmp(hs.homeLabel,"Denver, CO"));
}

    // Auto: the last IP lookup (approximate) is used only in Auto mode.
    {LocationConfig a;a.last=nycByIp;WeatherLocation out;assert(autoFound(a) && activeLocation(a,out) && out.approximate);
     a.mode=LocationMode::Manual;a.manual=denver;assert(activeLocation(a,out) && !out.approximate && !strcmp(out.label,"Denver, CO"));}

    // Auto -> Manual -> Auto: each switch shows the mode's own place.
    {LocationConfig m;m.last=place("Aurora, CO",39.73,-104.83,true);WeatherSnapshot ms;
     assert(showLocation(ms,m) && !strcmp(ms.location.label,"Aurora, CO") && ms.location.approximate);
     m.mode=LocationMode::Manual;m.manual=denver;assert(showLocation(ms,m) && !strcmp(ms.location.label,"Denver, CO"));
     m.mode=LocationMode::Auto;assert(showLocation(ms,m) && !strcmp(ms.location.label,"Aurora, CO"));}

    // Cached vs fresh: a failed refresh keeps the weather and says it is cached.
    {WeatherSnapshot f;f.online=true;f.weather=fetched(41);f.weather.updatedAt=ClockMinimum+100;char age[24];
     weatherFreshness(f,ClockMinimum+200,age,sizeof age);assert(!strncmp(age,"Updated",7));
     f.weatherFailed=true;weatherFreshness(f,ClockMinimum+200,age,sizeof age);assert(!strncmp(age,"Cached",6));
     f.weatherFailed=false;f.online=false;weatherFreshness(f,ClockMinimum+200,age,sizeof age);assert(!strncmp(age,"Offline",7));}
}
