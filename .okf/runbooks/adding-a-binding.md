---
type: Runbook
title: Adding a binding
description: How a libevdev function becomes a PHP function.
resource: stubs/libevdev.stub.php
tags: [evdev, bindings]
status: draft
generated: { by: grok, at: 2026-12-14T14:40:00-05:00 }
sources:
  - id: stubs
    resource: stubs/libevdev.stub.php
    title: libevdev stubs
---

# Overview

A new function is a symbol that already exists in libevdev 1.13.0. Nothing newer is bound. A `va_list` callback and a variadic function stay unbound.

1. Add the function to the stub that owns it, under its C name, parameters in C order, no default the C call lacks.
2. Regenerate arginfo: `php84 /opt/homebrew/opt/php@8.4/lib/php/build/gen_stub.php stubs`. Commit the stub and the generated header. Do not hand-edit `*_arginfo.h`.
3. Write the `ZEND_FUNCTION` out in the matching `src/*.c`. A handle argument goes through `phpev_live`. The caller returns on `EG(exception)` and still makes the call when a probe build has turned the site off. `libevdev_free` and `libevdev_uinput_destroy` use `phpev_handle_ptr` and then `phpev_released`.
4. An `int` is `phpev_i32`. An `unsigned int` is `phpev_u32`. A `size_t` length is `phpev_size`. Those throws live in the marshal helpers and need no binding marker.
5. A new refusal needs a site in `bindings.json`, the marker on the throw line, and a probe in `tests/Probes` that dies with the check off. `sites` is maintainer-owned.
6. Run `php84 scripts/support.php` so `SUPPORT.md` matches the headers, and update the README badge.

[^stubs]: libevdev stubs
