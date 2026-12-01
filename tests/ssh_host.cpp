#include <cassert>
#include <cstring>
#include "../src/ssh/SshData.h"
using namespace spark;
static bool ok(const char* host){return sshHostError(host)==nullptr;}
static bool says(const char* host,const char* error){const char* e=sshHostError(host);return e && !strcmp(e,error);}
int main(){
    // Table from the bug report.
    assert(ok("192.168.1.100"));
    assert(says("192.168.1.","Invalid IP address"));
    assert(says("256.168.1.100","Invalid IP address"));
    assert(says("192.168.1.999","Invalid IP address"));
    assert(ok("raspberrypi"));
    assert(ok("server.example.com"));
    assert(says("","Host/IP is required"));
    assert(says("server..local","Enter a valid host"));
    // More IPv4 edges: wrong part counts, empty parts, leading zeros (lwIP reads 010 as octal 8).
    assert(ok("0.0.0.0") && ok("255.255.255.255") && ok("10.0.0.84"));
    assert(says("192.168.1","Invalid IP address") && says("1.2.3.4.5","Invalid IP address"));
    assert(says(".1.2.3","Invalid IP address") && says("1..2.3","Invalid IP address") && says("1234","Invalid IP address"));
    assert(says("192.168.010.1","Invalid IP address") && says("1.2.3.1000","Invalid IP address"));
    // Hostnames: labels with digits, hyphens, underscores stay valid.
    assert(ok("pi-4") && ok("host_1.lan") && ok("1password.com") && ok("a") && ok("my-server.local"));
    assert(ok("192.168.1.100.nip.io"));
    // Malformed labels, whitespace and unsupported characters.
    assert(says(".local","Enter a valid host") && says("server.","Enter a valid host"));
    assert(says("-server","Enter a valid host") && says("server-.lan","Enter a valid host"));
    assert(says("my server","Enter a valid host") && says(" pi","Enter a valid host") && says("pi\t","Enter a valid host"));
    assert(says("user@host","Enter a valid host") && says("host:22","Enter a valid host") && says("fe80::1","Enter a valid host"));
}
