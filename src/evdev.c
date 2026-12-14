/*
 * evdev: 1:1 bindings of libevdev at the 1.13.0 API. Functions, handles, structs and constants
 * keep their C names. Dropping the last PHP reference does not free the native object.
 */

#include "runtime.h"
#include "ext/standard/info.h"

ZEND_DECLARE_MODULE_GLOBALS(evdev)

static PHP_GINIT_FUNCTION(evdev)
{
#if defined(COMPILE_DL_EVDEV) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	zend_hash_init(&evdev_globals->boxes, 16, NULL, NULL, 1);
}

static PHP_GSHUTDOWN_FUNCTION(evdev)
{
	zend_hash_destroy(&evdev_globals->boxes);
}

PHP_MINIT_FUNCTION(evdev)
{
#ifdef PHPEV_PROBES
	/* A probe build: env PHPEV_PROBE_OFF=<site id> turns that kept refusal off (tests/Probes). */
	REGISTER_BOOL_CONSTANT("PHPEV_PROBES", true, CONST_PERSISTENT);
#endif
	phpev_register_libevdev(module_number);
	phpev_register_uinput(module_number);

	return SUCCESS;
}

PHP_RINIT_FUNCTION(evdev)
{
#if defined(COMPILE_DL_EVDEV) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	return SUCCESS;
}

PHP_MINFO_FUNCTION(evdev)
{
	php_info_print_table_start();
	php_info_print_table_row(2, "evdev support", "enabled");
	php_info_print_table_row(2, "Version", PHP_EVDEV_VERSION);
	php_info_print_table_row(2, "libevdev", PHP_LIBEVDEV_LIB_VERSION);
	php_info_print_table_end();
}

zend_module_entry evdev_module_entry = {
	STANDARD_MODULE_HEADER,
	"evdev",
	NULL,
	PHP_MINIT(evdev),
	NULL,
	PHP_RINIT(evdev),
	NULL,
	PHP_MINFO(evdev),
	PHP_EVDEV_VERSION,
	PHP_MODULE_GLOBALS(evdev),
	PHP_GINIT(evdev),
	PHP_GSHUTDOWN(evdev),
	NULL,
	STANDARD_MODULE_PROPERTIES_EX
};

#ifdef COMPILE_DL_EVDEV
# ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
# endif
ZEND_GET_MODULE(evdev)
#endif
