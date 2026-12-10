#include <cuda_runtime.h>
#include <cstddef>
__global__ void brighten(const unsigned char* input,unsigned char* output,std::size_t n,int offset) {
    std::size_t i=blockIdx.x*blockDim.x+threadIdx.x;
    if(i<n){int v=int(input[i])+offset;output[i]=static_cast<unsigned char>(v<0?0:(v>255?255:v));}
}
extern "C" cudaError_t launch_brightness(const unsigned char* input,unsigned char* output,std::size_t n,int offset) {
    if(n==0||n>16777216||offset < -255||offset>255||!input||!output) return cudaErrorInvalidValue;
    brighten<<<(n+255)/256,256>>>(input,output,n,offset);
    return cudaGetLastError();
}
