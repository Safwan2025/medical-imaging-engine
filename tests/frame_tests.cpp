#include "medframe/frame.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <limits>
void require(bool v,const char* msg){if(!v) throw std::runtime_error(msg);}
template<class F> void rejects(F f){bool caught=false;try{f();}catch(const std::invalid_argument&){caught=true;}require(caught,"expected validation failure");}
int main(){
    using namespace medframe;
    try{
        rejects([]{Frame f(0,10);});
        rejects([]{Frame f(4097,1);});
        Frame f(2,2);f.pixels={0,64,128,255};
        require(adjust(f,0,1).pixels==f.pixels,"identity");
        require(adjust(f,255,1).pixels==std::vector<std::uint8_t>(4,255),"upper clipping");
        require(adjust(f,-255,1).pixels==std::vector<std::uint8_t>(4,0),"lower clipping");
        require(std::abs(mean(f)-111.75)<0.001,"mean");
        Frame single(1,1);single.pixels[0]=42;require(box_blur(single).pixels==single.pixels,"edge replication");
        require(synthetic(64,48,1).pixels==synthetic(64,48,1).pixels,"deterministic source");
        require(synthetic(64,48,1).pixels!=synthetic(64,48,2).pixels,"sequence");
        rejects([&]{adjust(f,0,std::numeric_limits<double>::quiet_NaN());});
        f.pixels.pop_back();rejects([&]{mean(f);});
        std::cout<<"11 checks passed\n";
    }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
