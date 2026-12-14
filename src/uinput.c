#include "runtime.h"
#include "../stubs/uinput_arginfo.h"

PHPEV_HANDLE_METHODS(libevdev_uinput)

static struct libevdev_uinput *phpev_uinput(zval *zv)
{
	struct libevdev_uinput *dev = phpev_live(zv, 1);

	return EG(exception) ? NULL : dev;
}

void phpev_register_uinput(int module_number)
{
	register_uinput_symbols(module_number);
	phpev_ce_libevdev_uinput = register_class_libevdev_uinput();
	phpev_handle_setup(phpev_ce_libevdev_uinput);
	zend_register_functions(NULL, ext_functions, NULL, MODULE_PERSISTENT);
}

ZEND_FUNCTION(libevdev_uinput_create_from_device)
{
	zval *dev, *uinput_out;
	zend_long uinput_fd;
	int fd_i, rc;
	struct libevdev *d;
	struct libevdev_uinput *created = NULL;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_OBJECT_OF_CLASS(dev, phpev_ce_libevdev)
		Z_PARAM_LONG(uinput_fd)
		Z_PARAM_ZVAL(uinput_out)
	ZEND_PARSE_PARAMETERS_END();

	d = phpev_live(dev, 1);
	if (EG(exception) || !phpev_i32(uinput_fd, 2, &fd_i)) {
		RETURN_THROWS();
	}
	rc = libevdev_uinput_create_from_device(d, fd_i, &created);
	if (rc == 0) {
		zval boxed;

		phpev_box(&boxed, created, phpev_ce_libevdev_uinput);
		ZEND_TRY_ASSIGN_REF_TMP(uinput_out, &boxed);
	}
	RETURN_LONG(rc);
}

ZEND_FUNCTION(libevdev_uinput_destroy)
{
	zval *uinput_dev;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(uinput_dev, phpev_ce_libevdev_uinput)
	ZEND_PARSE_PARAMETERS_END();

	/* NULL is a no-op in libevdev_uinput_destroy. */
	libevdev_uinput_destroy(phpev_handle_ptr(uinput_dev));
	phpev_released(Z_OBJ_P(uinput_dev));
}

ZEND_FUNCTION(libevdev_uinput_get_fd)
{
	zval *uinput_dev;
	struct libevdev_uinput *u;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(uinput_dev, phpev_ce_libevdev_uinput)
	ZEND_PARSE_PARAMETERS_END();

	u = phpev_uinput(uinput_dev);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_uinput_get_fd(u));
}

ZEND_FUNCTION(libevdev_uinput_get_syspath)
{
	zval *uinput_dev;
	struct libevdev_uinput *u;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(uinput_dev, phpev_ce_libevdev_uinput)
	ZEND_PARSE_PARAMETERS_END();

	u = phpev_uinput(uinput_dev);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpev_return_string(return_value, libevdev_uinput_get_syspath(u));
}

ZEND_FUNCTION(libevdev_uinput_get_devnode)
{
	zval *uinput_dev;
	struct libevdev_uinput *u;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(uinput_dev, phpev_ce_libevdev_uinput)
	ZEND_PARSE_PARAMETERS_END();

	u = phpev_uinput(uinput_dev);
	if (EG(exception)) {
		RETURN_THROWS();
	}
	phpev_return_string(return_value, libevdev_uinput_get_devnode(u));
}

ZEND_FUNCTION(libevdev_uinput_write_event)
{
	zval *uinput_dev;
	zend_long type, code, value;
	unsigned int type_u, code_u;
	int value_i;
	struct libevdev_uinput *u;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_OBJECT_OF_CLASS(uinput_dev, phpev_ce_libevdev_uinput)
		Z_PARAM_LONG(type)
		Z_PARAM_LONG(code)
		Z_PARAM_LONG(value)
	ZEND_PARSE_PARAMETERS_END();

	u = phpev_uinput(uinput_dev);
	if (EG(exception) || !phpev_u32(type, 2, &type_u) || !phpev_u32(code, 3, &code_u) || !phpev_i32(value, 4, &value_i)) {
		RETURN_THROWS();
	}
	RETURN_LONG(libevdev_uinput_write_event(u, type_u, code_u, value_i));
}
