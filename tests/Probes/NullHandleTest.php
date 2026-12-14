<?php

declare(strict_types=1);

// Site libevdev-null-handle (outcome 1): libevdev dereferences a device with no NULL check, except
// libevdev_free and libevdev_uinput_destroy, which return immediately.

beforeEach(fn () => requireProbeBuild());

it('refuses a NULL device in libevdev_get_name, which reads it (SIGSEGV) without the refusal', function (): void {
    $code = 'return libevdev_get_name(libevdev::fromPointer(0));';

    $kept = evChild($code);
    $off = evChild($code, 'libevdev-null-handle');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('ValueError: libevdev_get_name(): Argument #1 ($dev) holds NULL: it was released, or made from address 0')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});

it('refuses a NULL uinput device in libevdev_uinput_get_fd, which reads it (SIGSEGV) without the refusal', function (): void {
    $code = 'return libevdev_uinput_get_fd(libevdev_uinput::fromPointer(0));';

    $kept = evChild($code);
    $off = evChild($code, 'libevdev-null-handle');

    expect($kept['signal'])->toBeNull()
        ->and($kept['threw'])->toBe('ValueError: libevdev_uinput_get_fd(): Argument #1 ($uinput_dev) holds NULL: it was released, or made from address 0')
        ->and($off['signal'])->toBe(PROBE_SIGSEGV);
});

it('passes a NULL device to libevdev_free, which returns without reading it', function (): void {
    $child = evChild('libevdev_free(libevdev::fromPointer(0)); return 1;');

    expect($child['survived'])->toBeTrue()
        ->and($child['signal'])->toBeNull()
        ->and($child['result'])->toBe(1);
});
