#ifndef PHP_EVDEV_H
#define PHP_EVDEV_H

extern zend_module_entry evdev_module_entry;
#define phpext_evdev_ptr &evdev_module_entry

#define PHP_EVDEV_VERSION "0.11.0"

#if defined(ZTS) && defined(COMPILE_DL_EVDEV)
ZEND_TSRMLS_CACHE_EXTERN()
#endif

#endif
