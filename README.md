# X-GeeX

**X-GeeX** is a project to adapt the classic GeeXboX multimedia Linux distribution for the original Microsoft Xbox, initially targeting the 1.6/1.6B motherboard family.

X-GeeX is not a Windows Media Center port and does not replace the Xbox dashboard. The intended first release is a lightweight Linux media center that can be launched manually from the existing UnleashX Applications menu.

## Project deliverables

1. A dashboard-launched Xbox Linux application.
2. A separate Xbox-bootable disc image for testing.
3. A lightweight media-center interface and playback stack.
4. A later, non-destructive installer that preserves existing Xbox partitions and dashboard files.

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

## Intended user experience

- Boot the Xbox normally.
- Open Applications in the existing dashboard.
- Select **X-GeeX**.
- Launch Linux manually.
- Navigate the media center with the original Xbox controller, once native controller input is implemented and tested.
- Play local media and, if hardware and decoder testing succeeds, DVDs/VCDs and network media.

The DVD drive is expected to be accessed through Linux IDE/ATAPI support. DVD playback and commercial-disc compatibility are unverified. The PC GeeXboX hardware list's "Xbox GamePad" entry is not proof of direct controller support on the Xbox console.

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

Cromwell is primarily a replacement Xbox BIOS. Xromwell is a Cromwell-derived Xbox executable that can be launched like another XBE. The exact loader implementation must be inspected and tested before final selection. The project does not currently require flashing a BIOS.

See [Xbox dashboard install and test plan](docs/XBOX_DASHBOARD_INSTALL.md) and [boot-chain notes](docs/BOOT_CHAIN.md).

## Media-center design

The target is a lightweight, controller-operated media center inspired by the living-room experience of Windows XP Media Center, implemented with Linux software rather than porting Windows Media Center.

Planned features include local audio/video/photo browsing, MPEG playback, DVD/VCD investigation, network media, and optional later demos or source ports. Every feature must be checked against Xbox-specific drivers, memory limits, and CPU performance.

See [Media Center Edition design specification](docs/MEDIA_CENTER_EDITION.md).

## Native self-updating system

The first X-GeeX prototype is required to include a complete native-code updater that can update itself, drivers, applications, libraries, and kernel components. A small bootstrap helper and rollback path are included from the first prototype so updater self-replacement does not depend on a future updater.

See [Native self-updating updater design](docs/UPDATER_DESIGN.md) for the architecture, FTP update-host plan, package verification, safe installation, rollback, and hardware acceptance tests. The design is documented; the updater and Xbox-side download path have not yet been implemented or tested.

## Windows build environment

The connected build PC runs Windows. The installed MinGW GCC identifies its target as `x86_64-w64-mingw32`, so it is not a Linux i386 kernel compiler. The installed MinGW linker supports PE emulations rather than the ELF linker target required by the legacy Xbox bootloader build. WSL is not part of this project plan.

A compatible Windows-hosted cross-toolchain or another verified Windows-native build route is still needed before compiling the kernel and XBE loader.

## Repository contents

This repository contains project documentation and build scripts. The original GeeXboX ISO, Xbox patch archive, and generated build artifacts remain local inputs. Do not publish the original ISO or a derivative containing bundled GeeXboX files until redistribution permissions are confirmed.

## Current status

- [Build status](docs/BUILD_STATUS.md)
- [Xbox boot-chain notes](docs/BOOT_CHAIN.md)
- [Xbox dashboard installation/test plan](docs/XBOX_DASHBOARD_INSTALL.md)
- [Media Center Edition design](docs/MEDIA_CENTER_EDITION.md)
- [Native self-updating updater design](docs/UPDATER_DESIGN.md)

No ISO has been regenerated, no XBE has been built, and no files have been installed on the Xbox yet.
