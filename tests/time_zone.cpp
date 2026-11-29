#include <cassert>
#include <cstring>
#include <map>
#include <string>
#include "../src/core/TimeZoneRules.h"
#include "../src/core/NoteReminder.h"
#include "../src/core/ReminderEngine.h"
// NVS stand-in with the Preferences string calls the loader uses.
struct Store {
    std::map<std::string,std::string> values; bool fail=false;
    bool isKey(const char* key) { return values.count(key)!=0; }
    size_t getString(const char* key,char* out,size_t size) {
        auto it=values.find(key); if(it==values.end() || it->second.size()+1>size) return 0;
        strcpy(out,it->second.c_str()); return it->second.size()+1;
    }
    size_t putString(const char* key,const char* value) { if(fail) return 0; values[key]=value; return strlen(value); }
};
static void local(int64_t epoch,int& hour,int& minute,int& day) {
    time_t t=time_t(epoch); struct tm parts{}; localtime_r(&t,&parts); hour=parts.tm_hour; minute=parts.tm_min; day=parts.tm_mday;
}
static void expect(int64_t epoch,int hour,int minute) { int h,m,d; local(epoch,h,m,d); assert(h==hour && m==minute); }
int main() {
    using namespace spark;
    char rule[TimeZoneRuleSize];
    const int64_t january=1768478400, july=1784116800; // 12:00 UTC on 2026-01-15 and 2026-07-15
    // London: GMT in winter, BST (UTC+1) in summer, from a rule rather than a fixed offset.
    assert(timeZoneRule("Europe/London",0,rule,sizeof(rule)) && !strcmp(rule,"GMT0BST,M3.5.0/1,M10.5.0"));
    applyTimeZone(rule);
    expect(january,12,0); expect(july,13,0);
    expect(1774745940,0,59); expect(1774746000,2,0);   // 2026-03-29 01:00 UTC: clocks go forward
    expect(1792889940,1,59); expect(1792890000,1,0);   // 2026-10-25 01:00 UTC: clocks go back
    // New York (Trenton uses the same zone): EST/EDT. Unchanged V1.3.0 rule.
    assert(timeZoneRule("America/New_York",-18000,rule,sizeof(rule)) && !strcmp(rule,DefaultTimeZone));
    applyTimeZone(rule);
    expect(january,7,0); expect(july,8,0);
    expect(1793512740,1,59); expect(1793512800,1,0);   // 2026-11-01 06:00 UTC: EDT -> EST
    // Unknown zone: fixed offset from Open-Meteo (POSIX sign is west-positive).
    assert(timeZoneRule("Asia/Kathmandu",20700,rule,sizeof(rule)) && !strcmp(rule,"<+0545>-5:45"));
    applyTimeZone(rule); expect(january,17,45);
    assert(fixedOffsetRule(-12600,rule,sizeof(rule)) && !strcmp(rule,"<-0330>+3:30"));
    assert(fixedOffsetRule(0,rule,sizeof(rule)) && !strcmp(rule,"UTC0"));
    assert(fixedOffsetRule(-36000,rule,sizeof(rule)) && !strcmp(rule,"<-1000>+10"));
    assert(!fixedOffsetRule(INT32_MIN,rule,sizeof(rule)) && !fixedOffsetRule(30,rule,sizeof(rule)));
    // No zone in the response keeps the current zone.
    assert(!timeZoneRule("",0,rule,sizeof(rule)) && !timeZoneRule(nullptr,0,rule,sizeof(rule)));
    for(const auto& entry:TimeZoneTable) assert(validTimeZoneRule(entry.rule) && knownTimeZoneRule(entry.name)==entry.rule);
    assert(!validTimeZoneRule("") && !validTimeZoneRule("GMT0;rm") && !validTimeZoneRule(nullptr));
    // Persistence: first boot (no key) keeps US Eastern; a saved London rule survives reboot.
    Store store; strcpy(activeTimeZone(),"UTC0");
    loadTimeZone(store); assert(!strcmp(activeTimeZone(),DefaultTimeZone)); expect(january,7,0);
    assert(saveTimeZone(store,"GMT0BST,M3.5.0/1,M10.5.0"));
    applyTimeZone("UTC0"); loadTimeZone(store); assert(!strcmp(activeTimeZone(),"GMT0BST,M3.5.0/1,M10.5.0")); expect(july,13,0);
    store.values["tz"]="bad;rule"; loadTimeZone(store); assert(!strcmp(activeTimeZone(),DefaultTimeZone));
    store.fail=true; assert(!saveTimeZone(store,"UTC0")); assert(!saveTimeZone(store,"bad;rule"));
    // Reminders are UTC instants: a zone change moves how they read, never when they fire.
    applyTimeZone(DefaultTimeZone);
    const int64_t due=parseReminderDate("2026-12-01 15:00"); assert(due==1796155200); // 15:00 EST = 20:00 UTC
    applyTimeZone("GMT0BST,M3.5.0/1,M10.5.0");
    expect(due,20,0); assert(parseReminderDate("2026-12-01 15:00")==due-5*3600);
    // A daily 15:00 reminder keeps its chosen wall-clock time in London from the next occurrence.
    assert(nextReminderDue(due,ReminderRepeat::Daily,due,15,0)==1796223600); // 2026-12-02 15:00 GMT
    // Daily 09:00 across the UK spring change stays at 09:00 local.
    const int64_t before=parseReminderDate("2026-03-28 09:00"); expect(before,9,0);
    int64_t after=nextReminderDue(before,ReminderRepeat::Daily,before,9,0);
    expect(after,9,0); assert(after-before==23*3600);
}
