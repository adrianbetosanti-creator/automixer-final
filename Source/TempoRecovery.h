#pragma once
#include <algorithm>
#include <cmath>
namespace beatsync {
// Pure control envelope, not an audio processor.
inline double recoveryRate(double initial, double elapsed, double duration) {
 if (!std::isfinite(initial)||!std::isfinite(elapsed)||!std::isfinite(duration)||duration<=0) return 1;
 initial=std::clamp(initial,0.92,1.08);
 double x=std::clamp(elapsed/duration,0.0,1.0);
 return initial+(1-initial)*x*x*(3-2*x);
}
}
