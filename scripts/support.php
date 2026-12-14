<?php

declare(strict_types=1);

/**
 * Writes SUPPORT.md from libevdev 1.13.0's public headers.
 * A function counts when its name starts with libevdev_ and is declared in
 * libevdev.h or libevdev-uinput.h. Three are not bound: the two log callbacks
 * take a va_list, and libevdev_kernel_set_led_values is variadic.
 */

const TAG = 'libevdev-1.13.0';
const UNBOUND = [
    'libevdev_set_log_function' => 'its log callback takes a va_list',
    'libevdev_set_device_log_function' => 'its log callback takes a va_list',
    'libevdev_kernel_set_led_values' => 'it is variadic',
];

$headers = [
    'https://gitlab.freedesktop.org/libevdev/libevdev/-/raw/'.TAG.'/libevdev/libevdev.h',
    'https://gitlab.freedesktop.org/libevdev/libevdev/-/raw/'.TAG.'/libevdev/libevdev-uinput.h',
];

$declared = [];
foreach ($headers as $url) {
    $text = file_get_contents($url);
    if ($text === false) {
        fwrite(STDERR, "could not read {$url}\n");
        exit(1);
    }
    $text = preg_replace('#/\*.*?\*/#s', '', $text);
    $text = preg_replace('#//.*#', '', $text);
    preg_match_all('/\b(libevdev_[A-Za-z0-9_]+)\s*\(/', $text, $matches);
    foreach ($matches[1] as $name) {
        $declared[$name] = true;
    }
}

$bound = [];
foreach (glob(__DIR__.'/../stubs/*.stub.php') as $stub) {
    preg_match_all('/^function (libevdev_[A-Za-z0-9_]+)\(/m', (string) file_get_contents($stub), $matches);
    foreach ($matches[1] as $name) {
        $bound[$name] = true;
    }
}

$missing = array_values(array_diff(array_keys($declared), array_keys($bound)));
sort($missing);
$expected = array_keys(UNBOUND);
sort($expected);
if ($missing !== $expected) {
    fwrite(STDERR, "unbound set does not match the headers:\n".implode("\n", $missing)."\n");
    exit(1);
}
if (array_diff(array_keys($bound), array_keys($declared)) !== []) {
    fwrite(STDERR, "a stub names a function the headers do not declare\n");
    exit(1);
}

$total = count($declared);
$have = count($bound);
$ratio = number_format($have / $total * 100, 1);

$rows = '';
foreach (UNBOUND as $name => $why) {
    $rows .= "| `{$name}` | {$why} |\n";
}

$markdown = <<<MD
# libevdev 1.13.0 support

{$have} of {$total} public functions ({$ratio}%). libevdev 1.13.1 declares the same functions.

| Function | Why it is not bound |
| --- | --- |
{$rows}
The Linux `KEY_*` / `ABS_*` / `EV_*` constants are not copied in. `libevdev_event_type_from_name` and `libevdev_event_code_from_name` resolve them, and an `int` is passed straight through.

MD;

file_put_contents(__DIR__.'/../SUPPORT.md', $markdown);
echo "{$have}/{$total} ({$ratio}%)\n";
