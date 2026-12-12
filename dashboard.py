import streamlit as st
from simulator import translate
st.title("MMU and IOMMU simulator")
st.caption("32-bit educational two-level page table model")
mode=st.selectbox("Context",["cpu","dma1","dma2"])
address=st.text_input("Virtual address (hex)","0x1234")
access=st.selectbox("Access",["read","write","execute"])
st.code("CPU: 0x1000 → 0x8000 RW; 0x400000 → 0x9000 RX\nDMA1: 0x1000 → 0xa000 RW\nDMA2: 0x1000 → 0xb000 R")
if st.button("Translate"):
    try:
        r=translate(mode,int(address,16),access)
        if r["ok"]:st.success(f"Physical address: 0x{r['physical']:08x}")
        else:st.error(r["fault"])
    except ValueError:st.error("Invalid address or request")
