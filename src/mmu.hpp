#pragma once
#include <cstdint>
#include <map>
#include <tuple>
#include <stdexcept>
struct Pte {uint32_t frame; unsigned perms;};
struct Fault:std::runtime_error{using runtime_error::runtime_error;};
class Mmu {
 using Key=std::pair<unsigned,uint32_t>;
 std::map<unsigned,std::map<unsigned,std::map<unsigned,Pte>>> tables;
 std::map<Key,Pte> tlb;
public:
 unsigned hits=0,misses=0,faults=0;
 void map(unsigned ctx,uint32_t va,uint32_t pa,unsigned perms){
 if((va|pa)&4095u || !perms || (perms&~7u))throw std::invalid_argument("mapping");
 tables[ctx][va>>22][(va>>12)&1023]={pa>>12,perms};tlb.erase({ctx,va>>12});
 }
 void unmap(unsigned ctx,uint32_t va){tables[ctx][va>>22].erase((va>>12)&1023);tlb.erase({ctx,va>>12});}
 uint32_t translate(unsigned ctx,uint32_t va,unsigned access){
 if(access!=1&&access!=2&&access!=4)throw std::invalid_argument("access");
 Key key{ctx,va>>12};Pte p{};auto it=tlb.find(key);
 if(it!=tlb.end()){++hits;p=it->second;}else{
 ++misses;
 auto c=tables.find(ctx);if(c==tables.end()){++faults;throw Fault("unmapped context");}
 auto l=c->second.find(va>>22);if(l==c->second.end()){++faults;throw Fault("page fault");}
 auto e=l->second.find((va>>12)&1023);if(e==l->second.end()){++faults;throw Fault("page fault");}
 p=e->second;if(tlb.size()>=16)tlb.erase(tlb.begin());tlb[key]=p;
 }
 if(!(p.perms&access)){++faults;throw Fault("permission fault");}
 return (p.frame<<12)|(va&4095);
 }
};
class Iommu {
 Mmu m;
public:
 void map(unsigned dev,uint32_t va,uint32_t pa,unsigned perms){if(perms&4)throw std::invalid_argument("DMA execute");m.map(dev,va,pa,perms);}
 uint32_t dma(unsigned dev,uint32_t va,bool write){return m.translate(dev,va,write?2:1);}
};
