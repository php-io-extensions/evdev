<?php

/** @generate-class-entries */

/**
 * @var int
 * @cvalue LIBEVDEV_READ_FLAG_SYNC
 */
const LIBEVDEV_READ_FLAG_SYNC = UNKNOWN;

/**
 * @var int
 * @cvalue LIBEVDEV_READ_FLAG_NORMAL
 */
const LIBEVDEV_READ_FLAG_NORMAL = UNKNOWN;

/**
 * @var int
 * @cvalue LIBEVDEV_READ_FLAG_FORCE_SYNC
 */
const LIBEVDEV_READ_FLAG_FORCE_SYNC = UNKNOWN;

/**
 * @var int
 * @cvalue LIBEVDEV_READ_FLAG_BLOCKING
 */
const LIBEVDEV_READ_FLAG_BLOCKING = UNKNOWN;

/**
 * @var int
 * @cvalue LIBEVDEV_LOG_ERROR
 */
const LIBEVDEV_LOG_ERROR = UNKNOWN;

/**
 * @var int
 * @cvalue LIBEVDEV_LOG_INFO
 */
const LIBEVDEV_LOG_INFO = UNKNOWN;

/**
 * @var int
 * @cvalue LIBEVDEV_LOG_DEBUG
 */
const LIBEVDEV_LOG_DEBUG = UNKNOWN;

/**
 * @var int
 * @cvalue LIBEVDEV_GRAB
 */
const LIBEVDEV_GRAB = UNKNOWN;

/**
 * @var int
 * @cvalue LIBEVDEV_UNGRAB
 */
const LIBEVDEV_UNGRAB = UNKNOWN;

/**
 * @var int
 * @cvalue LIBEVDEV_READ_STATUS_SUCCESS
 */
const LIBEVDEV_READ_STATUS_SUCCESS = UNKNOWN;

/**
 * @var int
 * @cvalue LIBEVDEV_READ_STATUS_SYNC
 */
const LIBEVDEV_READ_STATUS_SYNC = UNKNOWN;

/**
 * @var int
 * @cvalue LIBEVDEV_LED_ON
 */
const LIBEVDEV_LED_ON = UNKNOWN;

/**
 * @var int
 * @cvalue LIBEVDEV_LED_OFF
 */
const LIBEVDEV_LED_OFF = UNKNOWN;

/**
 * A struct libevdev. One PHP object per native pointer; dropping it does not call libevdev_free.
 * fromPointer() trusts any address other than 0.
 */
final class libevdev
{
    private function __construct() {}

    public function pointer(): int {}

    public static function fromPointer(int $pointer): static {}
}

/** struct timeval, the time field of struct input_event. */
final class timeval
{
    public int $tv_sec = 0;
    public int $tv_usec = 0;
}

/** struct input_event. time is the timeval; type, code and value follow it. */
final class input_event
{
    public timeval $time;

    public int $type = 0;
    public int $code = 0;
    public int $value = 0;
}

/** struct input_absinfo. */
final class input_absinfo
{
    public int $value = 0;
    public int $minimum = 0;
    public int $maximum = 0;
    public int $fuzz = 0;
    public int $flat = 0;
    public int $resolution = 0;
}

function libevdev_new(): ?libevdev {}

/** On failure the by-ref device is left as it was: libevdev does not write it. */
function libevdev_new_from_fd(int $fd, ?libevdev &$dev): int {}

/** Does not close the file descriptor. A handle that holds NULL is freed as NULL, which libevdev ignores. */
function libevdev_free(libevdev $dev): void {}

function libevdev_set_log_priority(int $priority): void {}

function libevdev_get_log_priority(): int {}

function libevdev_grab(libevdev $dev, int $grab): int {}

function libevdev_set_fd(libevdev $dev, int $fd): int {}

function libevdev_change_fd(libevdev $dev, int $fd): int {}

function libevdev_get_fd(libevdev $dev): int {}

/** A negative return leaves $ev as it was: libevdev leaves the event undefined. */
function libevdev_next_event(libevdev $dev, int $flags, input_event &$ev): int {}

function libevdev_has_event_pending(libevdev $dev): int {}

function libevdev_get_name(libevdev $dev): string {}

/** Null leaves the name as it was. */
function libevdev_set_name(libevdev $dev, ?string $name): void {}

function libevdev_get_phys(libevdev $dev): ?string {}

function libevdev_set_phys(libevdev $dev, ?string $phys): void {}

function libevdev_get_uniq(libevdev $dev): ?string {}

function libevdev_set_uniq(libevdev $dev, ?string $uniq): void {}

function libevdev_get_id_product(libevdev $dev): int {}

function libevdev_set_id_product(libevdev $dev, int $product_id): void {}

function libevdev_get_id_vendor(libevdev $dev): int {}

function libevdev_set_id_vendor(libevdev $dev, int $vendor_id): void {}

function libevdev_get_id_bustype(libevdev $dev): int {}

function libevdev_set_id_bustype(libevdev $dev, int $bustype): void {}

function libevdev_get_id_version(libevdev $dev): int {}

function libevdev_set_id_version(libevdev $dev, int $version): void {}

function libevdev_get_driver_version(libevdev $dev): int {}

function libevdev_has_property(libevdev $dev, int $prop): int {}

function libevdev_enable_property(libevdev $dev, int $prop): int {}

function libevdev_disable_property(libevdev $dev, int $prop): int {}

function libevdev_has_event_type(libevdev $dev, int $type): int {}

function libevdev_has_event_code(libevdev $dev, int $type, int $code): int {}

function libevdev_get_abs_minimum(libevdev $dev, int $code): int {}

function libevdev_get_abs_maximum(libevdev $dev, int $code): int {}

function libevdev_get_abs_fuzz(libevdev $dev, int $code): int {}

function libevdev_get_abs_flat(libevdev $dev, int $code): int {}

function libevdev_get_abs_resolution(libevdev $dev, int $code): int {}

function libevdev_get_abs_info(libevdev $dev, int $code): ?input_absinfo {}

function libevdev_get_event_value(libevdev $dev, int $type, int $code): int {}

function libevdev_set_event_value(libevdev $dev, int $type, int $code, int $value): int {}

/** Writes $value only when the code exists, which is when the call returns 1. */
function libevdev_fetch_event_value(libevdev $dev, int $type, int $code, int &$value): int {}

function libevdev_get_slot_value(libevdev $dev, int $slot, int $code): int {}

function libevdev_set_slot_value(libevdev $dev, int $slot, int $code, int $value): int {}

/** Writes $value only when the slot exists, which is when the call returns 1. */
function libevdev_fetch_slot_value(libevdev $dev, int $slot, int $code, int &$value): int {}

function libevdev_get_num_slots(libevdev $dev): int {}

function libevdev_get_current_slot(libevdev $dev): int {}

function libevdev_set_abs_minimum(libevdev $dev, int $code, int $val): void {}

function libevdev_set_abs_maximum(libevdev $dev, int $code, int $val): void {}

function libevdev_set_abs_fuzz(libevdev $dev, int $code, int $val): void {}

function libevdev_set_abs_flat(libevdev $dev, int $code, int $val): void {}

function libevdev_set_abs_resolution(libevdev $dev, int $code, int $val): void {}

function libevdev_set_abs_info(libevdev $dev, int $code, input_absinfo $abs): void {}

function libevdev_enable_event_type(libevdev $dev, int $type): int {}

function libevdev_disable_event_type(libevdev $dev, int $type): int {}

/**
 * $data is the const void *. An input_absinfo is copied for EV_ABS, an int for EV_REP, null is NULL.
 * libevdev returns -1 for a null EV_ABS or EV_REP, and for a non-null pointer of any other type, without reading it.
 */
function libevdev_enable_event_code(libevdev $dev, int $type, int $code, input_absinfo|int|null $data): int {}

function libevdev_disable_event_code(libevdev $dev, int $type, int $code): int {}

function libevdev_kernel_set_abs_info(libevdev $dev, int $code, input_absinfo $abs): int {}

function libevdev_kernel_set_led_value(libevdev $dev, int $code, int $value): int {}

function libevdev_set_clock_id(libevdev $dev, int $clockid): int {}

function libevdev_event_is_type(input_event $ev, int $type): int {}

function libevdev_event_is_code(input_event $ev, int $type, int $code): int {}

function libevdev_event_type_get_name(int $type): ?string {}

function libevdev_event_code_get_name(int $type, int $code): ?string {}

function libevdev_event_value_get_name(int $type, int $code, int $value): ?string {}

function libevdev_property_get_name(int $prop): ?string {}

function libevdev_event_type_get_max(int $type): int {}

function libevdev_event_type_from_name(string $name): int {}

function libevdev_event_type_from_name_n(string $name, int $len): int {}

function libevdev_event_code_from_name(int $type, string $name): int {}

function libevdev_event_code_from_name_n(int $type, string $name, int $len): int {}

function libevdev_event_value_from_name(int $type, int $code, string $name): int {}

function libevdev_event_type_from_code_name(string $name): int {}

function libevdev_event_type_from_code_name_n(string $name, int $len): int {}

function libevdev_event_code_from_code_name(string $name): int {}

function libevdev_event_code_from_code_name_n(string $name, int $len): int {}

function libevdev_event_value_from_name_n(int $type, int $code, string $name, int $len): int {}

function libevdev_property_from_name(string $name): int {}

function libevdev_property_from_name_n(string $name, int $len): int {}

/** Writes $delay and $period only on success. Null passes a NULL pointer, which libevdev skips. */
function libevdev_get_repeat(libevdev $dev, ?int &$delay, ?int &$period): int {}
