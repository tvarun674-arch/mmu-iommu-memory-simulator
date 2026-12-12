#include "../src/mmu.hpp"
#include <cassert>
#include <random>
#include <fstream>
#include <iostream>
template<class F>void denied(F f){bool caught=false;try{f();}catch(const Fault&){caught=true;}assert(caught);}
int main(){
 Mmu m;std::mt19937 rng(2026);
 for(unsigned i=0;i<64;i++)m.map(0,i*0x400000u+0x1000,0x100000+i*4096,1+(i%7));
 unsigned allowed=0,rejected=0;
 for(unsigned i=0;i<5000;i++){
 unsigned page=rng()%64,off=rng()%4096,access=1u<<(rng()%3);uint32_t va=page*0x400000u+0x1000+off;
 if((1+page%7)&access){assert(m.translate(0,va,access)==0x100000+page*4096+off);++allowed;}
 else{denied([&]{m.translate(0,va,access);});++rejected;}
 }
 m.map(0,0x1000,0x8000,3);assert(m.translate(0,0x1fff,1)==0x8fff);assert(m.translate(0,0x1000,2)==0x8000);
 m.map(0,0x1000,0x9000,1);assert(m.translate(0,0x1000,1)==0x9000);denied([&]{m.translate(0,0x1000,2);});
 m.unmap(0,0x1000);denied([&]{m.translate(0,0x1000,1);});denied([&]{m.translate(99,0,1);});
 Iommu io;io.map(1,0x1000,0xa000,3);io.map(2,0x1000,0xb000,1);
 assert(io.dma(1,0x1234,true)==0xa234);assert(io.dma(2,0x1234,false)==0xb234);
 denied([&]{io.dma(2,0x1000,true);});denied([&]{io.dma(3,0x1000,false);});denied([&]{io.dma(1,0x2000,false);});
 assert(m.hits&&m.misses&&allowed&&rejected);
 std::ofstream f("coverage.json");f<<"{\"random_cases\":5000,\"allowed\":"<<allowed<<",\"denied\":"<<rejected<<",\"tlb_hits\":"<<m.hits<<",\"tlb_misses\":"<<m.misses<<",\"cpu_faults\":"<<m.faults<<",\"dma_isolation_checks\":5}\n";
 std::cout<<"PASS: 5000 randomized translations, remap/unmap, TLB and DMA isolation\n";
}
