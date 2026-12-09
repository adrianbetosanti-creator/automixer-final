#include "../Source/SmartLink.h"
#include <cassert>
int main(){using namespace smart;Track a{"a","cumbia",100,{1,0,1,0}},b{"b","cumbia",102,{1,0,1,0}},c{"c","banda",100,{0,1,0,1}},d{"d","cumbia",0,{}};std::vector<Track> v{a,b,c,d};assert(next(a,v,{},false)==1);assert(next(a,v,{"b"},true)==-1);assert(similarity(a,d)==-1);assert(next(a,v,{"b"},false)==2);}
