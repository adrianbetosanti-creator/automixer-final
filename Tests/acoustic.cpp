#include "../Source/Acoustic.h"
#include <cassert>
#include <iostream>
int main(){for(int period:{30,40,50,75,100}){std::vector<double> x(6000);for(size_t i=7;i<x.size();i+=period)x[i]=1;auto r=acoustic::analyse(x);assert(std::abs(r.bpm-6000.0/period)<1);assert(r.rhythm.size()==16);assert(std::abs(r.phaseSeconds-.07)<.015);assert(r.phaseConfidence>.9);std::cout<<r.bpm<<" BPM; phase "<<r.phaseSeconds<<"; confidence "<<r.confidence<<'\n';}assert(acoustic::analyse(std::vector<double>(6000)).bpm==0);assert(acoustic::analyse({}).bpm==0);std::vector<double> x(6000);for(size_t i=7;i<x.size();i+=40)x[i]=1;assert(!acoustic::analyse(x).alternateBpm.empty());}
