# `libjos` — C99, CMake & SwiftPM SDK for `.jos`

Zero-heap C99 primitives for SHA-256 and deterministic sealing of the fixed atom schema. The C ABI is not a complete JSON parser, generic JCS implementation or signature verifier. Cross-language parity is tested against pinned conformance vectors; it must not be inferred from self-verification.

## C99 quick start

```sh
cc -std=c99 -O3 -Iinclude src/libjos.c examples/seal_demo.c -o seal_demo
./seal_demo
```

`jos_seal_atom_buf` returns the positive JSON byte count (excluding NUL) on success or -1 on failure. Legacy strings terminate at their first NUL. Use `jos_seal_atom_utf8` for length-delimited UTF-8, including embedded NUL and output size queries. No lossy conversion or Unicode normalization is performed. Names contain 1–128 Unicode scalar values; objectives contain 0–1000. The default document `meta.version` is independent of the library release.

## CMake and SwiftPM

```sh
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
swift test
```

Swift consumers import `JosSwift` and call `Jos.sealAtom(name:objective:)`. The wrapper copies UTF-8 bytes and allocates a correctly sized output buffer. It does not verify signatures or authorize execution.

## Links

- Open Standard & Spec: https://jos.mx
- Vault & Cloud Hub: https://josfox.cloud
- License: Apache-2.0
