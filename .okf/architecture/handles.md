---
type: Module
title: Handles
description: One PHP object per native pointer and class, the value structs copied in and out, and the NULL-handle refusal.
resource: src/runtime.c
tags: [evdev, zend, lifetime]
status: draft
generated: { by: grok, at: 2026-12-14T14:40:00-05:00 }
sources:
  - id: runtime
    resource: src/runtime.h
    title: phpev_handle and the identity table
---

# Overview

A handle is `phpev_handle { void *ptr; zend_object std; }`. `ptr` is the native object, or NULL once `libevdev_free` or `libevdev_uinput_destroy` has released it, or when made by `fromPointer(0)`. `free_obj` drops the identity entry. It never calls `libevdev_free` or `libevdev_uinput_destroy`.[^runtime]

`phpev_box(rv, ptr, ce)` returns the PHP object already stored for that address and class, or a new one. A NULL pointer is PHP null and is not stored. The identity table is module global `boxes`, keyed by (address, class), one per ZTS thread. `fromPointer(0)` builds an object that holds NULL and is not entered in the table, so each call is a new object.[^runtime]

`timeval`, `input_event` and `input_absinfo` are value structs, not handles. `phpev_event_in` and `phpev_abs_in` copy the PHP fields into the C struct. `phpev_event_write` and `phpev_abs_out` copy the other way. The event time uses `input_event_sec` and `input_event_usec`, so the `timeval` inside `struct input_event` is what moves. `libevdev_get_abs_info` returns a pointer into the device; the PHP object is a copy of that moment.[^runtime]

libevdev dereferences a device with no NULL check, except `libevdev_free` and `libevdev_uinput_destroy`, which return when the pointer is NULL. `phpev_live` (a `helpers.marshal` function) refuses a handle holding NULL on every other call (site `libevdev-null-handle`). The caller checks `EG(exception)` and still makes the native call when a probe build has turned that site off, so the crash the probe records is the one libevdev produces. `phpev_handle_setup_in` gives each handle class its own handler table.[^runtime]

[^runtime]: phpev_handle and the identity table
