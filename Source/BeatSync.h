#pragma once
#include "Acoustic.h"
namespace beatsync {
struct Plan { bool valid=false; double rate=1, delay=0, incomingPosition=0; };
// Positions are source seconds; delay is wall-clock seconds at outgoing native speed.
inline Plan plan(const acoustic::Result& a,const acoustic::Result& b,double position,double maxChange=0.08,double minConfidence=0.5){
 Plan p;
 for(double x:{a.bpm,b.bpm,a.phaseSeconds,b.phaseSeconds,a.confidence,b.confidence,a.phaseConfidence,b.phaseConfidence,position,maxChange,minConfidence}) if(!std::isfinite(x)) return p;
 if(a.bpm<=0||b.bpm<=0||position<0||maxChange<0||maxChange>=1||minConfidence<0||minConfidence>1||a.confidence<minConfidence||b.confidence<minConfidence||a.phaseConfidence<minConfidence||b.phaseConfidence<minConfidence)return p;
 double period=60/a.bpm, incomingPeriod=60/b.bpm, rate=a.bpm/b.bpm;
 if(std::abs(rate-1)>maxChange||a.phaseSeconds<0||a.phaseSeconds>=period||b.phaseSeconds<0||b.phaseSeconds>=incomingPeriod)return p;
 double delay=std::fmod(a.phaseSeconds-position,period); if(delay<0)delay+=period;
 p.valid=true;p.rate=rate;p.delay=delay;p.incomingPosition=b.phaseSeconds;return p;
}
}
