# MMU and IOMMU Memory Simulator
C++ educational 32-bit virtual address translation using two 10-bit page table levels, 4 KiB pages, 16-entry context-tagged TLB with ordered-key eviction, mapping invalidation, R/W/X permissions and device-specific IOMMU contexts. Python CLI wrapper and Streamlit dashboard call the native executable.
## Run
```sh
make test
pip install -r requirements.txt
streamlit run dashboard.py
```
CI runs 5000 seeded randomized translations plus directed permission, remapping, unmapping and DMA isolation checks, Python integration tests and dashboard interaction tests. Coverage is scenario counts, not code coverage. No real hardware, architecture-specific page-table encoding, physical memory bus, multi-page DMA transaction or timing model. Dashboard requests are stateless.
