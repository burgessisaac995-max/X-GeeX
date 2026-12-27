# Original Xbox launch and test plan

## Goal

Install X-GeeX as a selectable application in the existing softmod dashboard. It must not replace the dashboard or run automatically on every power-on.

## Dashboard application layout

For UnleashX, applications are discovered from `E:\Apps`, `F:\Apps`, and `G:\Apps`. The intended install directory is:

```
E:\Apps\X-GeeX\
  default.xbe       Xbox Linux XBE bootloader, built in HDD-loading mode
  linuxboot.cfg     XBE boot configuration
  vmlinuz            Xbox-patched Linux kernel
  initrd.gz          GeeXboX initial RAM filesystem
```

The application folder should be visible as **X-GeeX** in the dashboard Applications menu. Launching `default.xbe` starts Linux; leaving the console alone at startup continues to start the normal dashboard.

## Bootloader selection

The Xbox Linux `xbeboot` project provides an XBE that loads a standard i386 bzImage kernel and optional initrd. Its README documents two modes:

- **Embedded mode:** links the kernel, initrd, and config into the XBE; its documented kernel-size limit is 1 MB.
- **HDD mode:** reads `linuxboot.cfg`, then loads the kernel and initrd as separate files from the XBE's directory.

The current GeeXboX kernel extracted from the ISO is 2,263,944 bytes, so the embedded mode is unsuitable. The source for HDD mode allocates contiguous memory based on the actual file size (`FileSize + 0x1000`); this is the promising path for X-GeeX. It still needs a real build and runtime validation on hardware.

Upstream loader source: https://github.com/xbox-linux/xbeboot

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

This is the target plan, not a completed installation. No XBE has been built, no ISO has been regenerated, and no files have been transferred to the console yet.
