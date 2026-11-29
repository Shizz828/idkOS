#pragma once
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
namespace spark {
// The clock follows the weather location's time zone. Open-Meteo names it
// (IANA, e.g. "Europe/London"); newlib needs a POSIX rule, so known zones map
// to a rule with their DST dates. Unknown zones use the API's current offset,
// which the 10-minute weather refresh corrects after a DST change.
// Epoch values (reminders, weather) are UTC and never change with the zone.
constexpr const char* TimeZoneNamespace="spark-time";
constexpr const char* DefaultTimeZone="EST5EDT,M3.2.0/2,M11.1.0/2"; // V1.3.0 behaviour
constexpr size_t TimeZoneRuleSize=48;
struct TimeZoneEntry { const char* name; const char* rule; };
constexpr TimeZoneEntry TimeZoneTable[]={
    {"America/New_York","EST5EDT,M3.2.0/2,M11.1.0/2"},{"America/Detroit","EST5EDT,M3.2.0,M11.1.0"},
    {"America/Toronto","EST5EDT,M3.2.0,M11.1.0"},{"America/Indiana/Indianapolis","EST5EDT,M3.2.0,M11.1.0"},
    {"America/Kentucky/Louisville","EST5EDT,M3.2.0,M11.1.0"},
    {"America/Chicago","CST6CDT,M3.2.0,M11.1.0"},{"America/Winnipeg","CST6CDT,M3.2.0,M11.1.0"},
    {"America/Denver","MST7MDT,M3.2.0,M11.1.0"},{"America/Boise","MST7MDT,M3.2.0,M11.1.0"},
    {"America/Edmonton","MST7MDT,M3.2.0,M11.1.0"},{"America/Phoenix","MST7"},
    {"America/Los_Angeles","PST8PDT,M3.2.0,M11.1.0"},{"America/Vancouver","PST8PDT,M3.2.0,M11.1.0"},
    {"America/Anchorage","AKST9AKDT,M3.2.0,M11.1.0"},{"Pacific/Honolulu","HST10"},
    {"America/Halifax","AST4ADT,M3.2.0,M11.1.0"},{"America/St_Johns","NST3:30NDT,M3.2.0,M11.1.0"},
    {"America/Puerto_Rico","AST4"},{"America/Mexico_City","CST6"},
    {"America/Bogota","<-05>5"},{"America/Lima","<-05>5"},
    {"America/Sao_Paulo","<-03>3"},{"America/Argentina/Buenos_Aires","<-03>3"},
    {"Europe/London","GMT0BST,M3.5.0/1,M10.5.0"},{"Europe/Dublin","GMT0IST,M3.5.0/1,M10.5.0"},
    {"Europe/Lisbon","WET0WEST,M3.5.0/1,M10.5.0"},{"Atlantic/Canary","WET0WEST,M3.5.0/1,M10.5.0"},
    {"Europe/Paris","CET-1CEST,M3.5.0,M10.5.0/3"},{"Europe/Berlin","CET-1CEST,M3.5.0,M10.5.0/3"},
    {"Europe/Madrid","CET-1CEST,M3.5.0,M10.5.0/3"},{"Europe/Rome","CET-1CEST,M3.5.0,M10.5.0/3"},
    {"Europe/Amsterdam","CET-1CEST,M3.5.0,M10.5.0/3"},{"Europe/Brussels","CET-1CEST,M3.5.0,M10.5.0/3"},
    {"Europe/Vienna","CET-1CEST,M3.5.0,M10.5.0/3"},{"Europe/Zurich","CET-1CEST,M3.5.0,M10.5.0/3"},
    {"Europe/Stockholm","CET-1CEST,M3.5.0,M10.5.0/3"},{"Europe/Oslo","CET-1CEST,M3.5.0,M10.5.0/3"},
    {"Europe/Copenhagen","CET-1CEST,M3.5.0,M10.5.0/3"},{"Europe/Warsaw","CET-1CEST,M3.5.0,M10.5.0/3"},
    {"Europe/Prague","CET-1CEST,M3.5.0,M10.5.0/3"},{"Europe/Budapest","CET-1CEST,M3.5.0,M10.5.0/3"},
    {"Europe/Belgrade","CET-1CEST,M3.5.0,M10.5.0/3"},
    {"Europe/Athens","EET-2EEST,M3.5.0/3,M10.5.0/4"},{"Europe/Helsinki","EET-2EEST,M3.5.0/3,M10.5.0/4"},
    {"Europe/Kyiv","EET-2EEST,M3.5.0/3,M10.5.0/4"},{"Europe/Kiev","EET-2EEST,M3.5.0/3,M10.5.0/4"},
    {"Europe/Bucharest","EET-2EEST,M3.5.0/3,M10.5.0/4"},{"Europe/Sofia","EET-2EEST,M3.5.0/3,M10.5.0/4"},
    {"Europe/Riga","EET-2EEST,M3.5.0/3,M10.5.0/4"},{"Europe/Tallinn","EET-2EEST,M3.5.0/3,M10.5.0/4"},
    {"Europe/Vilnius","EET-2EEST,M3.5.0/3,M10.5.0/4"},
    {"Europe/Istanbul","<+03>-3"},{"Europe/Moscow","MSK-3"},
    {"Africa/Lagos","WAT-1"},{"Africa/Johannesburg","SAST-2"},{"Africa/Nairobi","EAT-3"},
    {"Asia/Dubai","<+04>-4"},{"Asia/Karachi","PKT-5"},{"Asia/Kolkata","IST-5:30"},{"Asia/Calcutta","IST-5:30"},
    {"Asia/Dhaka","<+06>-6"},{"Asia/Bangkok","<+07>-7"},{"Asia/Jakarta","WIB-7"},
    {"Asia/Singapore","<+08>-8"},{"Asia/Hong_Kong","HKT-8"},{"Asia/Shanghai","CST-8"},
    {"Asia/Taipei","CST-8"},{"Asia/Manila","PST-8"},{"Asia/Tokyo","JST-9"},{"Asia/Seoul","KST-9"},
    {"Australia/Perth","AWST-8"},{"Australia/Darwin","ACST-9:30"},{"Australia/Brisbane","AEST-10"},
    {"Australia/Adelaide","ACST-9:30ACDT,M10.1.0,M4.1.0/3"},{"Australia/Sydney","AEST-10AEDT,M10.1.0,M4.1.0/3"},
    {"Australia/Melbourne","AEST-10AEDT,M10.1.0,M4.1.0/3"},{"Australia/Hobart","AEST-10AEDT,M10.1.0,M4.1.0/3"},
    {"Pacific/Auckland","NZST-12NZDT,M9.5.0,M4.1.0/3"},
    {"UTC","UTC0"},{"Etc/UTC","UTC0"},{"GMT","GMT0"},{"Etc/GMT","GMT0"},
};
inline const char* knownTimeZoneRule(const char* name) {
    if(!name) return nullptr;
    for(const auto& entry:TimeZoneTable) if(!strcmp(entry.name,name)) return entry.rule;
    return nullptr;
}
// POSIX offsets are west-positive: UTC+05:30 is "<+0530>-5:30".
inline bool fixedOffsetRule(int32_t offset,char* out,size_t size) {
    if(offset<-50400 || offset>50400 || offset%60) return false;
    if(!offset) { snprintf(out,size,"UTC0"); return true; }
    unsigned magnitude=unsigned(offset<0?-offset:offset),hours=magnitude/3600,minutes=magnitude%3600/60;
    char name[8]; snprintf(name,sizeof(name),"%c%02u%02u",offset<0?'-':'+',hours,minutes);
    if(minutes) snprintf(out,size,"<%s>%c%u:%02u",name,offset<0?'+':'-',hours,minutes);
    else snprintf(out,size,"<%s>%c%u",name,offset<0?'+':'-',hours);
    return true;
}
// Rule for the zone Open-Meteo reported; false keeps the current zone.
inline bool timeZoneRule(const char* name,int32_t offset,char* out,size_t size) {
    if(!name || !name[0]) return false;
    if(const char* rule=knownTimeZoneRule(name)) { if(strlen(rule)>=size) return false; strcpy(out,rule); return true; }
    return fixedOffsetRule(offset,out,size);
}
inline bool validTimeZoneRule(const char* rule) {
    size_t n=rule?strlen(rule):0;
    if(!n || n>=TimeZoneRuleSize) return false;
    for(size_t i=0;i<n;++i) {
        char c=rule[i];
        if(!((c>='A'&&c<='Z')||(c>='a'&&c<='z')||(c>='0'&&c<='9')||strchr("<>+-,.:/",c))) return false;
    }
    return true;
}
// The rule now in effect. Set in setup() before workers start, then only by the weather worker.
inline char* activeTimeZone() { static char rule[TimeZoneRuleSize]="EST5EDT,M3.2.0/2,M11.1.0/2"; return rule; }
inline void applyTimeZone(const char* rule) {
    if(!validTimeZoneRule(rule)) return;
    strcpy(activeTimeZone(),rule);
    setenv("TZ",rule,1); tzset();
}
// Applies the saved rule (or the V1.3.0 default) so an offline boot shows local time.
template<typename Store> void loadTimeZone(Store& store) {
    char rule[TimeZoneRuleSize]{};
    if(!store.isKey("tz") || !store.getString("tz",rule,sizeof(rule)) || !validTimeZoneRule(rule)) strcpy(rule,DefaultTimeZone);
    applyTimeZone(rule);
}
template<typename Store> bool saveTimeZone(Store& store,const char* rule) {
    return validTimeZoneRule(rule) && store.putString("tz",rule)==strlen(rule);
}
}
