#include "../Source/SmartLink.h"
#include "../Source/RhythmProfile.h"
#include <cassert>
int main(){using namespace smart;Track a{"a","",120,std::vector<double>(96),.4};a.rhythm[0]=1;a.rhythm[40]=1;a.rhythm[80]=1;auto b=a;b.path="b";b.bpm=122;auto c=a;c.path="c";c.rhythm.assign(96,0);c.rhythm[0]=1;c.rhythm[32]=1;c.rhythm[64]=1;Filter f;f.strict=true;f.anchor=&a;auto r=rank(a,{b,c},{},f);assert(r.size()==1&&r[0].index==0);assert(rank(a,{b,c},{"b"},f).empty());auto d=b;d.path="d";d.bpm=180;assert(rank(a,{d},{},f).empty());std::vector<double> env(400);for(int i=10;i<400;i+=50)env[i]=1;auto p=profile::fold(env,50);assert(p.size()==32);double sum=0;for(auto v:p)sum+=v*v;assert(std::abs(sum-1)<1e-9);}
