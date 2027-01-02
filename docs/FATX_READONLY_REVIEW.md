# FATX read-only mount review

## Scope

This is a static source/configuration review of the patched Linux 2.6.16.17 Xbox kernel tree in the X-GeeX workspace. It is not a runtime safety certification, a filesystem repair guide, or proof that FATX mounts correctly on an Xbox.

## Configuration gate

- `fs/Kconfig` defines `FATX_FS` at lines 683 onward.
- The option is explicitly labeled `FATX fs support (DANGEROUS)`.
- Its dependencies are `EXPERIMENTAL && BROKEN && !LBD`.
- `init/Kconfig` defines `BROKEN` as a hidden boolean with no default. No `select BROKEN` references were found in the patched Kconfig files during this review.
- `fs/Makefile` includes `fatx/` through `CONFIG_FATX_FS`.
- The saved `kernel.config` enables `EXPERIMENTAL`, leaves `LBD` unset, but does not enable `BROKEN` or `FATX_FS`.

Therefore the current saved configuration does not build the FATX filesystem. Do not globally enable every `BROKEN` option just to expose FATX. A targeted Xbox-only Kconfig adjustment is a possible future engineering change, but should not be made until the filesystem implementation has been reviewed and a read-only test strategy is ready.

## Write-capable operations exist

The FATX source is not read-only by design:
- `fs/fatx/file.c` exposes `.write`, `.writev`, and `.aio_write` file operations.
- The same file contains truncate and setattr handlers.
- `fs/fatx/inode.c` wires `.writepage`, `.prepare_write`, and `.commit_write` into address-space operations.
- `fs/fatx/namei.c` registers create, unlink, mkdir, rmdir, and rename operations.

X-GeeX's initrd currently mounts the Xbox E: volume read-only. That is necessary to prevent normal VFS write operations through this mount, but it does not prove that the legacy driver is free of read-path bugs or corruption risks.

## Risk statement

The Kconfig help explicitly warns that the driver is fragile and may cause filesystem corruption. Historical Xbox Linux discussions also caution against writing to real disks and recommend read-only access:
- https://sourceforge.net/p/xbox-linux/mailman/message/8424512/
- https://sourceforge.net/p/xbox-linux/mailman/message/8424595/

Do not use a writable mount for X-GeeX's initial boot path. Do not test on the only copy of a user's Xbox disk data. No FATX runtime test or physical Xbox mount test has been performed in this session.

## Required next checks

1. Review FATX mount, inode, directory, cache, and error paths in the actual patched source.
2. Confirm the exact E: partition mapping from trusted Xbox-specific evidence; `/dev/hda50` remains an assumption from the supplied initrd.
3. Validate FATX reads against a separate disk-image copy using a read-only block device and compare file contents/hashes with an independent FATX parser.
4. Only then decide whether to expose `FATX_FS` for the Xbox target and set it built-in for early initrd mounting.
5. Keep the initrd mount explicitly read-only and test that attempted writes are rejected without changing the image.

## Current decision

**FATX remains disabled in the saved kernel configuration.** The driver exists, but the Kconfig gate and corruption warning are real blockers. No kernel source or configuration files were modified during this review.
