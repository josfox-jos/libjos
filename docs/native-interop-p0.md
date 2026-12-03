# Native interoperability P0 — candidate evidence

Base: `52c1c9253a8d71943a30874a6370530ecab00891`. Spec: josfox-jos/jos-spec@a61084bfdc18d0eda7069e38a1b84e1daa4d03b6, sections 2.1 and 8.1 and core schema. Companion Rust branch: fix/native-interop-p0.

| Gate | Status before independent review |
|---|---|
| Original C99 suite | 21/22; remaining legacy NUL assertion cannot be satisfied by NUL-terminated signature; do not mark it passed |
| Expanded C99 fixed-atom oracle suite | 100/100 local, including 500/500 seeded concurrent cases |
| Swift direct and SwiftPM on Linux | 11/11 and 3/3 local |
| C++17, CMake/CTest | local PASS (1/1 CTest) |
| ASan/UBSan | 100,000 successful seals + 100,000 undersized calls, local PASS |
| Rust and actual cross-backend binary parity | pending |
| Apple device/simulator and Windows | pending |
| Published crate archive checksum/provenance | pending |
| Independent review | pending |

These are previous local candidate results, not certification of this commit or independent agent approval. Run CMake/CTest and Swift tests from a clean checkout. Confirm the 100-check harness and sanitizer results independently; verify valid old Artifact IDs unchanged and malformed UTF-8 rejected. The C99 API only seals the fixed atom schema, not arbitrary JCS or signatures. Verify limits, NUL handling, output ownership, and two-pass query semantics.

## Double check
- Reviewer A (not implementer): reproduce native tests and audit ABI, integer bounds, memory and legacy compatibility. Report source commit, commands, OS/toolchain, counts, failures, and raw logs.
- Reviewer B (different from A and implementer): independently derive canonical bytes and SHA-256, test against Rust/Go/official SDKs; check normative clauses and whether any claims overreach.
- Both: no merge, release, or approvals on unexecuted tests; record explicit GO/NO-GO.
