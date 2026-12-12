#include "mmu.hpp"
#include <iostream>
#include <string>
int main(int argc,char**argv){
 try{
 if(argc!=4)return 2;
 std::string mode=argv[1];unsigned long long raw=std::stoull(argv[2],nullptr,0);if(raw>0xffffffffULL)return 2;
 uint32_t va=raw;std::string op=argv[3];unsigned a=op=="read"?1:op=="write"?2:op=="execute"?4:0;if(!a)return 2;
 Mmu m;Iommu io;m.map(0,0x1000,0x8000,3);m.map(0,0x400000,0x9000,5);io.map(1,0x1000,0xa000,3);io.map(2,0x1000,0xb000,1);
 uint32_t pa;
 if(mode=="cpu")pa=m.translate(0,va,a);
 else if(mode=="dma1"||mode=="dma2"){if(a==4)throw Fault("DMA execute denied");pa=io.dma(mode=="dma1"?1:2,va,a==2);}
 else return 2;
 std::cout<<"{\"ok\":true,\"physical\":"<<pa<<"}\n";
 }catch(const Fault&){std::cout<<"{\"ok\":false,\"fault\":\"translation or permission denied\"}\n";return 1;}catch(const std::exception&){return 2;}
}
