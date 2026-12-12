import json, subprocess
from pathlib import Path
def translate(mode, address, access):
    if mode not in ("cpu","dma1","dma2") or access not in ("read","write","execute") or not isinstance(address,int) or not 0<=address<=0xffffffff:
        raise ValueError("Invalid translation request")
    p=subprocess.run([str(Path(__file__).resolve().parent/"mmu"),mode,hex(address),access],capture_output=True,text=True,timeout=5)
    if p.returncode not in (0,1):raise RuntimeError(p.stderr or "Native simulator failed")
    return json.loads(p.stdout)
