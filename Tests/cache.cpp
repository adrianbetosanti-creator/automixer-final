#include "../Source/AnalysisCache.h"
#include <cassert>
int main(){sqlite3* db=nullptr;assert(sqlite3_open(":memory:",&db)==SQLITE_OK);assert(cache::init(db));acoustic::Result a{120,.8,.2,{.1,.2}},b;assert(cache::put(db,"a",1,2,a));assert(cache::get(db,"a",1,2,b));assert(b.bpm==120&&b.rhythm==a.rhythm);assert(!cache::get(db,"a",2,2,b));assert(!cache::get(db,"a",1,3,b));sqlite3_close(db);}
