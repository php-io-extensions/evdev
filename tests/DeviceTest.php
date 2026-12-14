<?php

declare(strict_types=1);

it('registers the libevdev constants from the header', function (): void {
    expect(LIBEVDEV_READ_FLAG_SYNC)->toBe(1)
        ->and(LIBEVDEV_READ_FLAG_NORMAL)->toBe(2)
        ->and(LIBEVDEV_READ_FLAG_FORCE_SYNC)->toBe(4)
        ->and(LIBEVDEV_READ_FLAG_BLOCKING)->toBe(8)
        ->and(LIBEVDEV_LOG_ERROR)->toBe(10)
        ->and(LIBEVDEV_LOG_INFO)->toBe(20)
        ->and(LIBEVDEV_LOG_DEBUG)->toBe(30)
        ->and(LIBEVDEV_GRAB)->toBe(3)
        ->and(LIBEVDEV_UNGRAB)->toBe(4)
        ->and(LIBEVDEV_READ_STATUS_SUCCESS)->toBe(0)
        ->and(LIBEVDEV_READ_STATUS_SYNC)->toBe(1)
        ->and(LIBEVDEV_LED_ON)->toBe(3)
        ->and(LIBEVDEV_LED_OFF)->toBe(4)
        ->and(LIBEVDEV_UINPUT_OPEN_MANAGED)->toBe(-2);
});

it('round-trips event type and code names', function (): void {
    $type = libevdev_event_type_from_name('EV_KEY');

    expect(libevdev_event_type_get_name($type))->toBe('EV_KEY')
        ->and(libevdev_event_code_get_name($type, libevdev_event_code_from_name($type, 'BTN_SOUTH')))->toBe('BTN_SOUTH')
        ->and(libevdev_event_type_from_name('not a type'))->toBe(-1)
        ->and(libevdev_event_type_get_name(999999))->toBeNull()
        ->and(libevdev_property_get_name(libevdev_property_from_name('INPUT_PROP_BUTTONPAD')))->toBe('INPUT_PROP_BUTTONPAD');
});

it('reads an input_event the way libevdev_event_is_code does', function (): void {
    $type = libevdev_event_type_from_name('EV_KEY');
    $code = libevdev_event_code_from_name($type, 'KEY_A');
    $event = new input_event();
    $event->time = new timeval();
    $event->time->tv_sec = 4;
    $event->time->tv_usec = 5;
    $event->type = $type;
    $event->code = $code;
    $event->value = 1;

    expect(libevdev_event_is_type($event, $type))->toBe(1)
        ->and(libevdev_event_is_code($event, $type, $code))->toBe(1)
        ->and(libevdev_event_is_code($event, $type, $code + 1))->toBe(0);
});

it('builds a device in memory and frees it', function (): void {
    $dev = libevdev_new();
    $key = libevdev_event_type_from_name('EV_KEY');
    $code = libevdev_event_code_from_name($key, 'BTN_SOUTH');
    $absType = libevdev_event_type_from_name('EV_ABS');
    $absCode = libevdev_event_code_from_name($absType, 'ABS_X');
    $abs = new input_absinfo();
    $abs->minimum = -10;
    $abs->maximum = 10;
    $abs->fuzz = 1;
    $abs->flat = 2;
    $abs->resolution = 3;
    $abs->value = 4;
    $previous = libevdev_get_log_priority();

    expect($dev)->toBeInstanceOf(libevdev::class)
        ->and($dev->pointer())->toBeGreaterThan(0)
        ->and(libevdev_get_fd($dev))->toBe(-1);

    libevdev_set_name($dev, 'ext-evdev');
    libevdev_set_name($dev, null);
    libevdev_set_phys($dev, 'php/test');
    libevdev_set_id_vendor($dev, 0x1234);
    libevdev_set_id_product($dev, 0x5678);

    expect(libevdev_get_name($dev))->toBe('ext-evdev')
        ->and(libevdev_get_phys($dev))->toBe('php/test')
        ->and(libevdev_get_id_vendor($dev))->toBe(0x1234)
        ->and(libevdev_get_id_product($dev))->toBe(0x5678)
        ->and(libevdev_enable_event_code($dev, $key, $code, null))->toBe(0)
        ->and(libevdev_has_event_code($dev, $key, $code))->toBe(1)
        ->and(libevdev_enable_event_code($dev, $key, $code + 1, 1))->toBe(-1)
        ->and(libevdev_enable_event_code($dev, $absType, $absCode, null))->toBe(-1)
        ->and(libevdev_enable_event_code($dev, $absType, $absCode, $abs))->toBe(0);

    $info = libevdev_get_abs_info($dev, $absCode);

    expect($info)->toBeInstanceOf(input_absinfo::class)
        ->and($info->minimum)->toBe(-10)
        ->and($info->maximum)->toBe(10)
        ->and($info->value)->toBe(4)
        ->and(libevdev_get_abs_maximum($dev, $absCode))->toBe(10)
        ->and(libevdev_has_event_type($dev, libevdev_event_type_from_name('EV_SYN')))->toBe(1);

    $event = new input_event();
    expect(libevdev_next_event($dev, LIBEVDEV_READ_FLAG_NORMAL, $event))->toBeLessThan(0);

    libevdev_set_log_priority(LIBEVDEV_LOG_DEBUG);
    expect(libevdev_get_log_priority())->toBe(LIBEVDEV_LOG_DEBUG);
    libevdev_set_log_priority($previous);

    $same = libevdev::fromPointer($dev->pointer());
    expect($same)->toBe($dev);

    libevdev_free($dev);
    expect($dev->pointer())->toBe(0);
    expect(fn () => libevdev_get_name($dev))->toThrow(ValueError::class, 'holds NULL');
    libevdev_free($dev);
});
