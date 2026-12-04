# NullDependenceCypher

> **Status: Work in Progress (Not Finished)**  
> This project is currently under active development and is **not complete**. Several core components (including full AES encryption, the IPv4 transformation pipeline, and the CLI entry point) are still being studied and implemented. Expect incomplete modules and ongoing refactoring.

This is a personal learning project where I implement basic encryption, padding, and data transformation routines from scratch in C++, without using the C++ Standard Library (STL).

The goal isn't to build a production crypto libr# NullDependenceCypher

> **Status: Work in Progress**  
> This project is under active development. The interactive CLI, XOR/RC4 encryptors, and IPv4 obfuscation pipeline are implemented and functional, while full AES encryption (`AesEncryption`) is still being studied and completed.

This is a personal learning project where I implement basic encryption, padding, and data transformation routines from scratch in C++, without using the C++ Standard Library (STL).

The goal isn't to build a production crypto library (you should never roll your own crypto for real-world security). I'm using this repository to learn how these algorithms work at the byte level, practice manual memory management on Windows, and get comfortable working directly with Win32 APIs instead of relying on `std::vector` or `std::string`.

## Why no STL?

Writing everything manually forces me to pay attention to buffer sizes, lifetimes, ownership, and cleanup:
- Memory is allocated directly through Win32 (`HeapAlloc` / `VirtualAlloc`).
- Buffers and sensitive states (like the RC4 key schedule) are wiped with `RtlSecureZeroMemory` before being freed.
- Classes that own raw buffers (`InputParser`, `Pkcs7Padder`, `ObfuscatedMatrix`) implement the Rule of Five manually.
- Algorithms sit behind simple interfaces (`IEncryptor`, `ITransformer`) so the caller can either pass a pre-allocated buffer or let the module allocate one.

## How the Code is Structured

The codebase is split into small, focused components so each piece can be studied and tested on its own:

- **Interfaces & Constants (`Interfaces.h`, `Constants.h`)**  
  Defines the common contracts for the project: `IEncryptor` (`Encrypt`, `Decrypt`, `DeleteAndZero`, `PrintEncryptionInstructions`, `PrintDecryptionCode`) and `ITransformer` (`Transform`, `Reverse`, `PrintEncryptionInstructions`, `PrintDecryptionCode`), along with `EncryptorEntry` and `TransformerEntry`. Each encryptor supports a dual memory model via `allocateBySystem` — either the caller provides an output buffer, or the module allocates one on the process heap and exposes `DeleteAndZero` to securely wipe and free it. `Constants.h` keeps block sizes, key limits, and buffer capacities in one place.

- **Algorithm Registry (`LookupTables.h`, `LookupTableManager.h`)**  
  `LookupTables` acts as a fixed-size registry holding arrays of `EncryptorEntry` (XOR variants, RC4) and `TransformerEntry` (IPv4 obfuscation), allocating instances on construction and freeing them in its destructor. `LookupTableManager` wraps the registry and exposes safe lookup accessors for counts, display names, and interface pointers.

- **Input, Padding, Matrix & Debug Helpers (`InputParser`, `Pkcs7Padder`, `ObfuscatedMatrix`, `Dumper.h`)**  
  - `InputParser` converts hex strings into raw bytes, allocating a fixed buffer via `VirtualAlloc`, implementing full copy/move semantics (Rule of Five), wiping memory with `RtlSecureZeroMemory` before calling `VirtualFree`, and providing `TryParseUInt32` for menu parsing.
  - `Pkcs7Padder` pads arbitrary byte buffers to a target block size (used for block-aligned operations like IPv4 formatting or AES) using `HeapAlloc` / `HeapFree` and manual Rule of Five management.
  - `ObfuscatedMatrix` manages heap-allocated 2D string arrays for obfuscated outputs (such as IPv4 chunks) with full Rule of Five ownership semantics.
  - `Dumper.h` provides `DumpHexMemory` (16-byte hex + ASCII memory view), `DumpRawBytes` (copy-pasteable C byte array), and `DumpRawStrings` (copy-pasteable C string array).

- **Encryption Modules (`Xor*`, `Rc4Encryptor`, `AesOperations`, `AesEncryption`)**  
  - Three XOR implementations (`XorEncryption`, `XorPositionDependendEncryption`, `XorRollingKeyEncryption`) experimenting with repeating keys, index-dependent mixing, and rolling-key masks.
  - `Rc4Encryptor` implements the full RC4 Key-Scheduling Algorithm (KSA) and Pseudo-Random Generation Algorithm (PRGA) manually, zeroing out `Rc4Context` as soon as the operation finishes.
  - `AesOperations` implements the standalone NIST FIPS 197 math and state transformations (GF(2^8) arithmetic, dynamic S-Box / inverse S-Box generation, `SubBytes`, `ShiftRows`, `MixColumns`, and their inverses), while `AesEncryption` is the wrapper class that will tie them together.
  - Each implemented module also prints usage instructions and a standalone decryption code stub directly from the CLI.

- **Data Transformation (`IpV4Obfuscation`)**  
  Uses `Pkcs7Padder` with 4-byte blocks and `ObfuscatedMatrix` to encode raw byte payloads into dotted IPv4-style strings (`Transform`) and parse them back (`Reverse`). Also outputs both a manual zero-API parser and a WinAPI de-obfuscation stub using `RtlIpv4StringToAddressA` (`ntdll.dll`).

- **CLI & Console (`CliController.h`, `Console.h`, `ZeroStlCrypto.cpp`)**  
  `ConsoleManager` (`Console.h`) handles console menu output and raw Win32 input via `ReadConsoleA`. `CliController` drives the interactive workflow (selecting encryption vs. obfuscation, picking an algorithm, entering payloads/keys, and inspecting outputs or decryption stubs). `ZeroStlCrypto.cpp` wires the flow together in `main()`.

## Current Progress

| Module | Status | Notes |
| :--- | :--- | :--- |
| **XOR Encryption** | Implemented | Repeating-key XOR, position-dependent XOR, and rolling-key XOR + decryption stubs |
| **RC4** | Implemented | Manual KSA and PRGA implementation; wipes internal state after running + decryption stub |
| **AES Math Primitives** | In progress | GF(2^8) math, dynamic S-Box / Inv S-Box generation, `SubBytes`, `ShiftRows`, `MixColumns`, and their inverses |
| **AES Cipher** | Not finished | Stub only — still studying how Key Expansion, `AddRoundKey`, and the round loop tie everything together |
| **PKCS#7 Padding** | Implemented | Manual block padding with Win32 heap allocation |
| **IPv4 Obfuscation & Matrix** | Implemented | Full `Transform`/`Reverse` pipeline via `ObfuscatedMatrix` + manual & `ntdll.dll` de-obfuscation stubs |
| **Lookup Tables & Manager** | Implemented | Polymorphic registry (`IEncryptor` / `ITransformer`) managing available modules |
| **Hex Input Parser & Dumper** | Implemented | Parses hex input into raw bytes (`VirtualAlloc`) and prints hex + ASCII, raw byte, and raw string dumps |
| **CLI Menu & `main()`** | Implemented | Interactive console flow wired end-to-end through `CliController` and `ConsoleManager` |

## AES & Reference Material

For the AES implementation, I am working directly from the official **[NIST FIPS 197 (Update 1)](./NIST.FIPS.197-upd1.pdf)** specification, included in this repository so I have the exact reference alongside the code while studying.

Right now, `AesOperations` covers the individual transformations (finite field arithmetic, S-Box generation, state matrix operations), while `AesEncryption` is still unfinished until I'm completely clear on how all the pieces connect together.

## Building

Built on Windows (x64) with MSVC (Visual Studio):
1. Open the solution (`.sln`) in Visual Studio.
2. Select `x64` (`Debug` or `Release`).
3. Build the project.

No external libraries or package managers are required — only standard Windows SDK headers (`<windows.h>`).

## Disclaimer

This code is strictly for learning C++, Windows memory APIs, and the internals of cryptographic algorithms. It is incomplete, not constant-time, not audited, and not meant for protecting real data.
```[cite: 3, 4]ary (you should never roll your own crypto for real-world security). I'm using this repository to learn how these algorithms work at the byte level, practice manual memory management on Windows, and get comfortable working directly with Win32 APIs instead of relying on `std::vector` or `std::string`.

## Why no STL?

Writing everything manually forces me to pay attention to buffer sizes, lifetimes, ownership, and cleanup:
- Memory is allocated directly through Win32 (`HeapAlloc` / `VirtualAlloc`).
- Buffers and sensitive states (like the RC4 key schedule) are wiped with `RtlSecureZeroMemory` before being freed.
- Classes that own raw buffers (`InputParser`, `Pkcs7Padder`) implement the Rule of Five manually.
- Algorithms sit behind simple interfaces (`IEncryptor`, `ITransformer`) so the caller can either pass a pre-allocated buffer or let the module allocate one.

## How the Code is Structured

The codebase is split into small, focused components so each piece can be studied and tested on its own:

- **Interfaces & Constants (`Interfaces.h`, `Constants.h`)**  
  Defines the common contracts for the project: `IEncryptor` (`Encrypt`, `Decrypt`, `DeleteAndZero`) and `ITransformer` (`Transform`, `Reverse`, `DeleteAndZero`), along with `UserData` and entry structs. Each encryptor supports a dual memory model via `allocateBySystem` — either the caller provides an output buffer, or the module allocates one on the process heap and exposes `DeleteAndZero` to securely wipe and free it. `Constants.h` keeps block sizes, key limits, and buffer capacities in one place.

- **Algorithm Registry (`LookupTables.h`)**  
  Instead of scattering hardcoded instances everywhere, `LookupTables` acts as a simple fixed-size registry holding arrays of `EncryptorEntry` (XOR variants, RC4) and `TransformerEntry` (IPv4 obfuscation). Each entry pairs a display name with a pointer to an interface implementation. The class allocates these instances on construction and frees them in its destructor.

- **Input, Padding & Debug Helpers (`InputParser`, `Pkcs7Padder`, `Dumper.h`)**  
  - `InputParser` converts hex strings into raw bytes, allocating a fixed page via `VirtualAlloc`, implementing full copy/move semantics (Rule of Five), and wiping memory with `RtlSecureZeroMemory` before calling `VirtualFree`.
  - `Pkcs7Padder` pads arbitrary byte buffers to a target block size (used for block-aligned operations like IPv4 formatting or AES) using `HeapAlloc` / `HeapFree` and manual Rule of Five management.
  - `Dumper.h` provides `DumpHexData`, a lightweight helper that prints raw buffers in a classic 16-byte hex + ASCII layout for quick inspection.

- **Encryption Modules (`Xor*`, `Rc4Encryptor`, `AesOperations`, `AesEncryption`)**  
  - Three XOR implementations (`XorEncryption`, `XorPositionDependendEncryption`, `XorRollingKeyEncryption`) experimenting with repeating keys, index-dependent mixing, and simple rolling key operations.
  - `Rc4Encryptor` implements the full RC4 Key-Scheduling Algorithm (KSA) and Pseudo-Random Generation Algorithm (PRGA) manually, zeroing out `Rc4Context` as soon as the operation finishes.
  - `AesOperations` implements the standalone NIST FIPS 197 math and state transformations (GF(2^8) arithmetic, dynamic S-Box / inverse S-Box generation, `SubBytes`, `ShiftRows`, `MixColumns`, and their inverses), while `AesEncryption` is the wrapper class that will eventually tie them together.

- **Data Transformation (`IpV4Obfuscation`)**  
  Uses `Pkcs7Padder` with 4-byte blocks and includes helper routines (`GenerateIpv4` / `RevertToShell`) to encode 4-byte chunks into dotted IPv4-style strings and parse them back into raw bytes.

- **CLI Skeleton (`UserInteractionInterface.h`, `ZeroStlCrypto.cpp`)**  
  `UserInteractionInterface` holds `LookupTables` and `UserData` and begins laying out the interactive console flow. `ZeroStlCrypto.cpp` is the entry point (`main()`), currently kept empty while the underlying modules are still being completed.

## Current Progress

| Module | Status | Notes |
| :--- | :--- | :--- |
| **XOR Encryption** | Implemented | Repeating-key XOR, position-dependent XOR, and rolling-key XOR |
| **RC4** | Implemented | Manual KSA and PRGA implementation; wipes internal state after running |
| **AES Math Primitives** | In progress | GF(2^8) math, dynamic S-Box / Inv S-Box generation, `SubBytes`, `ShiftRows`, `MixColumns`, and their inverses |
| **AES Cipher** | Not finished | Stub only — still studying how Key Expansion, `AddRoundKey`, and the round loop tie everything together |
| **PKCS#7 Padding** | Implemented | Manual block padding with Win32 heap allocation |
| **IPv4 Formatting** | Not finished | Helper functions for 4-byte blocks are written; full `Transform`/`Reverse` pipeline still pending |
| **Lookup Tables & Interfaces** | Implemented | Polymorphic registry (`IEncryptor` / `ITransformer`) managing available modules |
| **Hex Input Parser & Dumper** | Implemented | Parses hex input into raw bytes (`VirtualAlloc`) and prints hex + ASCII dumps |
| **CLI Menu & `main()`** | Not finished | Skeleton only — modules are not wired together yet |

## AES & Reference Material

For the AES implementation, I am working directly from the official **[NIST FIPS 197 (Update 1)](./NIST.FIPS.197-upd1.pdf)** specification, included in this repository so I have the exact reference alongside the code while studying.

Right now, `AesOperations` covers the individual transformations (finite field arithmetic, S-Box generation, state matrix operations), while `AesEncryption` is still unfinished until I'm completely clear on how all the pieces connect together.

## Building

Built on Windows (x64) with MSVC (Visual Studio):
1. Open the solution (`.sln`) in Visual Studio.
2. Select `x64` (`Debug` or `Release`).
3. Build the project.

No external libraries or package managers are required — only standard Windows SDK headers (`<windows.h>`).

## Disclaimer

This code is strictly for learning C++, Windows memory APIs, and the internals of cryptographic algorithms. It is incomplete, not constant-time, not audited, and not meant for protecting real data.
