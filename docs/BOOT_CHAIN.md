# Boot-chain notes

## What the existing disc does

The supplied GeeXboX 1.0 i386 ISO is a PC live-CD layout. Its ISOLINUX configuration loads:

- `vmlinuz` — the Linux kernel
- `initrd.gz` — the initial RAM filesystem
- `root=/dev/ram0`, `init=linuxrc`, and `boot=cdrom` — startup parameters for the live system

This is useful as a reference for the original multimedia userspace, but ISOLINUX's PC BIOS boot path is not an original Xbox boot path.

## What the Xbox patch changes

The supplied `linux-2.6.16-xbox.patch.gz` is intended to patch Linux kernel source. It adds Xbox platform support to the kernel tree. It does not turn an ordinary PC ISO into an Xbox-bootable disc on its own.

## Required design work

Before an image can boot on an original Xbox, X-GeeX needs a verified Xbox-compatible boot handoff and a kernel/initramfs arrangement that matches it. The build must also preserve the GeeXboX userspace assumptions while adapting hardware initialization, storage, video, audio, input, and startup services to the Xbox.

Do not replace `vmlinuz` with an arbitrary kernel or assume the original initramfs will work unchanged. Validate the kernel configuration, module set, initramfs contents, command line, and bootloader contract together.

## Safe development sequence

1. Keep the original ISO unchanged and work only in the generated staging directory.
2. Identify the exact kernel source revision and test the patch with a dry run.
3. Reproduce the stock boot in a PC emulator as a baseline.
4. Build the Xbox-targeted kernel and inspect its configuration and modules.
5. Implement and test the Xbox boot handoff independently.
6. Integrate the userspace and test progressively before producing a release image.
