
# X-GeeX FTPiiU Update Source

## Purpose

The FTPiiU provider is the first transport plugin for the native X-GeeX Update Application. It lets the Xbox connect directly to the Wii U FTPiiU service, inspect the stable update directory, read a manifest, and retrieve packages.

Transport remains separate from update policy and installation:
- Transport provider: connects, lists, and downloads bytes.
- Manifest/version layer: parses release metadata and compares versions.
- Verifier: checks package size, SHA-256, and release signature.
- Installer: stages files, switches updater versions through the bootstrap helper, and rolls back on failure.

## FTPiiU configuration

- Host and port: configurable; the prior LAN test endpoint was 10.0.0.70:21.
- Login: anonymous FTP (USER anonymous / PASS anonymous@).
- Mode: passive FTP using PASV.
- Stable update root: /xgeex-updates/stable.
- Upload staging root: /xgeex-updates/incoming.
- Archive root: /xgeex-updates/archive.

The Xbox client is read-only: FTP LIST and RETR only. A separate New_Dell publisher stages prepared artifacts into incoming. Promotion into stable remains a deliberate, reviewed operation.

## Files

- src/updater/transport.h — shared provider API and error codes.
- src/updater/ftp_ftp_iiu.c — native C passive-FTP implementation with Windows socket compatibility for host-side tests.
- tests/ftp_iiu_probe.c — host-side protocol probe and provider-registration self-test.

## Verified work

- The C source now exposes a provider registration object (ID `ftp-iiu`) through `xgeex_ftp_iiu_provider()`.
- The provider name function is declared in the public header.
- Strict Windows-host compilation passed with GCC using `-std=c99 -Wall -Wextra -Werror -pedantic`.
- The provider-registration self-test passed and confirmed non-null list/download callbacks.
- Earlier live FTPiiU testing from New_Dell successfully exercised native C LIST and RETR; the retrieved 300-byte test file matched the independent reference byte-for-byte (SHA-256 `61C0C708067D3383072F2C798811712BFF1FF587BD6957CEBDE585856672CE2F`).
- A fresh live RETR attempt during the current review did not complete because the FTP endpoint did not respond. This is not counted as a new pass.

## Limits and follow-up

- The Windows executable is only a host-side protocol test. It is not an Xbox Linux binary.
- No Xbox-target compile, Xbox-side FTP transfer, manifest parser, signature verifier, package installer, bootstrap helper, or rollback implementation has been completed by this transport work.
- The provider has not yet received a full security review. Follow-up items include bounded connect timeouts, strict reply-line handling, PASV address policy, bounded LIST allocation, and failure-path tests.
- FTP is unencrypted. Do not put secrets or signing keys into manifests or logs.
- No update files have been uploaded to or changed on the Wii U by this implementation.

## Next acceptance steps

1. Re-run LIST and RETR when the FTPiiU host is online.
2. Add deterministic tests for malformed replies, timeout behavior, path traversal, size limits, and interrupted downloads.
3. Integrate the provider with the manifest/version layer and SHA-256/signature verifier.
4. Build for the X-GeeX Linux userspace ABI and verify on the original Xbox.
