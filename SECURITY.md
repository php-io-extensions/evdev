# Security Policy

## Supported versions

ext-evdev is pre-1.0. No 0.x release receives security fixes or advisories; fixes land in the
next release line. Security support starts with 1.0.

| Version | Security fixes |
|---------|----------------|
| < 1.0   | No             |

## Reporting a vulnerability

Please don't open a public issue for a security problem.

Report it privately through GitHub: the **Report a vulnerability** button on the
[php-io-extensions/evdev](https://github.com/php-io-extensions/evdev) repository's **Security** tab.
If that isn't available, email **info@projectsaturnstudios.com**.

Include what you found, the affected version, your platform, PHP build (NTS or ZTS) and the
libevdev version (`php --ri evdev`), and the smallest PHP script that shows it. Reports are read
and weighed for the release line in development; before 1.0 there is no response-time commitment.

A defect in libevdev itself belongs with the libevdev project. Report it here as well when
ext-evdev should guard against it.

## Security model

ext-evdev binds libevdev one to one: it passes what PHP gives it to libevdev, so it is exactly as
robust as the libevdev it is linked against. Keep it patched; the installer links whatever
pkg-config finds. The extension opens nothing itself. A file descriptor is one the caller already
opened. uinput creates a kernel device only when the caller asks, and only if the process may open
`/dev/uinput`.

- **Refusals.** The extension refuses a call only where libevdev would read a device it was not
  given: a `libevdev` or `libevdev_uinput` handle that holds NULL, in any call except
  `libevdev_free` and `libevdev_uinput_destroy` (those two return without reading NULL). The
  refusal is a `ValueError`, and it has a probe test that shows the crash without it.
