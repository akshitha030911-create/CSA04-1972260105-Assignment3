# Task 1 – Linking, Loading and Address Binding (6 marks)

## Files and build
This task contains a shared library, a program linked against it, and a second program that loads it at runtime.

```bash
make
./bank_static
./bank_dynamic
./bank_dlopen
```
`make` creates `libcrypto_demo.so`, a static executable, a dynamically linked executable, and a `dlopen()` executable. This is a harmless demonstration library, not real cryptography.

## Address binding
- Compile-time binding: if the final physical/logical placement is known in advance, addresses can be fixed during compilation; moving the program may require recompilation.
- Load-time binding: relocatable addresses are adjusted by the loader when the program is loaded.
- Execution-time binding: address translation is supported dynamically while the process runs, commonly through hardware such as an MMU.

The compiler translates source files into object files. The linker combines object files and resolves symbols, libraries and relocations. The loader maps the executable and required shared objects into memory, performs relocations and starts the program.

## Static vs dynamic linking
Static linking copies needed library code into the executable. It tends to make the executable larger and updates require rebuilding/redeploying it, but the executable is less dependent on external shared-library availability. Dynamic linking keeps library code in shared objects; multiple processes can share read-only code pages, and a library can be updated independently when ABI compatibility is maintained. Dynamic loading may add loader work and dependency failures. Position-independent code (PIC) can be mapped at different virtual addresses and is commonly used for shared libraries.

## Runtime loading
`bank_dlopen.c` calls `dlopen()` and `dlsym()`. It handles a missing library or symbol by printing the loader error rather than crashing.

## Measurements to collect
```bash
ls -lh bank_static bank_dynamic bank_dlopen libcrypto_demo.so
ldd ./bank_dynamic
/usr/bin/time -v ./bank_static
/usr/bin/time -v ./bank_dynamic
cat /proc/$$/maps | head
```
For actual executable mappings, run `./bank_dynamic` and inspect its PID from another terminal using `cat /proc/PID/maps`. To compare shared pages, use `smaps`/`smaps_rollup` for two simultaneously running copies and compare shared clean pages; exact values depend on Linux, ASLR and page accounting. To test missing-library handling, temporarily rename the demo `.so`, run the dynamic executable and the `dlopen` program, then restore the filename. Do not leave the library renamed.

## Bank recommendation
For a branch application that updates a security library frequently, dynamically linked shared libraries are usually preferable: the library can be patched without distributing a new copy of every executable, and code pages can be shared across processes. The bank should use controlled package deployment, ABI/version testing, signed packages and rollback. Runtime `dlopen()` is useful when encryption is optional or rarely used, but it needs explicit error handling and can defer a failure until the feature is invoked.

## Alternative: load only when needed
With `dlopen()` on first encryption use, start-up can be faster and the library need not be mapped for sessions that never encrypt. The first encryption request incurs load/relocation latency. The program must check the `dlopen()` and `dlsym()` results, report a safe feature-unavailable error, and close the handle with `dlclose()` when appropriate. Complexity is O(1) expected symbol lookup after loader work, while library memory use is proportional to the mapped library pages actually touched; exact loader internals are implementation-dependent.

## Evidence checklist
- [ ] `make` output and all three program outputs
- [ ] `ls -lh` and `ldd` output
- [ ] `/usr/bin/time -v` output for both link modes
- [ ] `/proc/PID/maps` evidence
- [ ] Two-process shared-page observation
- [ ] Missing-library test and restored library
- [ ] Fill in measured sizes/times and final conclusion
