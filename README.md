# X-GeeX

**X-GeeX** is a project to adapt the classic GeeXboX multimedia Linux distribution for the original Microsoft Xbox, initially targeting the 1.6/1.6B motherboard family.

X-GeeX is not a Windows Media Center port and does not replace the Xbox dashboard. The intended experience is a lightweight Linux media center launched manually from the existing UnleashX Applications menu.

## Project deliverables

1. A dashboard-launched Xbox Linux application.
2. A separate Xbox-bootable disc image for testing.
3. A lightweight, controller-operated media-center interface and playback stack.
4. A native self-updating system with a bootstrap helper and rollback, included in the first bootable prototype.
5. A later, non-destructive installer that preserves existing Xbox partitions and dashboard files.

## Current status

**X-GeeX is still in development. No bootable prototype or Final Build 1.0 exists.**

The Linux 2.6.16.17 source tree has received the Xbox patch cleanly (63 files, 80 hunks, zero rejects). This verifies patch application only; no Xbox kernel has been compiled yet.

The repository now includes a native C FTPiiU transport provider and a host-side probe. The provider compiles on New_Dell with strict GCC warnings enabled, and its provider-registration self-test passes. This is a Windows-host test, not an Xbox Linux build. Earlier live FTPiiU LIST/RETR tests succeeded, but a fresh connection attempt did not complete because the FTP endpoint did not respond.

See [Build status](docs/BUILD_STATUS.md) for the exact verified state and remaining blockers.

## Xbox dashboard launch approach

The target UnleashX application folder is:

```
E:\Apps\X-GeeX\
  default.xbe
  linuxboot.cfg
  vmlinuz
  initrd.gz
```

The HDD-loading XBE approach remains a candidate. The existing GeeXboX kernel is larger than the documented 1 MB embedded-kernel limit of the upstream xbeboot loader, so HDD-loading mode is required if that loader is selected.

The user-supplied Claude archive contains an untested XBE and initrd but no kernel. Its XBE has not been independently rebuilt or tested on the console. The assumed E: device mapping must be verified before relying on its startup script.

Cromwell is primarily a replacement Xbox BIOS. Xromwell is a Cromwell-derived Xbox executable. The project does not require flashing a BIOS; manual dashboard launch remains the target.

## Kernel and FATX support

The patched kernel tree contains Xbox CPU, I²C, framebuffer, and partition support. The FATX filesystem implementation is also present, but the saved kernel configuration does not enable it. Its Kconfig option is gated by a hidden BROKEN symbol and explicitly warns that the driver is fragile and may cause filesystem corruption. Do not force-enable it without reviewing the driver and validating read-only behavior.

## Media-center design

Planned features include local audio/video/photo browsing, MPEG playback, DVD/VCD investigation, network media, and optional later demos or source ports. Every feature must be checked against Xbox-specific drivers, memory limits, and CPU performance.

DVD/VCD playback and native Xbox controller input remain unverified.

See [Media Center Edition design specification](docs/MEDIA_CENTER_EDITION.md).

## Native self-updating system

The first X-GeeX prototype must include a complete native-code updater that can update itself, drivers, applications, libraries, and kernel components. A small bootstrap helper and rollback path are required from the first image.

The FTPiiU transport is an initial read-only update source. The transport layer is implemented and host-compiled; the manifest parser, package verifier, installer, self-update bootstrap, rollback, and Xbox-side transfer are not yet complete.

See [Native self-updating updater design](docs/UPDATER_DESIGN.md) and [FTPiiU transport status](docs/FTPiiU_TRANSPORT.md).

## Build environment

New_Dell is a Windows build machine. Its existing MinGW compiler targets Windows and cannot build the Linux i386 kernel. No suitable Windows-hosted Linux i386 toolchain has yet been verified. Claude reported a separate Linux workspace with GCC 4.8.5, but that environment has not yet been reconciled with the current source tree.

No WSL environment is part of this project plan.

## Repository contents

The repository contains project documentation, the native FTPiiU transport source, and its host-side test probe. Original GeeXboX ISO inputs, Xbox patch archives, and generated build artifacts remain local. Do not publish the original ISO or derivative bundles containing GeeXboX userspace until redistribution permissions are confirmed.

## Release discipline

Development commits and test artifacts are not final releases. Only a complete build that includes the required updater and passes the physical Xbox acceptance tests may be labeled **Final Build 1.0**.
