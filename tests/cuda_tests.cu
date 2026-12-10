#include <cuda_runtime.h>
#include <iostream>
#include <cstddef>
extern "C" cudaError_t launch_brightness(const unsigned char*,unsigned char*,std::size_t,int);
int main(){
    unsigned char h[4]={0,100,240,255},out[4]={};unsigned char *a=nullptr,*b=nullptr;
    auto run=[&](){return cudaMalloc(&a,4)==cudaSuccess&&cudaMalloc(&b,4)==cudaSuccess&&
      cudaMemcpy(a,h,4,cudaMemcpyHostToDevice)==cudaSuccess&&launch_brightness(a,b,4,20)==cudaSuccess&&
      cudaMemcpy(out,b,4,cudaMemcpyDeviceToHost)==cudaSuccess&&out[0]==20&&out[1]==120&&out[2]==255&&out[3]==255;};
    bool ok=run();if(a)cudaFree(a);if(b)cudaFree(b);
    std::cout<<(ok?"CUDA parity sample passed":"CUDA parity sample failed")<<'\n';return ok?0:1;
}
