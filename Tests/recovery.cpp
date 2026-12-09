#include "../Source/TempoRecovery.h"
#include <cassert>
int main(){using beatsync::recoveryRate;assert(recoveryRate(1.08,0,10)==1.08);assert(recoveryRate(1.08,10,10)==1);assert(std::abs(recoveryRate(.92,5,10)-.96)<1e-9);assert(recoveryRate(2,0,10)==1.08);assert(recoveryRate(.92,1,0)==1);}
