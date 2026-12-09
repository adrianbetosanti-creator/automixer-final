#include "../Source/BeatSync.h"
#include <cassert>
int main(){acoustic::Result a,b;a.bpm=128;b.bpm=124;a.phaseSeconds=.1;b.phaseSeconds=.2;a.confidence=b.confidence=a.phaseConfidence=b.phaseConfidence=.9;auto p=beatsync::plan(a,b,1.0);assert(p.valid);assert(std::abs(p.rate-128.0/124)<1e-9);assert(std::abs(p.delay-.0375)<1e-9);assert(p.incomingPosition==.2);b.bpm=90;assert(!beatsync::plan(a,b,1).valid);b.bpm=124;b.phaseConfidence=.1;assert(!beatsync::plan(a,b,1).valid);b.phaseConfidence=.9;assert(!beatsync::plan(a,b,-1).valid);}
