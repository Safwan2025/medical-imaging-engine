#include "medframe/frame.hpp"
#include <chrono>
#include <iostream>
#include <exception>
int main(int argc,char** argv) {
    try {
        const auto start=std::chrono::steady_clock::now();
        auto f=medframe::box_blur(medframe::adjust(medframe::synthetic(640,480,0),12,1.2));
        medframe::write_pgm(f,argc>1?argv[1]:"synthetic.pgm");
        auto ms=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();
        std::cout<<"Synthetic frame 640x480 | mean="<<medframe::mean(f)<<" | elapsed_ms="<<ms<<"\n";
        return 0;
    } catch(const std::exception& e){ std::cerr<<e.what()<<'\n';return 1; }
}
