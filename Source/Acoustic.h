#pragma once
#include <vector>
#include <cmath>
#include <algorithm>
#include <numeric>
namespace acoustic {
struct Result { double bpm=0, confidence=0, energy=0; std::vector<double> rhythm; double phaseSeconds=0, phaseConfidence=0; std::vector<double> alternateBpm; };
// RMS envelope, normally 100 Hz. Phase is relative to the analysed excerpt.
inline Result analyse(const std::vector<double>& rms, double rate=100) {
 Result r; if(!std::isfinite(rate)||rate<20||rate>1000||rms.size()<rate*8) return r;
 for(double x:rms) if(!std::isfinite(x)||x<0)return r;
 r.energy=std::sqrt(std::inner_product(rms.begin(),rms.end(),rms.begin(),0.0)/rms.size());
 std::vector<double> onset(rms.size());
 for(size_t i=1;i<rms.size();++i) onset[i]=std::max(0.0,rms[i]-rms[i-1]);
 double power=std::inner_product(onset.begin(),onset.end(),onset.begin(),0.0); if(power<1e-12)return r;
 auto corr=[&](int lag){double xy=0,x=0,y=0; for(size_t i=lag;i<onset.size();++i){double a=onset[i],b=onset[i-lag];xy+=a*b;x+=a*a;y+=b*b;}return x*y>0?xy/std::sqrt(x*y):0.0;};
 int lo=int(std::ceil(rate*60/210)),hi=int(std::floor(rate*60/55));
 std::vector<double> c(hi+2); for(int k=lo-1;k<=hi+1;++k)c[k]=corr(k);
 struct Candidate{int lag;double score;};std::vector<Candidate> peaks;
 for(int k=lo;k<=hi;++k)if(c[k]>=c[k-1]&&c[k]>=c[k+1]&&c[k]>=0.18)peaks.push_back({k,c[k]});
 if(peaks.empty())return r;
 double top=0;for(auto p:peaks)top=std::max(top,p.score);
 // Prefer the shortest near-equivalent period; keep octave alternatives explicit.
 int best=0;for(auto p:peaks)if(p.score>=top-0.06){best=p.lag;break;}
 auto refined=[&](int k){double den=c[k-1]-2*c[k]+c[k+1];return k+(den< -1e-9?std::clamp(0.5*(c[k-1]-c[k+1])/den,-0.5,0.5):0.0);};
 double period=refined(best);r.bpm=60*rate/period;r.confidence=c[best];
 for(auto p:peaks){double bpm=60*rate/refined(p.lag);double ratio=bpm/r.bpm;if(p.lag!=best&&p.score>=top*0.75&&(std::abs(ratio-0.5)<0.06||std::abs(ratio-2)<0.12))r.alternateBpm.push_back(bpm);}
 for(int i=1;i<=16;++i)r.rhythm.push_back(corr(std::max(1,int(std::round(period*i/8.0)))));
 double sx=0,sy=0,total=0;constexpr double tau=6.283185307179586;
 for(size_t i=1;i<onset.size();++i){double a=tau*i/period;sx+=onset[i]*std::cos(a);sy+=onset[i]*std::sin(a);total+=onset[i];}
 double phase=std::atan2(sy,sx);if(phase<0)phase+=tau;r.phaseSeconds=phase/tau*period/rate;r.phaseConfidence=total>0?std::hypot(sx,sy)/total:0;
 return r;
}
}
