<?php

declare(strict_types=1);

if (! extension_loaded('evdev')) {
    throw new RuntimeException('The evdev extension is not loaded; run bash install-debian-trixie.sh');
}

const PROBE_SIGSEGV = 11;

/**
 * Skips a tests/Probes test unless the loaded ext-evdev is a probe build (--enable-evdev-probes),
 * the only build where env PHPEV_PROBE_OFF turns a kept refusal off.
 */
function requireProbeBuild(): void
{
    if (! defined('PHPEV_PROBES')) {
        test()->markTestSkipped('ext-evdev is not a probe build (configure --enable-evdev-probes): PHPEV_PROBES is undefined');
    }
}

/** Absolute path of the evdev.so this process loaded. Linux maps it in /proc/self/maps. */
function evdevSo(): string
{
    $maps = file_get_contents('/proc/self/maps');
    if (is_string($maps) && preg_match('#\s(/\S*evdev\.so)$#m', $maps, $match) === 1) {
        return $match[1];
    }

    throw new RuntimeException('evdev.so is not in /proc/self/maps');
}

/**
 * Runs $code in a child of this PHP, with the same ini configuration. The code is a function body: what it
 * returns comes back as 'result' (JSON), a throw as 'threw' ("Class: message"). $siteOff names the kept site
 * env PHPEV_PROBE_OFF turns off (a probe build only); null keeps every site.
 *
 * @return array{signal: ?int, exit: ?int, result: mixed, threw: ?string, survived: bool, stdout: string, stderr: string}
 */
function evChild(string $code, ?string $siteOff = null): array
{
    $script = <<<PHP
    <?php
    declare(strict_types=1);
    try {
        \$result = (static function () {
    {$code}
        })();
        echo "\\nRESULT ", json_encode(\$result, JSON_PRESERVE_ZERO_FRACTION | JSON_PARTIAL_OUTPUT_ON_ERROR), "\\n";
    } catch (Throwable \$t) {
        echo "\\nREFUSED ", get_class(\$t), ': ', \$t->getMessage(), "\\n";
    }
    echo "SURVIVED\\n";
    PHP;

    $base = tempnam(sys_get_temp_dir(), 'ev-child');
    $file = $base.'.php';
    file_put_contents($file, $script);

    $env = getenv();
    unset($env['PHPEV_PROBE_OFF']);
    $env['XDEBUG_MODE'] = 'off';
    if (! is_null($siteOff)) {
        $env['PHPEV_PROBE_OFF'] = $siteOff;
    }

    // -n plus the mapped evdev.so: a child started from `php -d extension=…` does not inherit that -d,
    // and an installed ini is not required. The probe has to be the same binary the parent loaded.
    $process = proc_open([PHP_BINARY, '-n', '-d', 'extension='.evdevSo(), '-d', 'memory_limit=128M', $file],
        [0 => ['file', '/dev/null', 'r'], 1 => ['pipe', 'w'], 2 => ['pipe', 'w']], $pipes, null, $env);
    $stdout = (string) stream_get_contents($pipes[1]);
    $stderr = (string) stream_get_contents($pipes[2]);
    fclose($pipes[1]);
    fclose($pipes[2]);
    do {
        $status = proc_get_status($process);
        if (! $status['running']) {
            break;
        }
        usleep(10_000);
    } while (true);
    proc_close($process);
    @unlink($base);
    @unlink($file);

    return [
        'signal' => $status['signaled'] ? $status['termsig'] : null,
        'exit' => $status['signaled'] ? null : $status['exitcode'],
        'result' => preg_match('/^RESULT (.*)$/m', $stdout, $m) === 1 ? json_decode($m[1], true) : null,
        'threw' => preg_match('/^REFUSED (.*)$/m', $stdout, $m) === 1 ? $m[1] : null,
        'survived' => str_contains($stdout, "SURVIVED\n"),
        'stdout' => $stdout,
        'stderr' => $stderr,
    ];
}
