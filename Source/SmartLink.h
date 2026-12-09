#pragma once
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <unordered_set>
namespace smart {
struct Track { std::string path, genre; double bpm=0; std::vector<double> rhythm; double energy=-1; };
inline double similarity(const Track& a,const Track& b) {
 if(a.bpm<=0||b.bpm<=0||a.rhythm.empty()||a.rhythm.size()!=b.rhythm.size()) return -1;
 double dot=0,x=0,y=0; for(size_t i=0;i<a.rhythm.size();++i){dot+=a.rhythm[i]*b.rhythm[i];x+=a.rhythm[i]*a.rhythm[i];y+=b.rhythm[i]*b.rhythm[i];}
 if(x<=0||y<=0)return -1;
 double tempo=std::max(0.0,1-std::abs(a.bpm-b.bpm)/a.bpm*4);
 return .45*tempo+.55*std::clamp(dot/std::sqrt(x*y),0.0,1.0);
}
// Strict selection is separate from legacy scoring for regression comparisons.
struct Metrics {double rhythm=-1,tempo=0,energy=0,score=-1;};
inline Metrics metrics(const Track& a,const Track& b){Metrics m;if(a.bpm<=0||b.bpm<=0||a.rhythm.size()!=96||b.rhythm.size()!=96)return m;
 double best=0;for(int shift=0;shift<32;++shift){double xy=0,x=0,y=0;for(int band=0;band<3;++band)for(int j=0;j<32;++j){double u=a.rhythm[band*32+j],v=b.rhythm[band*32+(j+shift)%32];xy+=u*v;x+=u*u;y+=v*v;}if(x*y>0)best=std::max(best,xy/std::sqrt(x*y));}m.rhythm=std::clamp(best,0.0,1.0);m.tempo=std::max(0.0,1-4*std::abs(a.bpm-b.bpm)/a.bpm);m.energy=(a.energy>=0&&b.energy>=0)?1-std::min(1.0,std::abs(a.energy-b.energy)/std::max(.01,std::max(a.energy,b.energy))):0.5;m.score=.75*m.rhythm+.20*m.tempo+.05*m.energy;return m;}
// Ranked candidates, retaining the original rhythm/tempo weighting.
struct Filter { double minBpm=0,maxBpm=1000,minEnergy=-1,maxEnergy=1; std::string genre; int mode=0; const Track* anchor=nullptr; bool strict=false; };
struct Ranked { size_t index; double score; Metrics detail{}; double anchorRhythm=-1; };
inline std::vector<Ranked> rank(const Track& seed,const std::vector<Track>& library,const std::unordered_set<std::string>& excluded,const Filter& f={},size_t limit=10){
 std::vector<Ranked> out;
 for(size_t i=0;i<library.size();++i){const auto& t=library[i];
 if(t.path==seed.path||excluded.count(t.path)||!std::isfinite(t.bpm)||t.bpm<f.minBpm||t.bpm>f.maxBpm||(!f.genre.empty()&&t.genre!=f.genre))continue;
 if((f.minEnergy>=0||f.maxEnergy<1)&&(t.energy<0||!std::isfinite(t.energy)||t.energy<f.minEnergy||t.energy>f.maxEnergy))continue;
 double score=similarity(seed,t); if(!std::isfinite(score)||score<0)continue;
 if(f.strict){auto m=metrics(seed,t);if(m.rhythm<.70||m.tempo<.40||m.score<.72)continue;double ar=-1;if(f.anchor&&f.mode!=2){ar=metrics(*f.anchor,t).rhythm;if(ar<(f.mode==0?.72:.55))continue;}out.push_back({i,m.score,m,ar});}else out.push_back({i,score});}
 auto cmp=[&](const Ranked& a,const Ranked& b){return a.score!=b.score?a.score>b.score:library[a.index].path<library[b.index].path;};
 auto n=std::min(limit,out.size());std::partial_sort(out.begin(),out.begin()+n,out.end(),cmp);out.resize(n);return out;
}
inline int next(const Track& seed,const std::vector<Track>& library,const std::unordered_set<std::string>& excluded,bool fixed) {
 int best=-1; double score=-1; for(size_t i=0;i<library.size();++i){const auto& t=library[i];if(t.path==seed.path||excluded.count(t.path)||(fixed&&(seed.genre.empty()||t.genre!=seed.genre)))continue;double s=similarity(seed,t);if(s>=0&&s>score){score=s;best=int(i);}}return best;
}
}
