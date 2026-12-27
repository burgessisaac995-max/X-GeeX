# Original Xbox launch and test plan

## Goal

Install X-GeeX as a selectable application in the existing softmod dashboard. It must not replace the dashboard or run automatically on every power-on.

## Dashboard application layout

For UnleashX, applications are discovered from `E:\Apps`, `F:\Apps`, and `G:\Apps`. The intended install directory is:

```
E:\Apps\X-GeeX\
  default.xbe       Xbox Linux XBE bootloader
  linuxboot.cfg     XBE boot configuration
  vmlinuz            Xbox-patched Linux kernel
  initrd.gz          GeeXboX initial RAM filesystem
```

The application folder should be visible as **X-GeeX** in the dashboard Applications menu. Launching `default.xbe` starts Linux; leaving the console alone at startup continues to start the normal dashboard.

## Bootloader selection

Three related projects must be distinguished:

- **Cromwell:** an open-source replacement Xbox BIOS.
- **Xromwell:** a Cromwell-derived XBE that can be launched as a dashboard application when the console's existing softmod/BIOS permits it.
- **xbeboot:** a separate Xbox Linux XBE bootloader that loads standard i386 bzImage kernels and optional initrd files.

The project must inspect and build-test the selected implementation. Do not assume that the names refer to the same executable or that every version supports the same kernel format.

The GeeXboX kernel extracted from the ISO is 2,263,944 bytes, so the documented 1 MB embedded-kernel mode of xbeboot is unsuitable. HDD loading is the candidate approach, pending compilation and runtime validation on hardware.

## Controller input

The original Xbox controller is the intended primary control device for the media center. The GeeXboX PC hardware list mentions an Xbox GamePad, but that is not sufficient evidence that the PC joystick driver can read controllers attached to the original Xbox's built-in controller ports.

The Xbox kernel/input configuration must expose the console controller ports, and the media-center UI must map buttons and analog controls to navigation and playback. A DVD remote should be optional rather than required.

## DVD drive and playback

The original Xbox DVD drive uses an IDE/ATAPI interface. X-GeeX should detect it through Linux IDE/ATAPI device probing rather than relying on a BIOS-ROM dump or reverse-search routine.

DVD/VCD playback remains unverified until the following are tested independently:

1. Kernel detection of the drive.
2. Reading the disc and supported filesystem.
3. Access by the selected media player.
4. MPEG decoding performance.
5. Controller navigation and playback controls.
6. Disc-format and commercial-disc compatibility.

## ISO layout target

The Xbox disc image must use an Xbox boot executable at the disc root, rather than the existing PC ISOLINUX boot catalog:

```
default.xbe
linuxboot.cfg
vmlinuz
initrd.gz
GEEXBOX/...
```

The PC ISO's ISOLINUX boot path is not an Xbox boot path. The XBE loader and the initrd's startup logic must agree on paths and kernel arguments before an ISO is considered bootable.

## FTP installation and test

1. Start the Xbox normally and open its existing dashboard.
2. Read the console's current IP address from its network settings/status screen. Do not assume a fixed IP.
3. Connect from the Windows PC to the console's FTP service using the user's private connection details. Credentials and private network details must never be committed to this repository.
4. Back up the existing `E:\Apps` directory or at minimum confirm the target folder does not already exist.
5. Upload the completed X-GeeX application folder to `E:\Apps\X-GeeX\`; do not replace dashboard files, startup XBE files, or the C: partition.
6. Refresh/restart the dashboard's Applications list, select **X-GeeX**, and launch it manually.
7. Record the exact result: loader screen, kernel output, video mode, storage detection, initrd handoff, and any failure message.
8. If it fails, return to the dashboard and remove only the new `E:\Apps\X-GeeX\` folder after preserving its log. Do not change the startup dashboard.

## Current status

This is the target plan, not a completed installation. No XBE has been built, no ISO has been regenerated, and no files have been transferred to the Xbox. Controller and DVD playback support are not yet verified.
