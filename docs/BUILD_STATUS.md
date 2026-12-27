# Build status

## Confirmed local inputs

| File | Observed size | SHA-256 |
|---|---:|---|
| `geexbox-1.0-en.i386.iso` | 7,112,704 bytes | `9af76ae1bdf5f959143039d6d8e332505d9b2af223b0307436491d4c98291b7c` |
| `linux-2.6.16-xbox.patch.gz` | 114,525 bytes | `c8c3bd4b506f2c5a534d43efa6121e701aa5268a63ce4f35855c7a00b4d4f5f7` |

## Exact kernel identified inside the ISO

Extracted `GEEXBOOX/boot/vmlinuz` from the ISO and scanned the binary's embedded version string. The actual result is:

```
2.6.16.17 (aurel@homer) #1 Wed Jun 21 22:11:36 CEST 2006
```

Kernel binary size: 2,263,944 bytes.
Kernel binary SHA-256: `14dadc40ef290e05ca519d3b554fc88e17a0453e90a6fc268eec1d028caebaf1`.

This is direct evidence from the kernel binary, not just a release-note inference. GeeXboX 1.0's published changelog independently lists Linux 2.6.16.17.

## ISO layout

The ISO contains:

- `GEEXBOX/boot/isolinux.bin`
- `GEEXBOX/boot/isolinux.cfg`
- `GEEXBOX/boot/vmlinuz`
- `GEEXBOX/boot/initrd.gz`
- `GEEXBOX/bin.tar.lzma`
- `GEEXBOX/etc/version` (reports `1.0`)

The ISOLINUX configuration loads `vmlinuz` and `initrd.gz` using PC-style boot parameters. No standalone Linux kernel source tree is present in the ISO.

## Xbox patch inspection

The compressed patch expands to a unified diff that introduces `CONFIG_X86_XBOX`, Xbox machine-specific code, Xbox SMBus/I2C support, Xbox partition support, and related driver/configuration changes.

The patch's name is `linux-2.6.16-xbox.patch.gz`; SourceForge lists this exact patch in the Xbox Linux project's Linux 2.6 folder, dated 2006-03-28. That is the 2.6.16 base series, whereas the ISO's compiled kernel identifies itself as 2.6.16.17. The patch may apply with context adjustments, but this has not yet been proven.

**Important:** the ISO contains a compiled kernel binary, not the C source tree. A unified-diff kernel patch cannot be applied to `vmlinuz`. The next step is to obtain the exact 2.6.16.17 source tree, test the Xbox patch against it, and review any rejected hunks before building.

## Environment notes

The connected Windows computer has Windows `tar.exe` and GCC available. WSL is not installed, and `xorriso`, `mkisofs`, `genisoimage`, and GNU `patch` were not found in the initial PATH check. The local preparation script stages the ISO and patch without modifying originals.

## Not done yet

- Exact 2.6.16.17 source tree not yet staged.
- Xbox patch applicability to 2.6.16.17 not yet tested.
- No kernel or initramfs has been rebuilt.
- No Xbox bootloader/boot handoff has been implemented.
- No ISO has been modified or generated.
