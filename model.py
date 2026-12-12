class MMU:
    def __init__(self): self.pages={}
    def map(self,domain,vpn,ppn,writable=False):
        self.pages[domain,vpn]=(ppn,writable)
    def translate(self,domain,addr,write=False):
        if addr<0: raise PermissionError("address")
        vpn,off=divmod(addr,4096)
        if (domain,vpn) not in self.pages: raise PermissionError("unmapped")
        ppn,w=self.pages[domain,vpn]
        if write and not w: raise PermissionError("read only")
        return ppn*4096+off
