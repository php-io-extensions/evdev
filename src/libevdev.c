#include "runtime.h"
#include "../stubs/libevdev_arginfo.h"

#include <string.h>

PHPEV_HANDLE_METHODS(libevdev)

static struct libevdev *phpev_dev(zval *zv)
{
	struct libevdev *dev = phpev_live(zv, 1);

	return EG(exception) ? NULL : dev;
}

void phpev_register_libevdev(int module_number)
{
	register_libevdev_symbols(module_number);
	phpev_ce_libevdev = register_class_libevdev();
	phpev_handle_setup(phpev_ce_libevdev);
	phpev_ce_timeval = register_class_timeval();
	phpev_struct_setup(phpev_ce_timeval);
	phpev_ce_input_event = register_class_input_event();
	phpev_struct_setup(phpev_ce_input_event);
	phpev_ce_input_absinfo = register_class_input_absinfo();
	phpev_struct_setup(phpev_ce_input_absinfo);
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}

ZEND_FUNCTION(libevdev_new)
{
	ZEND_PARSE_PARAMETERS_NONE();

	phpev_box(return_value, libevdev_new(), phpev_ce_libevdev);
}

ZEND_FUNCTION(libevdev_new_from_fd)
{
	zend_long fd;
	zval *dev_out;
	int fd_i, rc;
	struct libevdev *created = NULL;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(fd)
		Z_PARAM_ZVAL(dev_out)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpev_i32(fd, 1, &fd_i)) {
		RETURN_THROWS();
	}
	rc = libevdev_new_from_fd(fd_i, &created);
	if (rc == 0) {
		zval boxed;

		phpev_box(&boxed, created, phpev_ce_libevdev);
		ZEND_TRY_ASSIGN_REF_TMP(dev_out, &boxed);
	}
	RETURN_LONG(rc);
}

ZEND_FUNCTION(libevdev_free)
{
	zval *dev;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
	ZEND_PARSE_PARAMETERS_END();

	/* NULL is a no-op in libevdev_free. */
	libevdev_free(phpev_handle_ptr(dev));
	phpev_released(Z_OBJ_P(dev));
}

ZEND_FUNCTION(libevdev_set_log_priority)
{
	zend_long priority;
	int priority_i;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(priority)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpev_i32(priority, 1, &priority_i)) {
		RETURN_THROWS();
	}
	libevdev_set_log_priority(priority_i);
}

ZEND_FUNCTION(libevdev_get_log_priority)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG(libevdev_get_log_priority());
}

ZEND_FUNCTION(libevdev_grab)
{
	zval *dev;
	zend_long grab;
	int grab_i;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(grab)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_i32(grab, 2, &grab_i)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_grab(d, (enum libevdev_grab_mode) grab_i));
}

ZEND_FUNCTION(libevdev_set_fd)
{
	zval *dev;
	zend_long fd;
	int fd_i;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(fd)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_i32(fd, 2, &fd_i)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_set_fd(d, (int) fd_i));
}

ZEND_FUNCTION(libevdev_change_fd)
{
	zval *dev;
	zend_long fd;
	int fd_i;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(fd)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_i32(fd, 2, &fd_i)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_change_fd(d, (int) fd_i));
}

ZEND_FUNCTION(libevdev_set_clock_id)
{
	zval *dev;
	zend_long clockid;
	int clockid_i;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(clockid)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_i32(clockid, 2, &clockid_i)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_set_clock_id(d, (int) clockid_i));
}

ZEND_FUNCTION(libevdev_get_fd)
{
	zval *dev;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_get_fd(d));
}

ZEND_FUNCTION(libevdev_has_event_pending)
{
	zval *dev;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_has_event_pending(d));
}

ZEND_FUNCTION(libevdev_get_driver_version)
{
	zval *dev;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_get_driver_version(d));
}

ZEND_FUNCTION(libevdev_get_id_product)
{
	zval *dev;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_get_id_product(d));
}

ZEND_FUNCTION(libevdev_get_id_vendor)
{
	zval *dev;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_get_id_vendor(d));
}

ZEND_FUNCTION(libevdev_get_id_bustype)
{
	zval *dev;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_get_id_bustype(d));
}

ZEND_FUNCTION(libevdev_get_id_version)
{
	zval *dev;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_get_id_version(d));
}

ZEND_FUNCTION(libevdev_get_num_slots)
{
	zval *dev;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_get_num_slots(d));
}

ZEND_FUNCTION(libevdev_get_current_slot)
{
	zval *dev;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_get_current_slot(d));
}

ZEND_FUNCTION(libevdev_next_event)
{
	zval *dev, *ev, *slot;
	zend_long flags;
	unsigned int flags_u;
	struct libevdev *d;
	struct input_event event;
	int rc;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(flags)
		Z_PARAM_ZVAL(ev)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	slot = phpev_slot_event(ev, 3);
	if (EG(exception) || slot == NULL || !phpev_u32(flags, 2, &flags_u)) {
		RETURN_THROWS();
	}
	memset(&event, 0, sizeof(event));
	rc = libevdev_next_event(d, flags_u, &event);
	/* A negative return leaves the event undefined, so the PHP object stays as it was. */
	if (rc >= 0) {
		phpev_event_write(slot, &event);
	}
	RETURN_LONG(rc);
}

ZEND_FUNCTION(libevdev_get_name)
{
	zval *dev;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	/* libevdev_get_name returns "" rather than NULL. */
	RETURN_STRING(libevdev_get_name(d));
}

ZEND_FUNCTION(libevdev_set_name)
{
	zval *dev;
	zend_string *name = NULL;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_STR_OR_NULL(name)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	libevdev_set_name(d, name == NULL ? NULL : ZSTR_VAL(name));
}

ZEND_FUNCTION(libevdev_set_phys)
{
	zval *dev;
	zend_string *phys = NULL;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_STR_OR_NULL(phys)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	libevdev_set_phys(d, phys == NULL ? NULL : ZSTR_VAL(phys));
}

ZEND_FUNCTION(libevdev_set_uniq)
{
	zval *dev;
	zend_string *uniq = NULL;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_STR_OR_NULL(uniq)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	libevdev_set_uniq(d, uniq == NULL ? NULL : ZSTR_VAL(uniq));
}

ZEND_FUNCTION(libevdev_get_phys)
{
	zval *dev;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpev_return_string(return_value, libevdev_get_phys(d));
}

ZEND_FUNCTION(libevdev_get_uniq)
{
	zval *dev;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpev_return_string(return_value, libevdev_get_uniq(d));
}

ZEND_FUNCTION(libevdev_set_id_product)
{
	zval *dev;
	zend_long product_id;
	int product_id_i;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(product_id)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_i32(product_id, 2, &product_id_i)) {
		RETURN_THROWS();
	}
	libevdev_set_id_product(d, product_id_i);
}

ZEND_FUNCTION(libevdev_set_id_vendor)
{
	zval *dev;
	zend_long vendor_id;
	int vendor_id_i;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(vendor_id)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_i32(vendor_id, 2, &vendor_id_i)) {
		RETURN_THROWS();
	}
	libevdev_set_id_vendor(d, vendor_id_i);
}

ZEND_FUNCTION(libevdev_set_id_bustype)
{
	zval *dev;
	zend_long bustype;
	int bustype_i;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(bustype)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_i32(bustype, 2, &bustype_i)) {
		RETURN_THROWS();
	}
	libevdev_set_id_bustype(d, bustype_i);
}

ZEND_FUNCTION(libevdev_set_id_version)
{
	zval *dev;
	zend_long version;
	int version_i;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(version)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_i32(version, 2, &version_i)) {
		RETURN_THROWS();
	}
	libevdev_set_id_version(d, version_i);
}

ZEND_FUNCTION(libevdev_has_property)
{
	zval *dev;
	zend_long prop;
	unsigned int prop_u;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(prop)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(prop, 2, &prop_u)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_has_property(d, prop_u));
}

ZEND_FUNCTION(libevdev_enable_property)
{
	zval *dev;
	zend_long prop;
	unsigned int prop_u;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(prop)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(prop, 2, &prop_u)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_enable_property(d, prop_u));
}

ZEND_FUNCTION(libevdev_disable_property)
{
	zval *dev;
	zend_long prop;
	unsigned int prop_u;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(prop)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(prop, 2, &prop_u)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_disable_property(d, prop_u));
}

ZEND_FUNCTION(libevdev_has_event_type)
{
	zval *dev;
	zend_long type;
	unsigned int type_u;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(type)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(type, 2, &type_u)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_has_event_type(d, type_u));
}

ZEND_FUNCTION(libevdev_enable_event_type)
{
	zval *dev;
	zend_long type;
	unsigned int type_u;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(type)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(type, 2, &type_u)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_enable_event_type(d, type_u));
}

ZEND_FUNCTION(libevdev_disable_event_type)
{
	zval *dev;
	zend_long type;
	unsigned int type_u;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(type)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(type, 2, &type_u)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_disable_event_type(d, type_u));
}

ZEND_FUNCTION(libevdev_get_abs_minimum)
{
	zval *dev;
	zend_long code;
	unsigned int code_u;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(code)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(code, 2, &code_u)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_get_abs_minimum(d, code_u));
}

ZEND_FUNCTION(libevdev_get_abs_maximum)
{
	zval *dev;
	zend_long code;
	unsigned int code_u;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(code)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(code, 2, &code_u)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_get_abs_maximum(d, code_u));
}

ZEND_FUNCTION(libevdev_get_abs_fuzz)
{
	zval *dev;
	zend_long code;
	unsigned int code_u;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(code)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(code, 2, &code_u)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_get_abs_fuzz(d, code_u));
}

ZEND_FUNCTION(libevdev_get_abs_flat)
{
	zval *dev;
	zend_long code;
	unsigned int code_u;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(code)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(code, 2, &code_u)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_get_abs_flat(d, code_u));
}

ZEND_FUNCTION(libevdev_get_abs_resolution)
{
	zval *dev;
	zend_long code;
	unsigned int code_u;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(code)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(code, 2, &code_u)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_get_abs_resolution(d, code_u));
}

ZEND_FUNCTION(libevdev_has_event_code)
{
	zval *dev;
	zend_long type, code;
	unsigned int type_u, code_u;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(type)
		Z_PARAM_LONG(code)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(type, 2, &type_u) || !phpev_u32(code, 3, &code_u)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_has_event_code(d, type_u, code_u));
}

ZEND_FUNCTION(libevdev_get_event_value)
{
	zval *dev;
	zend_long type, code;
	unsigned int type_u, code_u;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(type)
		Z_PARAM_LONG(code)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(type, 2, &type_u) || !phpev_u32(code, 3, &code_u)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_get_event_value(d, type_u, code_u));
}

ZEND_FUNCTION(libevdev_get_slot_value)
{
	zval *dev;
	zend_long slot, code;
	unsigned int slot_u, code_u;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(slot)
		Z_PARAM_LONG(code)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(slot, 2, &slot_u) || !phpev_u32(code, 3, &code_u)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_get_slot_value(d, slot_u, code_u));
}

ZEND_FUNCTION(libevdev_disable_event_code)
{
	zval *dev;
	zend_long type, code;
	unsigned int type_u, code_u;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(type)
		Z_PARAM_LONG(code)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(type, 2, &type_u) || !phpev_u32(code, 3, &code_u)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_disable_event_code(d, type_u, code_u));
}

ZEND_FUNCTION(libevdev_get_abs_info)
{
	zval *dev;
	zend_long code;
	unsigned int code_u;
	struct libevdev *d;
	const struct input_absinfo *abs;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(code)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(code, 2, &code_u)) {
		RETURN_THROWS();
	}
	abs = libevdev_get_abs_info(d, code_u);
	if (abs == NULL) {
		RETURN_NULL();
	}
	/* The pointer is into the device. The object is a copy of that moment. */
	phpev_abs_out(return_value, abs);
}

ZEND_FUNCTION(libevdev_set_event_value)
{
	zval *dev;
	zend_long type, code, value;
	unsigned int type_u, code_u;
	int value_i;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(type)
		Z_PARAM_LONG(code)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(type, 2, &type_u) || !phpev_u32(code, 3, &code_u) || !phpev_i32(value, 4, &value_i)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_set_event_value(d, type_u, code_u, value_i));
}

ZEND_FUNCTION(libevdev_fetch_event_value)
{
	zval *dev, *value;
	zend_long type, code;
	unsigned int type_u, code_u;
	int stored = 0, rc;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(type)
		Z_PARAM_LONG(code)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(type, 2, &type_u) || !phpev_u32(code, 3, &code_u)) {
		RETURN_THROWS();
	}
	rc = libevdev_fetch_event_value(d, type_u, code_u, &stored);
	if (rc == 1) {
		ZEND_TRY_ASSIGN_REF_LONG(value, stored);
	}
	RETURN_LONG(rc);
}

ZEND_FUNCTION(libevdev_set_slot_value)
{
	zval *dev;
	zend_long slot, code, value;
	unsigned int slot_u, code_u;
	int value_i;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(slot)
		Z_PARAM_LONG(code)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(slot, 2, &slot_u) || !phpev_u32(code, 3, &code_u) || !phpev_i32(value, 4, &value_i)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_set_slot_value(d, slot_u, code_u, value_i));
}

ZEND_FUNCTION(libevdev_fetch_slot_value)
{
	zval *dev, *value;
	zend_long slot, code;
	unsigned int slot_u, code_u;
	int stored = 0, rc;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(slot)
		Z_PARAM_LONG(code)
		Z_PARAM_ZVAL(value)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(slot, 2, &slot_u) || !phpev_u32(code, 3, &code_u)) {
		RETURN_THROWS();
	}
	rc = libevdev_fetch_slot_value(d, slot_u, code_u, &stored);
	if (rc == 1) {
		ZEND_TRY_ASSIGN_REF_LONG(value, stored);
	}
	RETURN_LONG(rc);
}

ZEND_FUNCTION(libevdev_set_abs_minimum)
{
	zval *dev;
	zend_long code, val;
	unsigned int code_u;
	int val_i;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(code)
		Z_PARAM_LONG(val)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(code, 2, &code_u) || !phpev_i32(val, 3, &val_i)) {
		RETURN_THROWS();
	}
	libevdev_set_abs_minimum(d, code_u, val_i);
}

ZEND_FUNCTION(libevdev_set_abs_maximum)
{
	zval *dev;
	zend_long code, val;
	unsigned int code_u;
	int val_i;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(code)
		Z_PARAM_LONG(val)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(code, 2, &code_u) || !phpev_i32(val, 3, &val_i)) {
		RETURN_THROWS();
	}
	libevdev_set_abs_maximum(d, code_u, val_i);
}

ZEND_FUNCTION(libevdev_set_abs_fuzz)
{
	zval *dev;
	zend_long code, val;
	unsigned int code_u;
	int val_i;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(code)
		Z_PARAM_LONG(val)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(code, 2, &code_u) || !phpev_i32(val, 3, &val_i)) {
		RETURN_THROWS();
	}
	libevdev_set_abs_fuzz(d, code_u, val_i);
}

ZEND_FUNCTION(libevdev_set_abs_flat)
{
	zval *dev;
	zend_long code, val;
	unsigned int code_u;
	int val_i;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(code)
		Z_PARAM_LONG(val)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(code, 2, &code_u) || !phpev_i32(val, 3, &val_i)) {
		RETURN_THROWS();
	}
	libevdev_set_abs_flat(d, code_u, val_i);
}

ZEND_FUNCTION(libevdev_set_abs_resolution)
{
	zval *dev;
	zend_long code, val;
	unsigned int code_u;
	int val_i;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(code)
		Z_PARAM_LONG(val)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(code, 2, &code_u) || !phpev_i32(val, 3, &val_i)) {
		RETURN_THROWS();
	}
	libevdev_set_abs_resolution(d, code_u, val_i);
}

ZEND_FUNCTION(libevdev_set_abs_info)
{
	zval *dev, *abs;
	zend_long code;
	unsigned int code_u;
	struct libevdev *d;
	struct input_absinfo info;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(code)
		Z_PARAM_OBJECT_OF_CLASS(abs, phpev_ce_input_absinfo)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(code, 2, &code_u) || !phpev_abs_in(abs, 3, &info)) {
		RETURN_THROWS();
	}
	libevdev_set_abs_info(d, code_u, &info);
}

ZEND_FUNCTION(libevdev_enable_event_code)
{
	zval *dev;
	zend_object *data_obj = NULL;
	zend_long type, code, data_long = 0;
	bool data_null = false;
	unsigned int type_u, code_u;
	struct libevdev *d;
	struct input_absinfo info;
	int ivalue = 0;
	const void *data = NULL;
	zval abs;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(type)
		Z_PARAM_LONG(code)
		Z_PARAM_OBJ_OF_CLASS_OR_LONG_OR_NULL(data_obj, phpev_ce_input_absinfo, data_long, data_null)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(type, 2, &type_u) || !phpev_u32(code, 3, &code_u)) {
		RETURN_THROWS();
	}
	if (data_null) {
		data = NULL;
	} else if (data_obj != NULL) {
		ZVAL_OBJ(&abs, data_obj);
		if (!phpev_abs_in(&abs, 4, &info)) {
			RETURN_THROWS();
		}
		data = &info;
	} else if (!phpev_i32(data_long, 4, &ivalue)) {
		RETURN_THROWS();
	} else {
		data = &ivalue;
	}
	RETURN_LONG(libevdev_enable_event_code(d, type_u, code_u, data));
}

ZEND_FUNCTION(libevdev_kernel_set_abs_info)
{
	zval *dev, *abs;
	zend_long code;
	unsigned int code_u;
	struct libevdev *d;
	struct input_absinfo info;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(code)
		Z_PARAM_OBJECT_OF_CLASS(abs, phpev_ce_input_absinfo)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(code, 2, &code_u) || !phpev_abs_in(abs, 3, &info)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_kernel_set_abs_info(d, code_u, &info));
}

ZEND_FUNCTION(libevdev_kernel_set_led_value)
{
	zval *dev;
	zend_long code, value;
	unsigned int code_u;
	int value_i;
	struct libevdev *d;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(code)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception) || !phpev_u32(code, 2, &code_u) || !phpev_i32(value, 3, &value_i)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_kernel_set_led_value(d, code_u, value_i));
}

ZEND_FUNCTION(libevdev_event_is_type)
{
	zval *ev;
	zend_long type;
	unsigned int type_u;
	struct input_event event;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_OBJECT_OF_CLASS(ev, phpev_ce_input_event)
		Z_PARAM_LONG(type)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpev_event_in(ev, 1, &event) || !phpev_u32(type, 2, &type_u)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_event_is_type(&event, type_u));
}

ZEND_FUNCTION(libevdev_event_is_code)
{
	zval *ev;
	zend_long type, code;
	unsigned int type_u, code_u;
	struct input_event event;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(ev, phpev_ce_input_event)
		Z_PARAM_LONG(type)
		Z_PARAM_LONG(code)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpev_event_in(ev, 1, &event) || !phpev_u32(type, 2, &type_u) || !phpev_u32(code, 3, &code_u)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_event_is_code(&event, type_u, code_u));
}

ZEND_FUNCTION(libevdev_event_type_get_name)
{
	zend_long type;
	unsigned int type_u;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(type)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpev_u32(type, 1, &type_u)) {
		RETURN_THROWS();
	}
	phpev_return_string(return_value, libevdev_event_type_get_name(type_u));
}

ZEND_FUNCTION(libevdev_event_code_get_name)
{
	zend_long type, code;
	unsigned int type_u, code_u;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(type)
		Z_PARAM_LONG(code)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpev_u32(type, 1, &type_u) || !phpev_u32(code, 2, &code_u)) {
		RETURN_THROWS();
	}
	phpev_return_string(return_value, libevdev_event_code_get_name(type_u, code_u));
}

ZEND_FUNCTION(libevdev_event_value_get_name)
{
	zend_long type, code, value;
	unsigned int type_u, code_u;
	int value_i;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(type)
		Z_PARAM_LONG(code)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpev_u32(type, 1, &type_u) || !phpev_u32(code, 2, &code_u) || !phpev_i32(value, 3, &value_i)) {
		RETURN_THROWS();
	}
	phpev_return_string(return_value, libevdev_event_value_get_name(type_u, code_u, value_i));
}

ZEND_FUNCTION(libevdev_property_get_name)
{
	zend_long prop;
	unsigned int prop_u;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(prop)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpev_u32(prop, 1, &prop_u)) {
		RETURN_THROWS();
	}
	phpev_return_string(return_value, libevdev_property_get_name(prop_u));
}

ZEND_FUNCTION(libevdev_event_type_get_max)
{
	zend_long type;
	unsigned int type_u;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(type)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpev_u32(type, 1, &type_u)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_event_type_get_max(type_u));
}

ZEND_FUNCTION(libevdev_event_type_from_name)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(libevdev_event_type_from_name(ZSTR_VAL(name)));
}

ZEND_FUNCTION(libevdev_event_type_from_code_name)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(libevdev_event_type_from_code_name(ZSTR_VAL(name)));
}

ZEND_FUNCTION(libevdev_event_code_from_code_name)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(libevdev_event_code_from_code_name(ZSTR_VAL(name)));
}

ZEND_FUNCTION(libevdev_property_from_name)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_LONG(libevdev_property_from_name(ZSTR_VAL(name)));
}

ZEND_FUNCTION(libevdev_event_type_from_name_n)
{
	zend_string *name;
	zend_long len;
	size_t len_z;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(name)
		Z_PARAM_LONG(len)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpev_size(len, 2, &len_z)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_event_type_from_name_n(ZSTR_VAL(name), len_z));
}

ZEND_FUNCTION(libevdev_event_type_from_code_name_n)
{
	zend_string *name;
	zend_long len;
	size_t len_z;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(name)
		Z_PARAM_LONG(len)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpev_size(len, 2, &len_z)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_event_type_from_code_name_n(ZSTR_VAL(name), len_z));
}

ZEND_FUNCTION(libevdev_event_code_from_code_name_n)
{
	zend_string *name;
	zend_long len;
	size_t len_z;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(name)
		Z_PARAM_LONG(len)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpev_size(len, 2, &len_z)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_event_code_from_code_name_n(ZSTR_VAL(name), len_z));
}

ZEND_FUNCTION(libevdev_property_from_name_n)
{
	zend_string *name;
	zend_long len;
	size_t len_z;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(name)
		Z_PARAM_LONG(len)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpev_size(len, 2, &len_z)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_property_from_name_n(ZSTR_VAL(name), len_z));
}

ZEND_FUNCTION(libevdev_event_code_from_name)
{
	zend_long type;
	zend_string *name;
	unsigned int type_u;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_LONG(type)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpev_u32(type, 1, &type_u)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_event_code_from_name(type_u, ZSTR_VAL(name)));
}

ZEND_FUNCTION(libevdev_event_code_from_name_n)
{
	zend_long type, len;
	zend_string *name;
	unsigned int type_u;
	size_t len_z;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(type)
		Z_PARAM_STR(name)
		Z_PARAM_LONG(len)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpev_u32(type, 1, &type_u) || !phpev_size(len, 3, &len_z)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_event_code_from_name_n(type_u, ZSTR_VAL(name), len_z));
}

ZEND_FUNCTION(libevdev_event_value_from_name)
{
	zend_long type, code;
	zend_string *name;
	unsigned int type_u, code_u;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_LONG(type)
		Z_PARAM_LONG(code)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpev_u32(type, 1, &type_u) || !phpev_u32(code, 2, &code_u)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_event_value_from_name(type_u, code_u, ZSTR_VAL(name)));
}

ZEND_FUNCTION(libevdev_event_value_from_name_n)
{
	zend_long type, code, len;
	zend_string *name;
	unsigned int type_u, code_u;
	size_t len_z;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_LONG(type)
		Z_PARAM_LONG(code)
		Z_PARAM_STR(name)
		Z_PARAM_LONG(len)
	ZEND_PARSE_PARAMETERS_END();

	if (!phpev_u32(type, 1, &type_u) || !phpev_u32(code, 2, &code_u) || !phpev_size(len, 4, &len_z)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_event_value_from_name_n(type_u, code_u, ZSTR_VAL(name), len_z));
}

ZEND_FUNCTION(libevdev_get_repeat)
{
	zval *dev, *delay, *period;
	struct libevdev *d;
	int delay_v = 0, period_v = 0, rc;
	int *delay_p = NULL, *period_p = NULL;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_ZVAL(delay)
		Z_PARAM_ZVAL(period)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_dev(dev);
	if (EG(exception)
		|| !phpev_optional_out_int(delay, 2, &delay_v, &delay_p)
		|| !phpev_optional_out_int(period, 3, &period_v, &period_p)) {
		RETURN_THROWS();
	}
	rc = libevdev_get_repeat(d, delay_p, period_p);
	if (rc == 0) {
		if (delay_p != NULL) {
			ZEND_TRY_ASSIGN_REF_LONG(delay, delay_v);
		}
		if (period_p != NULL) {
			ZEND_TRY_ASSIGN_REF_LONG(period, period_v);
		}
	}
	RETURN_LONG(rc);
}
