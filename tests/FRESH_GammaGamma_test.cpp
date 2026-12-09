// SPDX-License-Identifier: 0BSD
#include "../include/FRESH_GammaGamma.hpp"
namespace F=FRESH_GammaGamma;
struct Witness {
    unsigned calls=0,bytes=0,fail_at=0;
    bool operator()(const char* p,unsigned n) noexcept {
        ++calls;
        if(fail_at&&calls==fail_at) return false;
        if(!p||!n||p[n-1]!=10) return false;
        bytes+=n;return true;
    }
};
int main() {
    Witness direct;
    if(F::replay("ci/FRESH-GammaGamma.sh",direct)!=42||
       direct.calls!=482||direct.bytes!=37916) return 1;
    for(const auto& e:F::entries) {
        Witness wrapper;
        if(F::replay(e.path,wrapper)!=42||wrapper.calls!=483||
           wrapper.bytes!=37916+F::length(e.prefix)) return 2;
    }
    Witness unknown;
    if(F::replay(nullptr,unknown)!=43||unknown.calls) return 3;
    if(F::replay("unknown",unknown)!=43||unknown.calls) return 4;
    for(unsigned i=1;i<=482;++i) {
        Witness failed;failed.fail_at=i;
        if(F::replay("ci/FRESH-GammaGamma.sh",failed)!=44||failed.calls!=i) return 5;
    }
    return 0;
}
