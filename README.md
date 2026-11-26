# `libjos` — Official C99, CMake & Swift Package Manager SDK for `.jos` (`v2.5.0`)

Zero-dependency **ANSI C99 + CMake + SwiftPM (`JosSwift`)** kernel primitives for **`.jos` (JSON Operating System)** (`application/vnd.jos+json`).

- **Zero heap allocations (`0 malloc`)**: Deterministic stack-only execution (`< 6 KB` stack) suitable for bare-metal firmware, embedded controllers, iOS/macOS native apps, and ultra-low-latency voice/IDE guardrails (`< 2 µs` per step).
- **100% Cross-Language Parity**: Produces bit-for-bit identical RFC 8785 JCS + FIPS 180-4 SHA-256 `art_<64-hex>` digests across C99, Rust, Go, Python, JavaScript, and Swift.

## Quick Start (C99 / Clang / GCC)

```sh
cc -O3 -Iinclude src/libjos.c examples/seal_demo.c -o seal_demo
```

```c
#include "libjos.h"
#include <stdio.h>

int main(void) {
    char json_buf[1024];
    char art_id[69];
    if (jos_seal_atom_buf("voice-payment-guard", "max_mxn=500", json_buf, sizeof(json_buf), art_id) == 0) {
        printf("Sealed crystal: %s\n", art_id);
    }
    return 0;
}
```

## Quick Start (CMake)

```sh
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

## Swift Package Manager (`Package.swift`)

Add `https://github.com/josfox-jos/libjos.git` (`from: "2.5.0"`) to your Xcode project or `Package.swift` dependencies and `import JosSwift`.

## Links

- Open Standard & Spec: https://jos.mx
- Vault & Cloud Hub: https://josfox.cloud
- License: Apache-2.0
