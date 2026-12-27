# X-GeeX

**X-GeeX** is a project to adapt the classic GeeXboX 1.0 multimedia live system for the original Microsoft Xbox.

The project is being developed as two deliverables:

1. An Xbox-bootable ISO for disc-based testing.
2. A dashboard application that launches Linux on demand from the existing softmodded Xbox. It must not replace the normal dashboard or run automatically at power-on.

## Verified inputs and source patch

The local GeeXboX 1.0 ISO contains Linux kernel **2.6.16.17**, confirmed from the extracted kernel's embedded build string:

```
2.6.16.17 (aurel@homer) #1 Wed Jun 21 22:11:36 CEST 2006
```

The supplied Xbox Linux patch has been applied successfully to a separate copy of the exact 2.6.16.17 source tree:

- 63 files patched
- 80 hunks applied
- 16,284 lines added and 125 removed
- zero rejected hunks

This confirms patch application, not a successful kernel build. No Xbox kernel has been compiled yet.

## Xbox dashboard launch approach

The target UnleashX application folder is:

```
E:\Apps\X-GeeX\
  default.xbe
  linuxboot.cfg
  vmlinuz
  initrd.gz
```

The XBE Linux bootloader will be built in hard-drive loading mode, so the kernel and initrd remain separate files beside the XBE. The upstream loader documents a 1 MB limit for its embedded-kernel mode; the HDD mode loads files from the XBE directory. The existing GeeXboX kernel is 2,263,944 bytes, so embedded mode is not suitable.

The intended experience is: boot the Xbox normally, open Applications, select **X-GeeX**, and launch Linux manually. The normal dashboard startup remains unchanged.

See [Xbox dashboard install and test plan](docs/XBOX_DASHBOARD_INSTALL.md).

## Windows build environment

The connected build PC runs Windows. The installed MinGW GCC identifies its target as `x86_64-w64-mingw32`, so it is not a Linux i386 kernel compiler. The installed MinGW linker supports PE emulations rather than the ELF linker target required by the legacy Xbox bootloader build. WSL is not part of this project plan.

A compatible Windows-hosted cross-toolchain or another verified Windows-native build route is still needed before compiling the kernel and XBE loader.

## Repository contents

This repository contains project documentation and build scripts. The original GeeXboX ISO, Xbox patch archive, and generated build artifacts remain local inputs. Do not publish the original ISO or a derivative containing bundled GeeXboX files until redistribution permissions are confirmed.

## Current status

- [Build status](docs/BUILD_STATUS.md)
- [Xbox boot-chain notes](docs/BOOT_CHAIN.md)
- [Xbox dashboard installation/test plan](docs/XBOX_DASHBOARD_INSTALL.md)

No ISO has been regenerated, no XBE has been built, and no files have been installed on the Xbox yet.
