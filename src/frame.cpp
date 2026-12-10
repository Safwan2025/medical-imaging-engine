#include "medframe/frame.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <stdexcept>
namespace medframe {
namespace {
std::size_t checked_size(unsigned w,unsigned h) {
    if (!w || !h || w>4096 || h>4096) throw std::invalid_argument("invalid frame dimensions");
    return static_cast<std::size_t>(w)*h;
}
std::uint8_t clamp(double n) { return static_cast<std::uint8_t>(std::clamp(std::lround(n),0L,255L)); }
}
Frame::Frame(unsigned w,unsigned h):width(w),height(h),pixels(checked_size(w,h)) {}
void Frame::validate() const {
    if(pixels.size()!=checked_size(width,height)) throw std::invalid_argument("invalid frame buffer");
}
Frame synthetic(unsigned w,unsigned h,unsigned sequence) {
    Frame f(w,h);
    const double t=sequence*0.04;
    for(unsigned y=0;y<h;++y) for(unsigned x=0;x<w;++x) {
        const double dx=(x+0.5)/w*2-1, dy=(y+0.5)/h*2-1;
        const double r=std::hypot(dx,dy);
        const double texture=std::sin(dx*19+std::sin(dy*9+t))*std::cos(dy*14-t);
        const double ring=std::sin(r*24-t);
        f.pixels[static_cast<std::size_t>(y)*w+x]=r>0.98?0:clamp(125+40*texture+22*ring-85*r*r);
    }
    return f;
}
Frame adjust(const Frame& in,int brightness,double contrast) {
    in.validate();
    if(brightness < -255 || brightness>255 || !std::isfinite(contrast) || contrast<0 || contrast>4)
        throw std::invalid_argument("invalid filter settings");
    Frame out(in.width,in.height);
    for(std::size_t i=0;i<in.pixels.size();++i)
        out.pixels[i]=clamp((in.pixels[i]-128.0)*contrast+128+brightness);
    return out;
}
Frame box_blur(const Frame& in) {
    in.validate(); Frame out(in.width,in.height);
    for(unsigned y=0;y<in.height;++y) for(unsigned x=0;x<in.width;++x) {
        unsigned sum=0;
        for(int dy=-1;dy<=1;++dy) for(int dx=-1;dx<=1;++dx) {
            auto xx=std::clamp(int(x)+dx,0,int(in.width)-1);
            auto yy=std::clamp(int(y)+dy,0,int(in.height)-1);
            sum+=in.pixels[std::size_t(yy)*in.width+xx];
        }
        out.pixels[std::size_t(y)*in.width+x]=static_cast<std::uint8_t>((sum+4)/9);
    }
    return out;
}
double mean(const Frame& in) {
    in.validate(); double sum=0; for(auto v:in.pixels) sum+=v;
    return sum/in.pixels.size();
}
void write_pgm(const Frame& in,const std::filesystem::path& path) {
    in.validate(); std::ofstream out(path,std::ios::binary);
    out<<"P5\n"<<in.width<<" "<<in.height<<"\n255\n";
    out.write(reinterpret_cast<const char*>(in.pixels.data()),static_cast<std::streamsize>(in.pixels.size()));
    if(!out) throw std::runtime_error("could not write image");
}
}
