# Boot-chain notes

## What the existing disc does

The supplied GeeXboX 1.0 i386 ISO is a PC live-CD layout. Its ISOLINUX configuration loads:

- `vmlinuz` — the Linux kernel
- `initrd.gz` — the initial RAM filesystem
- `root=/dev/ram0`, `init=linuxrc`, and `boot=cdrom` — startup parameters for the live system

The extracted kernel binary contains this exact build string:

```
2.6.16.17 (aurel@homer) #1 Wed Jun 21 22:11:36 CEST 2006
```

This confirms the kernel version from the actual ISO payload. The ISO does not contain the matching kernel source tree; it contains the compiled `vmlinuz` binary and initramfs.

## What the Xbox patch changes

The supplied `linux-2.6.16-xbox.patch.gz` is a source-code patch for the Linux 2.6.16 series. It adds Xbox platform support to the kernel tree. It does not turn an ordinary PC ISO into an Xbox-bootable disc on its own, and it cannot be applied directly to the compiled `vmlinuz` binary.

## Exact source requirement

The first source target to test is Linux 2.6.16.17, matching the version embedded in the ISO kernel. Obtain that source revision, apply the Xbox patch in a separate working copy, and record every clean hunk, offset, fuzz application, or rejection. Do not silently accept rejected hunks or assume a patch for the 2.6.16 base is automatically identical to a patch for 2.6.16.17.

## Xbox boot options: Cromwell, Xromwell, and XBE loaders

These names are related but should not be treated as interchangeable:

- **Cromwell** is an open-source replacement BIOS for the original Xbox. Flashing a BIOS is not required for the initial X-GeeX dashboard-launch experiment.
- **Xromwell** is a Cromwell-derived Xbox executable (XBE) that can be launched from a dashboard, provided the console's existing softmod or BIOS permits the unsigned executable to run.
- **xbeboot** is a separate Xbox Linux XBE bootloader project designed to load a Linux kernel and optional initrd using a configuration file.

The project must inspect the actual source and build requirements of the chosen loader before deciding whether to use Xromwell, xbeboot, or a carefully maintained integration. Do not assume that a BIOS replacement and an XBE launcher have identical initialization behavior.

Upstream references:
- Cromwell/Xromwell: https://github.com/XboxDev/cromwell
- Xbox Linux XBE bootloader: https://github.com/xbox-linux/xbeboot

## Xbox boot handoff

The existing ISOLINUX PC BIOS boot path is not an original Xbox boot path. Before an image can boot on an original Xbox, X-GeeX needs a verified Xbox-compatible boot handoff and a kernel/initramfs arrangement that matches it.

The Xbox DVD drive is an IDE/ATAPI device. Linux should discover and identify it through the kernel's IDE/ATAPI device probing. A BIOS ROM dump or reverse-search is not required as the ordinary mechanism for detecting the DVD drive. Any firmware-specific quirk should be documented separately if testing demonstrates that one exists.

The bootloader's job is to load and hand off to the kernel. The Linux kernel and userspace are responsible for normal device enumeration and media access after boot.

## Safe development sequence

1. Keep the original ISO unchanged and work only in the generated staging directory.
2. Obtain the exact Linux 2.6.16.17 source tree.
3. Test the Xbox patch against that tree and inspect all hunks.
4. Reproduce the stock GeeXboX kernel configuration as closely as possible.
5. Build and validate the Xbox-targeted kernel and required modules.
6. Implement and test the Xbox boot handoff independently.
7. Boot to a minimal initramfs before integrating the full media-center userspace.
8. Validate controller input, IDE/ATAPI, video, audio, Ethernet, and storage independently.
9. Integrate userspace and test progressively before producing a release image.
