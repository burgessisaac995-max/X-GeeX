# Build status

## Confirmed local inputs

| File | Observed size | SHA-256 |
|---|---:|---|
| `geexbox-1.0-en.i386.iso` | 7,112,704 bytes | `9af76ae1bdf5f959143039d6d8e332505d9b2af223b0307436491d4c98291b7c` |
| `linux-2.6.16-xbox.patch.gz` | 114,525 bytes | `c8c3bd4b506f2c5a534d43efa6121e701aa5268a63ce4f35855c7a00b4d4f5f7` |

These hashes identify the files observed on the development computer. Re-run the preparation script to generate a fresh local manifest before relying on them.

## ISO inspection

The ISO contains:

- `GEEXBOX/boot/isolinux.bin`
- `GEEXBOX/boot/isolinux.cfg`
- `GEEXBOX/boot/vmlinuz`
- `GEEXBOX/boot/initrd.gz`
- `GEEXBOX/bin.tar.lzma`
- `GEEXBOX/etc/version` (reports `1.0`)

The ISOLINUX configuration loads `vmlinuz` and `initrd.gz` using PC-style boot parameters. The NFS PXE configuration is separate from the CD boot configuration.

## Xbox patch inspection

The compressed patch expands to a unified diff that introduces `CONFIG_X86_XBOX`, Xbox machine-specific code, Xbox SMBus/I2C support, Xbox partition support, and related driver/configuration changes. Its filename identifies Linux 2.6.16.

GeeXboX 1.0 release notes identify Linux 2.6.16.17. The patch must be tested against the exact source tree; no successful application or kernel build has been claimed yet.

## Environment notes

The connected Windows computer has Windows `tar.exe` and GCC available. WSL is not installed, and `xorriso`, `mkisofs`, `genisoimage`, and GNU `patch` were not found in the initial PATH check. The preparation script therefore only stages and inspects files; it does not pretend to build an ISO.

## Not done yet

- Kernel source has not been located in Downloads.
- Patch applicability has not been tested.
- No kernel or initramfs has been rebuilt.
- No Xbox bootloader/boot handoff has been implemented.
- No ISO has been modified or generated.
