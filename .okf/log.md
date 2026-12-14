# Log

## 2026-12-14

* **Version**: 0.11.0 in `composer.json` and `PHP_EVDEV_VERSION` (`php_evdev.h`). `branch-alias` `dev-main` is `0.11.x-dev`.
* Bundle created with ext-evdev 0.11.0: 84 of libevdev 1.13.0's 87 functions. Linux only. The library is the distribution's (`pkg-config libevdev >= 1.13.0`); it is not vendored. [bindings](api/bindings.md), [handles](architecture/handles.md), [build](runbooks/build.md).
* **Not bound**: `libevdev_set_log_function` and `libevdev_set_device_log_function` (the callback takes a `va_list`); `libevdev_kernel_set_led_values` (variadic). The `KEY_*` / `ABS_*` / `EV_*` constants from `linux/input-event-codes.h` are not copied in.
* **Handles**: `libevdev` and `libevdev_uinput`, one PHP object per native pointer and class. `timeval`, `input_event` and `input_absinfo` are copied in and out. Dropping a PHP object does not free the native object.
* **Refusals**: a handle holding NULL in any call except `libevdev_free` and `libevdev_uinput_destroy` (SIGSEGV): site `libevdev-null-handle`. Those two return without reading NULL.
* Built on a Raspberry Pi 5, PHP 8.4 ZTS, against libevdev 1.13.4: release suite 4 passed, the three probe cases skipped, uinput skipped because `/dev/uinput` was not writable. Probe build: 3 passed, including SIGSEGV 11 with `libevdev-null-handle` turned off. No warnings from `src/`.
