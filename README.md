# X-GeeX

**X-GeeX** is a project to adapt the classic GeeXboX 1.0 multimedia live system for the original Microsoft Xbox.

The first milestone is a reproducible, inspectable build pipeline. It keeps the original ISO and Xbox kernel patch as local inputs, stages the ISO contents, and prepares the kernel patch for a controlled source build.

## Located inputs

The working computer currently has:

- `geexbox-1.0-en.i386.iso` — the 7.1 MB GeeXboX 1.0 i386 live-CD image.
- `linux-2.6.16-xbox.patch.gz` — the Xbox Linux kernel patch.

The patch adds Xbox-specific i386 platform support. It is a **kernel source patch**, not a binary patch for the finished ISO. I extracted `GEEXBOX/boot/vmlinuz` and confirmed its embedded build string is `2.6.16.17 (aurel@homer) #1 Wed Jun 21 22:11:36 CEST 2006`. The ISO does not include the matching kernel source tree, so the Xbox patch must be tested against a separate Linux 2.6.16.17 source checkout before building.

## Current findings

- The ISO uses an ISOLINUX boot layout with `GEEXBOX/boot/vmlinuz` and `GEEXBOX/boot/initrd.gz`.
- Its boot configuration uses PC BIOS/ISOLINUX entries. That boot chain is not, by itself, an original-Xbox boot chain.
- The GitHub repository started with only this README.
- The local inputs are not committed to this repository. The ISO and compressed patch stay on the build computer.

## Prepare the local workspace

On Windows PowerShell, from the repository root:

```powershell
.\scripts\prepare-workspace.ps1
```

By default, the script reads the two inputs from `$HOME\Downloads`, copies them into the ignored `build\inputs` folder, extracts the ISO into `build\iso-root`, and decompresses the patch into `build\patches`. It does not modify the originals or attempt an unverified kernel build.

## Next engineering milestones

1. Verify the patch against the exact GeeXboX Linux source revision (2.6.16.17).
2. Reproduce the GeeXboX initramfs and kernel build configuration.
3. Build and validate an Xbox-targeted kernel and required modules.
4. Design the Xbox boot handoff and adapt the initramfs/system startup for Xbox hardware.
5. Rebuild an image and test it in an emulator or on suitable hardware only after the boot path is understood.

See [the boot-chain notes](docs/BOOT_CHAIN.md) and [build status](docs/BUILD_STATUS.md).

## Redistribution

Do not commit the original ISO, proprietary firmware, BIOS files, game data, or other material unless its license explicitly permits redistribution. Keep build inputs and generated images out of Git history.
