# X-GeeX: product vision and compatibility roadmap

## Project identity

X-GeeX is an Xbox-focused Linux environment based on the GeeXboX 1.0 multimedia system and the Xbox Linux 2.6.16.17 kernel patch.

It is not intended to be only a movie player. The long-term goal is a compact, controller-friendly multimedia and retro-computing environment for the original Xbox.

## Target experience

The Xbox should continue to boot its existing dashboard. X-GeeX is launched manually from the dashboard's Applications list as an ordinary application using an Xbox XBE Linux loader.

Primary areas:

1. **Media Center** — preserve GeeXboX's original media-player strengths: local audio/video, optical media where supported, local network shares, playlists, and remote/controller navigation.
2. **Applications** — lightweight Linux utilities and a curated application launcher.
3. **Games** — small native Linux games, software-rendered ports, and carefully selected SDL applications that fit the Xbox CPU, memory, display, and input limits.
4. **Network tools** — local-network file browsing and transfer first; Internet applications only where protocol, certificate, memory, and performance requirements are realistic.
5. **Browser experiments** — investigate a lightweight browser for simple pages and local network interfaces. A modern desktop-class browser is not a baseline promise.
6. **LEGO Island research target** — investigate a native port using the LEGO Island decompilation/portable-engine project, rather than assuming Windows Wine compatibility will be practical on the Xbox.

## Hardware baseline

The original Xbox is a 32-bit x86 system with a 733 MHz Intel CPU, 64 MB shared system/video RAM, NVIDIA NV2A graphics, Ethernet, IDE storage, DVD-ROM, and controller ports.

This is capable hardware for its era, but 64 MB of shared memory is a severe limit for modern browsers, compatibility layers, and large game engines. A browser or game must be measured on the real console; desktop Linux success is not evidence that it will run acceptably on the Xbox.

## Hardware revision strategy

The first physical test machine is the user's Xbox **1.6B**.

Do not claim universal compatibility until every revision family has been tested. Track these hardware groups separately:

| Xbox revision family | Video encoder family | Validation status |
|---|---|---|
| 1.0–1.3 | Conexant | Not tested by X-GeeX |
| 1.4–1.5 | Focus | Not tested by X-GeeX |
| 1.6 / 1.6B | Xcalibur | Target machine; not yet tested |

The 1.6 and 1.6B boards use the Xcalibur encoder. The 1.6B distinction is primarily associated with RAM chip supplier/board details, not a separate video-encoder family. Xcalibur is a significant display compatibility boundary: its programming details are less documented than the earlier encoders.

The Xbox Linux project historically reported Linux working across Xbox versions, but that does not certify this exact 2.6.16.17 patch, GeeXboX userspace, loader, display modes, or 1.6B combination. The current patch and boot chain must be validated directly.

## Application feasibility

### Browser

A browser is a stretch feature, not a first milestone.

Potential tiers:

- **Tier 1:** text-mode browser for simple pages and local documentation.
- **Tier 2:** lightweight graphical browser for basic HTML and simple local-network interfaces, if the display stack and memory budget permit.
- **Tier 3:** modern JavaScript-heavy HTTPS sites are not a realistic initial target. Modern TLS, certificates, JavaScript engines, rendering memory, and CPU requirements are far beyond what should be assumed for a 2006-era userspace and 64 MB console.

Network browsing should be isolated from the media player so browser crashes or memory pressure cannot break the core media experience.

### Linux games

Prioritize small native games and ports that can use software rendering or a minimal 2D framebuffer/SDL path. Do not assume the existing Xbox framebuffer driver provides accelerated 3D. GPU acceleration needs its own driver research and hardware validation.

Suggested development order:

1. Simple terminal and framebuffer games.
2. Small SDL 1.2-era 2D games, after input/audio/video backends are proven.
3. Lightweight software-rendered 3D demos.
4. Hardware-accelerated 3D only if an NV2A driver path is proven.

### LEGO Island

LEGO Island is a research goal, not a promised launch feature.

The current isle-portable project is a platform-independent reimplementation/decompilation effort. Its current project information lists Linux builds for x86-64 and ARM64, and uses SDL3 plus a custom Direct3D Retained Mode replacement. It does not list 32-bit i386 or original Xbox as a supported target.

The original Xbox CPU is x86, but that alone is not enough. The Xbox target would need:

- a 32-bit build of the engine and all dependencies;
- an SDL backend suitable for the Xbox display, sound, and controller devices;
- a renderer that works with the available Xbox Linux graphics path;
- memory and performance profiling within the 64 MB shared-RAM budget;
- user-supplied, legally obtained LEGO Island game data.

Running the Windows game through Wine is not the first plan. Wine's success on modern desktop Linux does not imply it will fit or run well on this console.

## Kernel and boot-chain status

Verified:
- GeeXboX 1.0 ISO contains Linux 2.6.16.17.
- Xbox patch applied to the matching 2.6.16.17 source tree: 63 files, 80 hunks, zero rejects.
- Xbox configuration includes `CONFIG_X86_XBOX`, `CONFIG_I2C_XBOX`, `CONFIG_FB_XBOX`, and `CONFIG_XBOX_PARTITION`.
- The target dashboard install design is `E:\Apps\X-GeeX\`, launched manually through an HDD-loading XBE loader.

Not verified:
- A successful kernel build.
- A successful XBE loader build.
- Xcalibur output on 1.6B.
- Audio, Ethernet, DVD, controller, and FATX operation on hardware.
- Browser or game performance.
- An Xbox-bootable ISO.

## Milestones

### M0 — Reproducible build chain
Establish a compatible Windows-hosted i386 ELF toolchain for the old kernel and XBE loader. Preserve the original ISO and pristine source tree.

### M1 — First boot on Xbox 1.6B
Build the patched kernel and HDD-mode XBE loader. Boot manually from the dashboard application folder. Capture serial/log/video observations and confirm the initrd handoff.

### M2 — Core media
Validate display modes, controller navigation, audio, optical media, IDE storage, Ethernet, and playback. Compare actual results against the original GeeXboX behavior.

### M3 — Dashboard application package and ISO
Package the tested XBE, config, kernel, and initrd for `E:\Apps\X-GeeX\`. Separately create an Xbox-bootable disc image with an Xbox XBE entry point. Keep the PC ISOLINUX ISO as a separate legacy input; it is not itself an Xbox boot image.

### M4 — Lightweight applications and games
Add small native utilities and games only after the core input, display, audio, and memory behavior is stable.

### M5 — Browser prototype
Measure a text browser first, then consider a simple graphical browser. Record protocol and website limitations.

### M6 — LEGO Island feasibility prototype
Build the portable engine for 32-bit x86 first, then investigate Xbox-specific SDL, rendering, and memory constraints. This milestone may require substantial upstream or engine changes.

### M7 — Revision compatibility matrix
Repeat boot, display, input, audio, storage, and network tests on representative 1.0–1.3, 1.4–1.5, and 1.6/1.6B hardware. Fix encoder-specific differences before claiming broad compatibility.

## Licensing and distribution

Do not commit the original GeeXboX ISO, copyrighted game data, or proprietary game assets to this repository. Keep user-owned game data outside the repository and document how the user supplies it locally. Track licenses for every bundled program and library before publishing binary releases.
