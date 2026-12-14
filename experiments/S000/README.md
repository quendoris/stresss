# S000 — Minimal resource transition system

Evidence class: simulated. This is a bounded semantic probe, not an isolation mechanism, ISA, security proof or application certification.

State is (cpu, mem, pc, reg, cell, halted). cpu and mem are explicit presence flags; pc, reg and halted are fixed model metadata/registers retained by the outer executor. The immutable fixture INC; STORE; INC; LOAD; HALT is part of the model definition, not a supplied storage device. Initial state is all zero; no guest clocks, network or host interface exist in this model. The outer process necessarily has physical CPU, memory and output.

Events are CPU_ON, CPU_OFF, MEM_ON, MEM_OFF, STEP. Repeated attachment or removal is a no-op. MEM_OFF destroys the cell value, MEM_ON attaches a fresh zero cell; this intentionally models destructive replacement, not reversible detachment. CPU_OFF suspends execution while retaining metadata. STEP advances exactly one fixture instruction if permitted; absent CPU, halted state or absent memory for STORE/LOAD leaves the entire state unchanged. CPU absence takes precedence over HALTED. Arithmetic uses unsigned 8-bit modular semantics. There is no implicit scheduler or clock. External interventions are distinct from guest instructions.

The executable enumerates every word of length 8 over five events (390625 words; 488280 prefix edges counted with multiplicity). It checks local transition invariants and repeated invocation on equal states; it does not independently prove the implementation against a second semantics. A/B are longer controlled examples with identical final resource flags, pc, halt state and memory cell but different register values; C demonstrates blocking and resumption. Counts are event outcomes across prefix edges, not unique states or failure rates.

## Reproduce

From this directory, on a C11 implementation with uint8_t and uint64_t:

    cc -std=c11 -O2 -Wall -Wextra -Werror -pedantic -fsanitize=undefined s000.c -o s000
    ./s000 > replay.txt
    cmp observations.txt replay.txt
    sha256sum -c SHA256SUMS

Observed in one Linux execution environment using GCC 14.2.0 (-O2) and Clang 17.0.0 (-O0), both with the above warning and UBSan options. Both processes exited normally and their output matched byte-for-byte. No sanitizer diagnostic was observed. Windows, FPGA, actual fault isolation and alternate host microarchitectures were not tested.

The trace records all transitions in A/B/C and aggregate counts for exhaustive exploration; it does not archive individual exhaustive histories (they can be regenerated from the fixed enumeration). No wall clock or entropy is consumed by the transition function. The outer observer and executor were not faulted.

Next: independently implemented transition relation, explicit trust/observer boundary and capability identity, non-destructive revocation vs destructive loss, and a portable framed trace. Only then explore nesting and host containment.
