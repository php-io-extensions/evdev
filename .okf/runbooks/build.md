---
type: Runbook
title: Build, install, test
description: Build ext-evdev against the distribution's libevdev, release and probe.
resource: install-debian-trixie.sh
tags: [evdev, build, linux]
status: draft
generated: { by: grok, at: 2026-12-14T14:40:00-05:00 }
sources:
  - id: installer
    resource: install-debian-trixie.sh
    title: Debian installer
---

# Overview

Linux only. `pkg-config` must find `libevdev >= 1.13.0`. The package is `libevdev-dev` (headers) and `libevdev2` (runtime). The extension does not vendor the library and does not build it.[^installer]

```bash
sudo apt install build-essential pkg-config libevdev-dev php8.4-dev
bash install-debian-trixie.sh
```

The installer syncs `stubs/*_arginfo.h`, runs `phpize` and `./configure --enable-evdev`, fails the build on a warning from `src/`, installs `evdev.so`, writes `30-evdev.ini`, and checks `libevdev_new` exists. A probe build is `EVDEV_CONFIGURE=--enable-evdev-probes bash install-debian-trixie.sh`. Probe tests skip unless `PHPEV_PROBES` is defined. Do not leave a probe build installed.[^installer]

Tests: `composer install`, then `php -d memory_limit=128M vendor/bin/pest --ci`. The uinput test skips when `/dev/uinput` is not writable.

[^installer]: Debian installer
