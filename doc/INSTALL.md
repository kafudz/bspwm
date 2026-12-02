# Dependencies

- libxcb
- xcb-util
- xcb-util-wm

# Installation

	$ make
	# make install

# Memory-safe build (Fil-C)

bspwm can be built with [Fil-C](https://fil-c.org), a memory-safe C compiler
in which every out-of-bounds access panics instead of corrupting memory. With
the Fil-C toolchain on `PATH` (and Fil-C builds of libxcb, xcb-util*,
libxkbcommon):

    make filc FILC_HOME=/path/to/filc-X.Y-linux-x86_64   # objects go to build/filc

`FILC_HOME` is the unpacked [pizfix distribution](https://fil-c.org/install_pizfix)
(the compiler is `$FILC_HOME/build/bin/clang`); alternatively pass the compiler
directly with `FILC=...`. Fil-C programs look up their shared libraries in
`$FILC_HOME/pizfix/lib`, so that tree must stay in place at run time.

`src/filc.h` adds explicit range checks at trust boundaries (X property
data, IPC and rule-command buffers, copies into fixed-size fields). Without
Fil-C they compile to plain `memcpy`/no-ops, so ordinary builds are
unaffected. `-DBSPWM_NO_FILC` disables them even when `<stdfil.h>` exists.

# Removal

	# make uninstall

# Packages

- Arch Linux
	- [bspwm-git](https://aur.archlinux.org/packages/bspwm-git)
	- [bspwm (x86_64)](https://www.archlinux.org/packages/community/x86_64/bspwm)
	- [bspwm (i686)](https://www.archlinux.org/packages/community/i686/bspwm)

- Debian
	- [bspwm](https://tracker.debian.org/pkg/bspwm)
	- [wiki page](https://wiki.debian.org/bspwm)

- Gentoo Linux
	- [bspwm](https://packages.gentoo.org/packages/x11-wm/bspwm)
	- [bspwm-git](https://github.com/milomouse/ebuilds)

- [FreeBSD](https://www.freshports.org/x11-wm/bspwm)

- [Void Linux](https://github.com/voidlinux/documentation/wiki/bspwm)

- [BunsenLabs](https://forums.bunsenlabs.org/viewtopic.php?id=567)

- [Manjaro Linux](https://forum.manjaro.org/index.php?topic=16994.0)

- [Chakra](https://chakraos.org/ccr/packages.php?ID=6537)

- [Exherbo](http://git.exherbo.org/summer/packages/x11-wm/bspwm)
