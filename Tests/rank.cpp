#include "../Source/SmartLink.h"
#include <cassert>
int main(){using namespace smart; Track a{"a","cumbia",100,{1,0,1,0},.4}, b{"b","cumbia",102,{1,0,1,0},.5}, c{"c","banda",100,{0,1,0,1},.2}; std::vector<Track> v{a,b,c}; auto r=rank(a,v,{});assert(r.size()==2&&r[0].index==1); Filter f;f.genre="banda";assert(rank(a,v,{},f)[0].index==2);f.minEnergy=.3;assert(rank(a,v,{},f).empty());assert(rank(a,v,{"b"},{},1)[0].index==2);assert(rank(a,v,{}, {},0).empty()); for(int i=0;i<20000;++i){auto t=b;t.path=std::to_string(i);v.push_back(t);}assert(rank(a,v,{}, {},10).size()==10);}
