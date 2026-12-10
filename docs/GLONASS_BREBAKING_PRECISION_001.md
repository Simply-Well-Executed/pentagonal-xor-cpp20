# BREBAKING numerical precision evidence — 2026-12-08

Status: literature evidence, not reproduced hardware results. Nine distinct publications, not nine independent replications. References only; no external code or license imported.

| ID | Publication and durable locator | Design implication |
|---|---|---|
| R01 | Demmel and Nguyen, Fast Reproducible Floating-Point Summation (2013), https://doi.org/10.1109/ARITH.2013.9 | Order-independent reproducibility is feasible; not necessarily exact. |
| R02 | Collange et al., Numerical reproducibility for the parallel reduction on multi- and many-core architectures (2015), https://www.sciencedirect.com/science/article/pii/S0167819115001155 | Superaccumulation and correct rounding on heterogeneous architectures. |
| R03 | Gupta et al., Deep Learning with Limited Numerical Precision (2015), https://proceedings.mlr.press/v37/gupta15.html | Rounding strategy matters in low-precision training. |
| R04 | Micikevicius et al., Mixed Precision Training (2018), https://arxiv.org/abs/1710.03740 | Loss scaling and higher-precision accumulation can support reduced precision. |
| R05 | Ahrens, Demmel and Nguyen, Algorithms for Efficient Reproducible Floating Point Summation (2020), https://doi.org/10.1145/3389360 | Binned reproducible accumulation; reproducibility differs from exactness. |
| R06 | Fasi et al., Numerical behavior of NVIDIA tensor cores (2021), https://doi.org/10.7717/peerj-cs.330 | Hardware-specific rounding and intermediate arithmetic need targeted tests. |
| R07 | On the reproducibility of fully convolutional neural networks for modeling time-space-evolving physical systems (2022), https://www.cambridge.org/core/journals/data-centric-engineering/article/on-the-reproducibility-of-fully-convolutional-neural-networks-for-modeling-timespaceevolving-physical-systems/D201A692A95CD8EE474FDDC52E694814 | Double precision reduced variability in the investigated models; not a universal guarantee. |
| R08 | Fasi et al., Matrix Multiplication in Multiword Arithmetic: Error Analysis and Application to GPU Tensor Cores (2023), https://doi.org/10.1137/21M1465032 | Multiword arithmetic can improve accuracy-performance tradeoffs. |
| R09 | Li et al., FTTN: Feature-Targeted Testing for Numerical Properties of NVIDIA & AMD Matrix Accelerators (2024), https://ieeexplore.ieee.org/abstract/document/10701338 | Targeted cross-vendor arithmetic probes; preprint https://arxiv.org/abs/2403.00232. |

## BREBAKING/LADDERDI/1
Unsigned full-width 64-bit words; little-endian byte serialization; 1–16 limbs in ascending significance. Addition returns the final carry and writes caller-owned low limbs. Exact result is low limbs plus carry times 2^(64*N). Subtraction returns borrow with analogous reconstruction. No floating-point or GPU execution is implied. Exactness, reproducibility, and transport integrity are separate properties. 13X is a checkpoint, not a proven leakage threshold. Hardware identifiers E3983/Z76/Z64 and inherent bus corruption remain unverified. No claim that all AI training is defective.

Qualification: independent bitwise addition/subtraction oracle and explicit byte witnesses; deterministic synthetic fixtures; all widths; boundary carry/borrow and alias checks. Native MSVC execution pending. Future multiplication, division, floating-point superaccumulator and AI training experiments require separately frozen protocols. No modification to prior RAMEN/BUNTING or BIGMAC contracts.
