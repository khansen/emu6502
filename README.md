# Windows NES emulator prototype

Open `emu.bpr` from the original Borland C++Builder 3 projects directory.
The project uses Turbo Assembler for the 32-bit x86 code in `6502.asm`.
`emu6502.cpp` loads mapper 0 images, calls the CPU once per scanline
and drives a Windows timer and log window. No ROMs are included.

## Related versions

The [DOS NES emulator](https://github.com/khansen/nes-emulator)
uses `nes.asm` and `6502.inc`. Its 256 dispatch entries have the same
handler names as this Windows core, but the execution loops, memory
access routines and host interfaces differ. The Windows core exports
`Exec6502` and `DoNMI6502` to the C++ forms.

The `variants/cpp/` project came from `bak.zip` and uses a C++ CPU
implementation. `variants/standalone/emu6502.cpp` preserves another
C++ implementation recovered from `emu6502.bak`. That source is a
fragment without its own matching form and header.

The [original import](https://github.com/khansen/emu6502/tree/45c23d170a755ab1c6a9e85b270e97556529aacf)
keeps the project, sources, binary forms and resource file byte for byte.
The Windows project uses Borland C++Builder 3 and the VCL. Adjust the
local toolchain paths in the project file before building. Compiled
programs, routine IDE backups and external libraries are omitted.

## Portable tests

Use Make, Python 3 and a C++17 compiler on macOS or Linux.

```sh
make test
make sanitize
```

The tests check the project dependencies, binary form headers and event
handlers. They compile selected methods from the project sources with
test substitutes for platform APIs. The sanitizer build runs the same
tests with AddressSanitizer and UndefinedBehaviorSanitizer.

Synthetic inputs exercise single-bank mirroring, two-bank loading,
trainer offsets, CHR RAM, reset vectors and incomplete reads. CPU call
counters check the frame schedule and NMI timing. The suite checks
assembly tables and the unused-opcode cleanup in source form. It does
not assemble or execute the x86 core or start the Windows application.
