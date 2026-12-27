# Build status

## Confirmed local inputs

| File | Observed size | SHA-256 |
|---|---:|---|
| `geexbox-1.0-en.i386.iso` | 7,112,704 bytes | `9af76ae1bdf5f959143039d6d8e332505d9b2af223b0307436491d4c98291b7c` |
| `linux-2.6.16-xbox.patch.gz` | 114,525 bytes | `c8c3bd4b506f2c5a534d43efa6121e701aa5268a63ce4f35855c7a00b4d4f5f7` |

## Exact kernel identified inside the ISO

Extracted `GEEXBOX/boot/vmlinuz` from the ISO and scanned the binary's embedded version string:

```
2.6.16.17 (aurel@homer) #1 Wed Jun 21 22:11:36 CEST 2006
```

Kernel binary size: 2,263,944 bytes.
Kernel binary SHA-256: `14dadc40ef290e05ca519d3d554fc88e17a0453e90a6fc268eec1d028caebaf1`.

## Source and patch verification

- Linux source archive: `linux-2.6.16.17-source.tar.gz`.
- The source Makefile identifies version 2.6.16.17.
- The Xbox patch was applied to a separate copy of that exact source tree using the local Node.js unified-diff applier.
- Result: **PASS — 63 files, 80 hunks, 16,284 lines added, 125 removed, zero rejects**.
- Xbox-specific files and configuration are present, including `CONFIG_X86_XBOX=y`, `CONFIG_I2C_XBOX=y`, `CONFIG_FB_XBOX=y`, and `CONFIG_XBOX_PARTITION=y`.
- The pristine source tree remains separate from the patched test tree.

This proves source-level patch application only. It does not prove that the kernel compiles or boots.

## Bootloader research

- The Xbox Linux `xbeboot` project provides an XBE that loads standard i386 bzImage kernels and optional initrd files.
- Its documented embedded mode has a 1 MB kernel limit; HDD mode reads the kernel and initrd as separate files.
- Cromwell is primarily a replacement BIOS. Xromwell is a Cromwell-derived XBE that can be launched from a dashboard. These are related but distinct boot paths.
- The current GeeXboX kernel is 2,263,944 bytes, so the documented embedded mode is unsuitable.
- The HDD-loading XBE approach remains a candidate, pending source inspection, build, and console testing.

The intended UnleashX application location is `E:\Apps\X-GeeX\`. Launch must remain manual from Applications; normal dashboard startup must remain unchanged.

## New design findings

- GeeXboX's PC hardware list mentions an Xbox GamePad, but this does not prove that the PC joystick driver supports direct input from the original Xbox controller ports on the console. X-GeeX needs a verified Xbox-native input path.
- The Xbox DVD drive is an IDE/ATAPI device. Linux should discover it through IDE/ATAPI enumeration; BIOS-ROM dumping or reverse-searching should not be a prerequisite for ordinary drive detection.
- DVD/VCD playback is a design target, not a verified feature. Drive access, disc formats, decoder performance, navigation, and commercial-disc compatibility must be tested separately.
- The historical GeeXboX Wii port was unofficial and experimental. It is evidence of a community adaptation, not proof of complete Wii support or direct Xbox compatibility.
- Sony's official Linux for PlayStation 2 kit is useful historical reference material, but its MIPS-based hardware, kernel, and drivers are not directly reusable on the x86 Xbox.

## Windows build environment

The connected build computer is Windows. The installed GCC reports target `x86_64-w64-mingw32`; it is a Windows-targeting compiler, not the required Linux i386 kernel compiler. WSL is not installed and is not part of this project plan. The available `mingw32-make` alone does not make this compiler suitable for building a Linux kernel.

## Not done yet

- No compatible i386 Linux cross-compiler/build chain has been established.
- No Xbox kernel has been compiled.
- No XBE bootloader has been built.
- The GeeXboX initrd startup path and kernel arguments have not yet been adapted/verified for Xbox HDD loading.
- No Xbox ISO has been regenerated.
- No ISO or application files have been uploaded to the Xbox.
- No hardware boot test has been performed.
- Controller support and DVD playback have not been tested under X-GeeX.

## Safety and distribution

The original ISO and patch inputs remain unchanged. The duplicate test ISO remains unchanged. Keep credentials and console network details out of GitHub. Do not replace dashboard/startup files or flash the console as part of this test. Do not publish the original GeeXboX ISO or a derivative containing its bundled files until redistribution permissions are confirmed.
