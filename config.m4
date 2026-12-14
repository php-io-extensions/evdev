PHP_ARG_ENABLE([evdev],
  [whether to enable evdev support],
  [AS_HELP_STRING([--enable-evdev], [Enable the libevdev bindings])],
  [no])

PHP_ARG_ENABLE([evdev-probes],
  [whether to build the evdev probe switch],
  [AS_HELP_STRING([--enable-evdev-probes],
    [Build the PHPEV_PROBE_OFF switch that tests/Probes drives: env PHPEV_PROBE_OFF=<site id> turns that kept refusal off. Never for a release build])],
  [no],
  [no])

if test "$PHP_EVDEV" != "no"; then
  if test "$PHP_EVDEV_PROBES" != "no"; then
    AC_DEFINE([PHPEV_PROBES], [1], [Kept refusal sites can be turned off through env PHPEV_PROBE_OFF])
  fi

  dnl libevdev 1.13.0 is the floor: Bookworm ships 1.13.0, Ubuntu 24.04 ships 1.13.1, and the
  dnl public functions are the same. The library is the distribution's; it is not vendored.
  PKG_CHECK_MODULES([LIBEVDEV], [libevdev >= 1.13.0])
  PHP_EVAL_INCLINE([$LIBEVDEV_CFLAGS])
  PHP_EVAL_LIBLINE([$LIBEVDEV_LIBS], [EVDEV_SHARED_LIBADD])
  PHP_SUBST([EVDEV_SHARED_LIBADD])

  LIBEVDEV_VERSION=`$PKG_CONFIG --modversion libevdev`
  AC_DEFINE_UNQUOTED([PHP_LIBEVDEV_LIB_VERSION], ["$LIBEVDEV_VERSION"], [libevdev version this build linked])

  PHP_NEW_EXTENSION([evdev],
    [src/evdev.c src/runtime.c src/libevdev.c src/uinput.c],
    [$ext_shared],, [-DZEND_ENABLE_STATIC_TSRMLS_CACHE=1 -Wall -Wextra])
  PHP_ADD_BUILD_DIR([$ext_builddir/src])
fi
