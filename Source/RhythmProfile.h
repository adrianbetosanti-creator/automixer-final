#pragma once
#include <vector>
#include <cmath>
#include <algorithm>
namespace profile {
// Fold positive band-envelope changes into a four-beat grid, normalized per band.
inline std::vector<double> fold(const std::vector<double>& envelope,double period){
 std::vector<double> out(32); if(period<2||envelope.empty())return out;
 for(size_t i=1;i<envelope.size();++i){double v=std::max(0.0,envelope[i]-envelope[i-1]);double p=std::fmod(i/period,4.0)*8;int k=int(p);out[k%32]+=v*(1-(p-k));out[(k+1)%32]+=v*(p-k);}
 double sum=0;for(auto v:out)sum+=v*v;if(sum>1e-16)for(auto& v:out)v/=std::sqrt(sum);return out;
}
}
