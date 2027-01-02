# Build status

## Current release state

**Development work only. No bootable X-GeeX prototype or Final Build 1.0 exists yet.** The first eventual prototype must include the usable native self-updater, updater bootstrap, and rollback path.

## Confirmed local inputs

| File | Observed size | SHA-256 |
|---|---:|---|
| `geexbox-1.0-en.i386.iso` | 7,112,704 bytes | `9af76ae1bdf5f959143039d6d8e332505d9b2af223b0307436491d4c98291b7c` |
| `linux-2.6.16-xbox.patch.gz` | 114,525 bytes | `c8c3bd4b506f2c5a534d43efa6121e701aa5268a63ce4f35855c7a00b4d4f5f7` |

## Kernel source and Xbox patch

- The GeeXboX ISO kernel is Linux 2.6.16.17, identified from its embedded build string.
- Kernel binary size: 2,263,944 bytes.
- Kernel binary SHA-256: `14dadc40ef290e05ca519d3d554fc88e17a0453e90a6fc268eec1d028caebaf1`.
- The Xbox patch was applied to a separate copy of the exact 2.6.16.17 source tree.
- Result: **PASS — 63 files, 80 hunks, 16,284 lines added, 125 removed, zero rejects.**
- This proves source patch application only. It does not prove the kernel compiles or boots.

## Kernel configuration audit

The saved `build/linux-2.6.16.17-xbox-test/kernel.config` contains:
- `CONFIG_X86_XBOX=y`
- `CONFIG_I2C_XBOX=y`
- `CONFIG_FB_XBOX=y`
- `CONFIG_XBOX_PARTITION=y`
- `CONFIG_EXPERIMENTAL=y`
- `CONFIG_LBD` unset

FATX source exists in `fs/fatx/`, and `fs/Makefile` includes it through `CONFIG_FATX_FS`. However:
- The saved config does not enable `CONFIG_FATX_FS`.
- `fs/Kconfig` gates it behind `EXPERIMENTAL && BROKEN && !LBD`.
- `BROKEN` is a hidden bool with no default; no Kconfig select references were found during the audit.
- The FATX option is explicitly labeled **DANGEROUS** and warns that the driver is fragile and may cause filesystem corruption.

Do not force-enable FATX or remove its Kconfig dependency without reviewing the implementation and validating read-only behavior. The initrd's E: mount is read-only, but that alone does not prove the legacy driver is safe. Historical Xbox Linux discussion also warns against writing to real disks and recommends read-only use:
- https://sourceforge.net/p/xbox-linux/mailman/message/8424512/
- https://sourceforge.net/p/xbox-linux/mailman/message/8424595/

## Claude-supplied boot files

The user-supplied `X-GeeX-parts.zip` is explicitly work-in-progress and untested:
- It contains an XBE and a 330,190-byte compressed ext2 initrd.
- XBE SHA-256: `d078bbdf66ecc90b85305fe102cc71346e30148e732c2af1b70b3a6204c2a2db`.
- Initrd SHA-256: `6f6e3cd4542fbc3d296f831d0f3006fd25aa8b196f79cac4e48a6fd1c0eca7fc`.
- It contains no Xbox-patched `vmlinuz`; the archive README explicitly says the kernel is missing.
- Its `/linuxrc` assumes E: is `/dev/hda50`, mounts it as FATX read-only, then searches for `GEEXBOX` under `E:\Apps\X-GeeX` or `E:\Applications\X-GeeX`.
- The E: device mapping remains unverified on the actual console. The initrd's FATX mount cannot work until a usable FATX driver is available in the kernel or loaded before the mount.

The supplied XBE has not been independently rebuilt or tested on hardware. Preserve the original archive and files.

## Native FTPiiU transport source

The repository now contains:
- `src/updater/transport.h`
- `src/updater/ftp_ftp_iiu.c`
- `tests/ftp_iiu_probe.c`
- `docs/FTPiiU_TRANSPORT.md`

Verified in this work session:
- Strict Windows-host compile passed with GCC: `-std=c99 -Wall -Wextra -Werror -pedantic`.
- Provider-registration self-test passed; ID is `ftp-iiu`, with non-null LIST and download callbacks.
- This is a host-side Windows test executable, **not** an Xbox Linux binary.
- Earlier live C-provider LIST and RETR tests against FTPiiU succeeded; a 300-byte test file matched its independent reference SHA-256: `61C0C708067D3383072F2C798811712BFF1FF587BD6957CEBDE585856672CE2F`.
- A fresh live transfer attempt during this review did not complete because the FTP endpoint did not respond. It is not counted as a new pass.

Remaining transport work: bounded connect timeouts, strict reply-line handling, PASV address policy, bounded LIST allocation, malformed-reply tests, interrupted-transfer tests, and target integration.

## Toolchain research

No compatible Windows-hosted i386 Linux kernel toolchain has been verified or installed. A bare-metal `i686-elf` compiler is not automatically suitable for a Linux kernel target. A valid route must provide:
- a compiler that runs on the Windows host;
- ELF output for the 32-bit Linux i386 ABI;
- matching binutils and build utilities;
- compatibility with Linux 2.6.16.17's legacy build system.

Claude reported GCC 4.8.5 running in a separate Linux workspace. Its exact location and reproducible build environment remain unknown. No WSL environment was installed or used.

## Bootloader and media center

- `xbeboot` HDD-loading mode remains the documented XBE-loader candidate.
- The GeeXboX kernel exceeds the loader's documented 1 MB embedded-kernel limit, so HDD-loading mode is required if that loader is used.
- Manual launch from UnleashX Applications remains the target. No dashboard replacement, BIOS flash, or startup modification is part of this plan.
- Controller input, Xbox video output, audio, IDE/ATAPI, DVD playback, and network media remain unverified on X-GeeX.

## Updater requirement

The first bootable prototype must include:
1. Native X-GeeX updater.
2. Native bootstrap helper for safe self-update.
3. Previous updater slot and rollback.
4. Versioned manifest, package size and SHA-256 verification, and signed release metadata.
5. Safe staging and separate boot-critical kernel/driver transaction.

The Wii U FTPiiU update directories exist. Host-side FTP transport has historical successful LIST/RETR evidence, but Xbox-to-Wii-U retrieval, manifest parsing, signature verification, package installation, self-update, rollback, and kernel update have not been tested on the Xbox.

## Not done yet

- No Xbox-target Linux kernel has been compiled.
- No reproducible XBE build from repository source has been completed.
- No X-GeeX ISO or complete HDD package has been generated.
- No bootable prototype exists.
- No updater, bootstrap helper, manifest verifier, or rollback implementation is complete.
- No Xbox-side FTP transfer or physical Xbox boot test has occurred.
- No files have been installed on the Xbox or uploaded to the Wii U by this work session.

## Security and distribution

Keep credentials, console network details, and signing private keys out of GitHub. Do not publish the original GeeXboX ISO or derivative bundles containing its userspace until redistribution permissions are confirmed. Keep the original ISO and patch inputs unchanged.

## Additional checks — 2027-01-01

### GitHub host CI

- Added `.github/workflows/transport-host.yml` to compile the FTPiiU transport on Windows using MSYS2 MinGW-w64.
- GitHub Actions run #1 completed successfully: workflow setup, strict C compile, provider-registration self-test, and executable artifact upload all passed.
- Run: https://github.com/burgessisaac995-max/X-GeeX/actions/runs/53258117360
- Artifact: `xgeex-ftp-iiu-host-probe`, 52,144 bytes, SHA-256 `821df83dd02b73f0b195f8d1a1a08676afcc90e1ba8d17cd2ba8bbbe418a9811`. The artifact expires 2027-01-09.
- This artifact is a Windows host-side probe, not an Xbox Linux executable or X-GeeX release.

### FATX static review

- The legacy FATX driver exposes write-capable file operations (`.write`, `.writev`, `.aio_write`), page-cache write operations, truncate/setattr, and directory mutation operations (create/unlink/mkdir/rmdir/rename).
- The initrd mounts E: read-only, which is necessary, but the driver is still explicitly marked DANGEROUS and fragile in Kconfig.
- FATX remains disabled in the saved kernel configuration. No attempt was made to bypass the hidden BROKEN dependency or enable all BROKEN kernel options.
- See [FATX read-only mount review](FATX_READONLY_REVIEW.md). No runtime FATX test or Xbox boot test has been performed.
