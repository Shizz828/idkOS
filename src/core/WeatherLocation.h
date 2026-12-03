#pragma once
#include <stdint.h>
#include <math.h>
#include <string.h>
namespace spark {
enum class LocationMode : uint8_t { Auto, Home, Manual };
struct WeatherLocation {
    double latitude=40.7128,longitude=-74.0060;
    char label[28]="New York, NY",country[3]="US";
    bool approximate=false;
};
struct LocationConfig {
    uint32_t version=1;
    LocationMode mode=LocationMode::Auto;
    WeatherLocation home,manual,last;
};
inline bool validLocation(const WeatherLocation& l) {
    return isfinite(l.latitude) && isfinite(l.longitude) && l.latitude>=-90 && l.latitude<=90 &&
           l.longitude>=-180 && l.longitude<=180 && l.label[0] && l.label[27]==0 && l.country[2]==0;
}
inline bool sameLocation(const WeatherLocation& a,const WeatherLocation& b) {
    return fabs(a.latitude-b.latitude)<0.0001 && fabs(a.longitude-b.longitude)<0.0001;
}
// The saved layout above never changes (older and newer builds read the same bytes), so
// "never set" is read from the values themselves:
// - Home is set only by Ctrl+S in the location form; an untouched Home still holds the
//   built-in placeholder (New York), never a real choice.
// - Auto's place comes only from the IP lookup, and a looked-up place is always marked
//   approximate; an unmarked one is the placeholder.
inline bool placeholderLocation(const WeatherLocation& l) {
    const WeatherLocation fallback;
    return sameLocation(l,fallback) && !strcmp(l.label,fallback.label) && !l.approximate;
}
inline bool homeSaved(const LocationConfig& c) { return !placeholderLocation(c.home); }
inline bool autoFound(const LocationConfig& c) { return c.last.approximate; }
// The one place weather is fetched for and shown, from the saved mode:
// Manual -> the typed city, Home -> the saved Home, Auto -> the last IP lookup.
// False when the mode has no real place yet (Auto before its first lookup, Home never
// saved): then nothing is fetched and no city is named, rather than a stand-in city.
inline bool activeLocation(const LocationConfig& c,WeatherLocation& out) {
    switch(c.mode) {
    case LocationMode::Manual: out=c.manual; return true;
    case LocationMode::Home: if(!homeSaved(c)) return false; out=c.home; return true;
    default: if(!autoFound(c)) return false; out=c.last; return true;
    }
}
}
