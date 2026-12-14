<div align="center" id="header">

<h1>ext-evdev</h1>

<h3>libevdev bound 1:1 into PHP 8.4+, at the 1.13.0 API</h3>


[![CI](https://img.shields.io/github/actions/workflow/status/php-io-extensions/evdev/ci.yml?style=flat-square&label=CI)](https://github.com/php-io-extensions/evdev/actions/workflows/ci.yml)
[![libevdev API](https://img.shields.io/badge/libevdev_API-96.6%25_%2884%2F87%29-blue?style=flat-square)](SUPPORT.md)
[![Packagist](https://img.shields.io/packagist/v/php-io-extensions/evdev?style=flat-square)](https://packagist.org/packages/php-io-extensions/evdev)
[![PHP](https://img.shields.io/packagist/dependency-v/php-io-extensions/evdev/php?style=flat-square&label=PHP)](https://packagist.org/packages/php-io-extensions/evdev)
[![License](https://img.shields.io/github/license/php-io-extensions/evdev?style=flat-square)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-linux-blue?style=flat-square&logo=linux&logoColor=white)](#requirements)
[![OKF](https://img.shields.io/badge/OKF-0.2-6f42c1?style=flat-square&label=knowledge%20bundle)](.okf/index.md)
[![PIE](https://img.shields.io/badge/PIE-installable-4f5b93?style=flat-square&logo=php&logoColor=white)](https://github.com/php/pie)

</div>

A Linux input device speaks evdev: a stream of `struct input_event` (time, type, code, value) on a character device under `/dev/input`, plus the bits that say which keys, axes and LEDs the device has. uinput is the other direction. A process describes a device and writes events, and the kernel publishes it as a real input device.

<b>libevdev</b> is the userspace library for that. It reads the device description, queues events (including the sync that follows a dropped event), and creates uinput devices. The headers document every call. It is a distribution package (`libevdev-dev` / `libevdev2`). This extension does not vendor it.

<b>The only problem?</b> PHP can't reach it. This extension binds libevdev one to one under the C names, at the libevdev 1.13.0 API: the device, its description, the event queue, the name tables, and uinput. Handles are one PHP object per native pointer. Dropping the PHP object does not free the native one. `libevdev_free` and `libevdev_uinput_destroy` do. A handle that holds NULL is refused before a call that would dereference it. No defaults, no composites, no opinions: what libevdev documents is what you call.

## Basic usage

Build a device in memory, turn on one key, and publish it through uinput. Event codes come from the name tables. The `EV_*` / `KEY_*` / `ABS_*` constants from `linux/input-event-codes.h` are not copied into the extension.

```php
$dev = libevdev_new();
libevdev_set_name($dev, 'ext-evdev');

$key = libevdev_event_type_from_name('EV_KEY');
$code = libevdev_event_code_from_name($key, 'BTN_SOUTH');
libevdev_enable_event_code($dev, $key, $code, null);

$uinput = null;
libevdev_uinput_create_from_device($dev, LIBEVDEV_UINPUT_OPEN_MANAGED, $uinput);

$syn = libevdev_event_type_from_name('EV_SYN');
$report = libevdev_event_code_from_name($syn, 'SYN_REPORT');
libevdev_uinput_write_event($uinput, $key, $code, 1);
libevdev_uinput_write_event($uinput, $syn, $report, 0);

echo libevdev_uinput_get_devnode($uinput), "\n";

libevdev_uinput_destroy($uinput);
libevdev_free($dev);
```

An absolute axis takes an `input_absinfo`. `libevdev_enable_event_code` copies that struct for `EV_ABS` and one `int` for `EV_REP`. A null data pointer is NULL. libevdev returns -1 for a null `EV_ABS` or `EV_REP`, and for a non-null pointer of any other type, without reading it. Pass an `int` only for `EV_REP`.

Reading a real device is `libevdev_new_from_fd` on an open file descriptor, then `libevdev_next_event`. A negative return (there is no event yet) leaves the PHP `input_event` as it was.

## Requirements

| | |
|---|---|
| OS | Linux. `composer.json` lists that family. libevdev needs `linux/input.h`. |
| PHP | 8.4 or newer, NTS or ZTS. |
| Libraries | libevdev 1.13.0 or newer, with its headers, found through `pkg-config` (`libevdev`). 1.13.0 is the floor: nothing newer is bound. 1.13.1 declares the same functions. |

To build it you need a C compiler, `pkg-config`, libevdev's development files, and the development files of the PHP you intend to load it into.

```bash
sudo apt install build-essential pkg-config libevdev-dev php8.4-dev
```

The runtime package is `libevdev2`.

## Installation

### With PHP PIE (recommended)

[PIE](https://github.com/php/pie) is the PHP Foundation's installer for extensions. It downloads the tagged source from Packagist, builds it against the PHP on your `PATH`, installs the module and enables it. `sudo` where your PHP's extension directory is root-owned. Install libevdev's headers first:

```bash
pie install php-io-extensions/evdev
```

### Manually (install script)

```bash
git clone https://github.com/php-io-extensions/evdev.git
cd evdev
bash install-debian-trixie.sh
```

The script builds for the `php` on `PATH`, installs `evdev.so`, writes `30-evdev.ini` into that PHP's CLI `conf.d` (and FPM and Apache when they sit beside it), and checks the module loads. A probe build, only for `tests/Probes`, is `EVDEV_CONFIGURE=--enable-evdev-probes bash install-debian-trixie.sh`. Do not leave a probe build installed.

### Manually (phpize)

```bash
phpize
./configure --enable-evdev
make -j"$(nproc)"
sudo make install
```

Then enable it: add `extension=evdev.so` to your `php.ini`, or drop that line into a file in the scan directory that `php --ini` reports.

### Verify

```console
$ php --ri evdev

evdev

evdev support => enabled
Version => 0.11.0
libevdev => 1.13.4
```

`libevdev` is the version pkg-config reported at build time.

## API

Function, handle and constant names are the C names, so [libevdev's headers](https://gitlab.freedesktop.org/libevdev/libevdev/-/blob/libevdev-1.13.0/libevdev/libevdev.h) are the reference: 84 functions, declared in [`stubs/`](stubs). [SUPPORT.md](SUPPORT.md) lists the three functions that are not bound. The API badge is computed from it.

`libevdev` and `libevdev_uinput` are handles: `final`, a private empty constructor, not cloneable, not serializable, `pointer(): int`, `static fromPointer(int $pointer): static`. `fromPointer(0)` holds NULL. One PHP object per native pointer per thread. `timeval`, `input_event` and `input_absinfo` are value structs, copied in and out. `libevdev_get_abs_info` returns a copy of the struct the device keeps, or null.

A handle that holds NULL is refused, with one exception. `libevdev_free` and `libevdev_uinput_destroy` check for NULL and return, so those two calls pass the pointer through and then mark the PHP object released. Every other call that takes a device reads it with no NULL check. The refusal is a `ValueError`.

These three are not bound:

- `libevdev_set_log_function` and `libevdev_set_device_log_function` — the callback takes a `va_list`.
- `libevdev_kernel_set_led_values` — the function is variadic.

`libevdev_kernel_set_led_value` (one LED) is bound. Enum parameters are PHP `int`s, passed through. An `int` outside the C type's range is a `ValueError` from the marshal helper, before the call.

## Testing

```bash
composer install
php -d memory_limit=128M vendor/bin/pest --ci
```

The device tests build a device in memory. The uinput test skips unless `/dev/uinput` can be opened. Probe tests skip unless the loaded module was built with `--enable-evdev-probes`.
