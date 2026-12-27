# X-GeeX Updater Design

## Requirement

The first X-GeeX prototype must ship with a usable, native-code updater that can update **itself** as well as the rest of X-GeeX. Self-update is a first-release requirement, not a later milestone or a placeholder.

The updater is intended to run on the original Xbox itself. The Windows PC may help prepare and transfer releases, but the Xbox updater must be able to contact the update host and perform an update without depending on a future PC-side updater.

## Native implementation

- Implement the updater and its small bootstrap helper as native 32-bit x86 Linux executables, preferably in C.
- Do not require Python, Node.js, a browser, or another scripting runtime on the Xbox.
- Keep the manifest parser and update client small to suit the Xbox's 64 MB shared-memory budget.
- Build the updater and helper for the actual X-GeeX userspace ABI and verify them on the console before calling them production-ready.

## First-prototype components

The first bootable prototype must include:

1. **X-GeeX Updater** — the full update client: discovers releases, checks versions, downloads packages, verifies them, stages updates, and reports results.
2. **Updater Bootstrap** — a small native helper/launcher that safely switches updater versions. It is included from the first image; it is not a future download.
3. **Recovery copy / previous updater slot** — preserves a known-good updater so a failed self-update can be rolled back.
4. **Update manifest support** — reads a simple, versioned manifest from the configured update host.

The bootstrap helper is deliberately small and changes less often than the main updater. The updater can replace its own active version by asking the helper to activate a verified replacement after the updater process exits. This avoids trying to overwrite a running executable and gives the system a recovery path.

## Update transport

The initial planned update host is the Wii U SD card served over the already available FTPiiU service. The update tree is:

```
/xgeex-updates/
  incoming/
  stable/
  archive/
```

The stable release manifest and packages will live under `stable/`. The Xbox updater will use FTP to list and retrieve files; FTPiiU is an FTP service, not an HTTP server.

**Transport verification still required:** directory listing has been tested, but a complete file download (FTP RETR) from the Wii U to the Xbox has not yet been verified. The updater must not be declared operational until the Xbox can retrieve a test manifest and package from that host. If FTPiiU cannot provide the needed download behavior, the transport must be revised before implementation is considered complete.

The update client should support a configurable host address and port, and should fail safely when the host is unavailable. No paid API or cloud service is required.

## Manifest and package verification

Use a compact, versioned, line-oriented manifest rather than requiring a large JSON parser. It should identify:

- manifest format version;
- X-GeeX release version and compatible platform / motherboard target;
- package name, version, size, and relative FTP path;
- SHA-256 digest for each package;
- package type and installation destination;
- required dependencies and minimum updater version;
- release signature.

SHA-256 detects corrupted or incomplete transfers. A public-key signature check should authenticate the manifest and package metadata; the trusted public key is built into the first prototype. The signing private key is kept off the Xbox and is never included in the repository's public release files.

The updater must reject malformed manifests, incompatible targets, unexpected file paths, size mismatches, digest mismatches, and invalid signatures. Package extraction must prevent path traversal and writes outside the intended staging or installation locations.

## Safe installation and self-update

1. Fetch and validate the manifest.
2. Compare available versions with installed versions.
3. Download selected packages to a staging area; never overwrite live files while downloading.
4. Verify package size, SHA-256 digest, and signature before installation.
5. Stage ordinary applications, libraries, and drivers for a controlled install.
6. For an updater self-update, place the new native updater in the inactive updater slot.
7. Ask the already-installed bootstrap helper to activate that slot only after the new updater has passed validation.
8. Keep the previous updater available until the replacement has launched successfully.
9. If activation or first launch fails, return to the previous known-good updater.

Kernel and boot-critical driver updates require a separate boot-safe transaction: keep the previous kernel/initrd and boot configuration, switch to the new set only after verification, and provide a rollback path. Do not replace the currently running kernel or active boot files in place.

The exact slot layout and filesystem operations must be validated against the Xbox filesystem and X-GeeX boot arrangement before implementation. Do not assume FATX or the selected Linux filesystem provides every atomic-rename behavior needed by the design.

## User experience and failure behavior

- The updater can check for releases and report what is available.
- Downloads may be staged in the background, but installation of boot-critical updates waits until the user chooses an appropriate safe point.
- Do not interrupt media playback to replace active components.
- Network loss, power loss, corrupt packages, or failed verification must leave the currently bootable system intact.
- Show clear states: checking, update available, downloading, verifying, staged, installing, succeeded, rolled back, and failed.
- Preserve a local log that does not contain FTP passwords or other secrets.

## Initial release acceptance tests

The updater is not complete until these tests pass on the original Xbox hardware:

- Read a manifest from the Wii U FTP update host.
- Detect a newer release and correctly report when no update is available.
- Download a test package and reject a deliberately corrupted copy.
- Update a non-critical application without damaging unrelated files.
- Update the updater itself, restart through the bootstrap helper, and confirm the new version is active.
- Demonstrate rollback to the previous updater after a deliberately failed test activation.
- Stage a kernel/driver update while preserving the previous bootable kernel/initrd.
- Recover cleanly from an unavailable FTP host or interrupted transfer.

## Current implementation status

This document defines the required first-prototype architecture. It does **not** mean the updater, bootstrap helper, manifest parser, package format, or Xbox-side FTP client have already been implemented or tested. The Wii U update directories exist, and FTP connectivity and directory listing have been tested from the Windows bridge PC. Xbox-to-Wii-U package retrieval and all on-console updater tests remain outstanding.
