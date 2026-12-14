<?php

/** @generate-class-entries */

/**
 * @var int
 * @cvalue LIBEVDEV_UINPUT_OPEN_MANAGED
 */
const LIBEVDEV_UINPUT_OPEN_MANAGED = UNKNOWN;

/**
 * A struct libevdev_uinput. One PHP object per native pointer; dropping it does not call
 * libevdev_uinput_destroy. fromPointer() trusts any address other than 0.
 */
final class libevdev_uinput
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/** On failure the by-ref device is left as it was: libevdev does not write it. */
function libevdev_uinput_create_from_device(libevdev $dev, int $uinput_fd, ?libevdev_uinput &$uinput_dev): int {}

/** A handle that holds NULL is destroyed as NULL, which libevdev ignores. */
function libevdev_uinput_destroy(libevdev_uinput $uinput_dev): void {}

function libevdev_uinput_get_fd(libevdev_uinput $uinput_dev): int {}

function libevdev_uinput_get_syspath(libevdev_uinput $uinput_dev): ?string {}

function libevdev_uinput_get_devnode(libevdev_uinput $uinput_dev): ?string {}

function libevdev_uinput_write_event(libevdev_uinput $uinput_dev, int $type, int $code, int $value): int {}
