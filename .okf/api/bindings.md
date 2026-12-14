---
type: API
title: Bindings
description: libevdev 1.13.0 functions, handles, value structs and constants, and the three functions that are not bound.
resource: stubs/libevdev.stub.php
tags: [evdev, libevdev, api]
status: draft
generated: { by: grok, at: 2026-12-14T14:40:00-05:00 }
sources:
  - id: stubs
    resource: stubs/libevdev.stub.php
    title: libevdev stubs
  - id: uinput
    resource: stubs/uinput.stub.php
    title: uinput stubs
---

# Overview

84 of the 87 public functions in libevdev 1.13.0. libevdev 1.13.1 declares the same functions. Each function keeps its C name and its parameter order. `scripts/support.php` counts every `libevdev_*` declaration in `libevdev.h` and `libevdev-uinput.h` at the `libevdev-1.13.0` tag and writes [SUPPORT.md](../../SUPPORT.md).[^stubs]

`stubs/libevdev.stub.php` is the device, the event queue, the description, and the name tables. `stubs/uinput.stub.php` is `libevdev_uinput`. Classes: `libevdev` and `libevdev_uinput` (handles), `timeval`, `input_event`, `input_absinfo` (value structs). Constants are the libevdev enums, registered with `@cvalue`: the read flags and statuses, the log priorities, grab and ungrab, the LED values, and `LIBEVDEV_UINPUT_OPEN_MANAGED`.[^stubs]

Not bound: `libevdev_set_log_function` and `libevdev_set_device_log_function` (the callback takes a `va_list`), and `libevdev_kernel_set_led_values` (variadic). `libevdev_kernel_set_led_value` is bound.[^uinput]

Out parameters follow what the C function writes. `libevdev_new_from_fd` and `libevdev_uinput_create_from_device` assign the by-ref object only when the call returns 0. `libevdev_next_event` writes the `input_event` only when the return is >= 0. `libevdev_fetch_event_value` and `libevdev_fetch_slot_value` write the by-ref int only when they return 1. `libevdev_get_repeat` writes delay and period only on success, and a PHP null passes a NULL pointer.[^stubs]

[^stubs]: libevdev stubs
[^uinput]: uinput stubs
