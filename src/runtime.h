#ifndef PHPEV_RUNTIME_H
#define PHPEV_RUNTIME_H

#ifdef HAVE_CONFIG_H
# include "config.h"
#endif

#include "php.h"
#include "php_evdev.h"

#include <libevdev/libevdev.h>
#include <libevdev/libevdev-uinput.h>

#include <limits.h>
#include <stdint.h>

ZEND_BEGIN_MODULE_GLOBALS(evdev)
	HashTable boxes; /* (native address, class) => zend_object*, live handles only, not refcounted */
ZEND_END_MODULE_GLOBALS(evdev)

ZEND_EXTERN_MODULE_GLOBALS(evdev)
#define PHPEV_G(v) ZEND_MODULE_GLOBALS_ACCESSOR(evdev, v)

typedef struct {
	void *ptr; /* the native object; NULL once released, or from fromPointer(0) */
	zend_object std;
} phpev_handle;

static zend_always_inline phpev_handle *phpev_handle_from(zend_object *obj)
{
	return (phpev_handle *) ((char *) obj - XtOffsetOf(phpev_handle, std));
}

void phpev_handle_setup_in(zend_object_handlers *h, zend_class_entry *ce);
#define phpev_handle_setup(ce) do { static zend_object_handlers phpev_h_; phpev_handle_setup_in(&phpev_h_, (ce)); } while (0)
void phpev_struct_setup(zend_class_entry *ce);

/* The PHP object holding ptr, or a new one of class ce. NULL ptr → null. */
void phpev_box(zval *rv, void *ptr, zend_class_entry *ce);
void *phpev_handle_ptr(zval *zv);
/* Clears the handle after libevdev_free / libevdev_uinput_destroy. Does not call either. */
void phpev_released(zend_object *obj);

/* The native pointer of a handle parameter for a call that dereferences it. NULL, with a
 * ValueError, when the handle holds NULL. libevdev_free and libevdev_uinput_destroy check
 * NULL themselves and do not come through here. */
void *phpev_live(zval *zv, uint32_t arg_num);

bool phpev_i32(zend_long value, uint32_t arg_num, int *out);
bool phpev_u32(zend_long value, uint32_t arg_num, unsigned int *out);
bool phpev_size(zend_long value, uint32_t arg_num, size_t *out);

/* Copies the PHP input_event into ev. false, with an exception, when a field cannot be read. */
bool phpev_event_in(zval *obj, uint32_t arg_num, struct input_event *ev);
/* Writes ev into the PHP input_event. */
void phpev_event_write(zval *obj, const struct input_event *ev);
/* Copies the PHP input_absinfo into abs. */
bool phpev_abs_in(zval *obj, uint32_t arg_num, struct input_absinfo *abs);
/* A new input_absinfo holding abs. */
void phpev_abs_out(zval *rv, const struct input_absinfo *abs);

/* The zval a by-ref parameter points at. */
zval *phpev_ref(zval *zv);
/* The input_event a by-ref parameter holds, or NULL with a TypeError. */
zval *phpev_slot_event(zval *zv, uint32_t arg_num);
/* A nullable by-ref int: null passes a NULL pointer, a long passes storage. */
bool phpev_optional_out_int(zval *zv, uint32_t arg_num, int *storage, int **out);

#ifdef PHPEV_PROBES
bool phpev_probe_off(const char *id);
# define PHPEV_PROBE_OFF(id) phpev_probe_off(id)
#else
# define PHPEV_PROBE_OFF(id) 0
#endif

/* __construct (private, empty), pointer() and fromPointer() for a handle class. fromPointer(0)
 * answers a handle that holds NULL. Any other address is trusted. */
#define PHPEV_HANDLE_METHODS(cls) \
	ZEND_METHOD(cls, __construct) { ZEND_PARSE_PARAMETERS_NONE(); } \
	ZEND_METHOD(cls, pointer) { ZEND_PARSE_PARAMETERS_NONE(); RETURN_LONG((zend_long) (uintptr_t) phpev_handle_ptr(ZEND_THIS)); } \
	ZEND_METHOD(cls, fromPointer) { zend_long p; ZEND_PARSE_PARAMETERS_START(1, 1) Z_PARAM_LONG(p) ZEND_PARSE_PARAMETERS_END(); \
		zend_class_entry *scope = zend_get_called_scope(execute_data); \
		if (p == 0) { object_init_ex(return_value, scope); return; } \
		phpev_box(return_value, (void *) (uintptr_t) p, scope); }

extern zend_class_entry *phpev_ce_libevdev;
extern zend_class_entry *phpev_ce_libevdev_uinput;
extern zend_class_entry *phpev_ce_input_event;
extern zend_class_entry *phpev_ce_input_absinfo;
extern zend_class_entry *phpev_ce_timeval;

void phpev_register_libevdev(int module_number);
void phpev_register_uinput(int module_number);

/* A const char* libevdev returned, copied into a PHP string, or null. */
void phpev_return_string(zval *return_value, const char *s);

#endif
