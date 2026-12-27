# X-GeeX Media Center Edition — design specification

## Project definition

X-GeeX is a GeeXboX-derived Linux media-center port for the original Microsoft Xbox, initially targeting the 1.6/1.6B motherboard family.

It is not a Windows Media Center port, a Windows compatibility layer, or a replacement Xbox dashboard. It is a Linux operating system and media-center application launched manually from the existing dashboard.

## Design principles

- Preserve the existing Xbox dashboard and normal startup behavior.
- Use the original Xbox controller as the primary navigation device when native Xbox input support is verified.
- Keep the system lightweight for the Xbox's 733 MHz x86 CPU and 64 MB shared memory.
- Reuse GeeXboX userspace components where their dependencies and licenses permit.
- Replace PC-specific boot, kernel, graphics, audio, input, storage, and hardware-detection assumptions with Xbox-specific implementations.
- Build and test incrementally; a feature is not considered supported until it has been tested on hardware or a clearly identified emulator.
- Keep optional ports and demos separate from the base media-center system.

## Planned media features

### Initial playback targets

- Local audio and music-library browsing.
- Local video playback, beginning with formats supported by the selected lightweight playback engine.
- MPEG-1 and MPEG-2 playback, subject to decoder performance testing.
- DVD and VCD reading/playback, subject to IDE/ATAPI, filesystem, decoder, and disc compatibility testing.
- Photo browsing and slideshows.
- Basic network media access, subject to Ethernet and network-filesystem testing.

The existence of a PC GeeXboX feature does not prove that it works on Xbox. Each feature depends on Xbox-compatible drivers, libraries, and available memory/CPU performance.

### Controller and remote input

The original Xbox controller is the intended primary control device. The GeeXboX PC hardware list mentions an Xbox GamePad, but that entry alone does not prove support for direct controller input on the Xbox console itself.

The Xbox kernel/input stack must expose the console's controller ports, and the media-center UI must map buttons and analog controls to navigation and playback actions. A DVD remote is optional, not a requirement for the intended user experience.

### DVD playback architecture

The Xbox DVD drive is an IDE/ATAPI device. The intended design is for Linux to detect and communicate with the drive through its IDE/ATAPI stack, then expose supported discs to the playback application.

Do not make DVD drive recognition depend on dumping or reverse-searching a BIOS ROM. Drive discovery should use the kernel's device enumeration and ATAPI identification. Commercial DVD copy-protection support is a separate legal and technical question and must not be assumed.

## Boot and installation model

The initial target is a manually launched UnleashX application, installed under:

```
E:\Apps\X-GeeX\
  default.xbe
  linuxboot.cfg
  vmlinuz
  initrd.gz
```

The XBE is a Linux boot launcher. Xromwell is an XBE-form Cromwell-derived loader; Cromwell itself is primarily a replacement BIOS. The exact loader implementation and its compatibility with the patched kernel must be verified before selecting it as the release boot path.

The first milestone is a kernel boot test, not a full installer. The first installer must not repartition or format the Xbox drive. It must preserve existing partitions and dashboard files, and installation must be reversible.

A bootable Xbox disc image is a separate deliverable from the dashboard application. The existing GeeXboX PC ISO uses a PC ISOLINUX boot path and is not already an Xbox-bootable ISO.

## Optional ports and demonstrations

These are later, optional experiments and are not part of the base system:

- LEGO Island source-port investigation, subject to source availability, licensing, and separate game-data requirements.
- Amiga-inspired graphics and multimedia demos, preferably recreated or ported as native Linux programs rather than assumed to run as Amiga binaries.
- Additional homebrew games and visual demonstrations.

The phrase "Mega Island" has been mentioned as a possible additional project; its exact title and source have not yet been identified. Do not bundle copyrighted game data or imply that a title is installable until its source, license, and data requirements are established.

## Build and validation milestones

1. Audit GeeXboX source, build scripts, package recipes, initramfs, and playback stack.
2. Establish a Windows-hosted i386 Linux cross-build toolchain without relying on WSL.
3. Build the Xbox-patched kernel and required modules.
4. Build or adapt an XBE Linux loader and validate the kernel handoff.
5. Boot to a minimal shell/initramfs on an original Xbox 1.6B.
6. Validate video output, controller input, IDE/HDD, DVD ATAPI, Ethernet, and audio independently.
7. Bring up the media-center interface and local media browsing.
8. Add playback features incrementally and benchmark them on the console.
9. Design a non-destructive installer only after the live/manual-launch path is stable.

## Known constraints

- The Xbox has a 733 MHz 32-bit x86 CPU and 64 MB shared system/GPU memory.
- PC driver lists are not proof of Xbox hardware support.
- The GeeXboX Wii port was an unofficial, experimental port; its existence is evidence that the distribution could be adapted, not proof that the Wii and Xbox builds are interchangeable.
- PlayStation 2 Linux is useful historical reference material for console Linux packaging and development workflows, but it targets different hardware and a different CPU architecture. Its binaries and drivers are not directly reusable on Xbox.
- Modern web browsing, modern streaming services, and full desktop environments are not initial targets.

## Current status

This document describes the intended design. It does not indicate that the kernel, XBE, ISO, installer, DVD playback, or controller support has been built or tested.
