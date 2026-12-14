<?php

declare(strict_types=1);

it('creates a uinput device, writes one key, and reads it back', function (): void {
    if (! is_writable('/dev/uinput')) {
        test()->markTestSkipped('/dev/uinput is not writable');
    }

    $dev = libevdev_new();
    $key = libevdev_event_type_from_name('EV_KEY');
    $code = libevdev_event_code_from_name($key, 'BTN_SOUTH');
    $syn = libevdev_event_type_from_name('EV_SYN');
    $report = libevdev_event_code_from_name($syn, 'SYN_REPORT');
    libevdev_set_name($dev, 'ext-evdev-uinput');
    expect(libevdev_enable_event_code($dev, $key, $code, null))->toBe(0);

    $uinput = null;
    $rc = libevdev_uinput_create_from_device($dev, LIBEVDEV_UINPUT_OPEN_MANAGED, $uinput);
    if ($rc !== 0) {
        libevdev_free($dev);
        test()->markTestSkipped('libevdev_uinput_create_from_device returned '.$rc);
    }

    try {
        expect($uinput)->toBeInstanceOf(libevdev_uinput::class)
            ->and(libevdev_uinput_get_fd($uinput))->toBeGreaterThan(0)
            ->and(libevdev_uinput_get_devnode($uinput))->toBeString()
            ->and(libevdev_uinput_write_event($uinput, $key, $code, 1))->toBe(0)
            ->and(libevdev_uinput_write_event($uinput, $syn, $report, 0))->toBe(0);

        $node = libevdev_uinput_get_devnode($uinput);
        $fd = @fopen($node, 'rb');
        if ($fd !== false) {
            stream_set_blocking($fd, false);
            $raw = fread($fd, 64);
            fclose($fd);
            expect($raw)->not->toBeFalse()->and(strlen((string) $raw))->toBeGreaterThan(0);
        }
    } finally {
        libevdev_uinput_destroy($uinput);
        libevdev_free($dev);
    }
});
