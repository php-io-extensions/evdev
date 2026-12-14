/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: ba3853423af2d5a4979d8706f0cf3b35d220ea70 */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_uinput_create_from_device, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, uinput_fd, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(1, uinput_dev, libevdev_uinput, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_uinput_destroy, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, uinput_dev, libevdev_uinput, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_uinput_get_fd, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, uinput_dev, libevdev_uinput, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_uinput_get_syspath, 0, 1, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(0, uinput_dev, libevdev_uinput, 0)
ZEND_END_ARG_INFO()

#define arginfo_libevdev_uinput_get_devnode arginfo_libevdev_uinput_get_syspath

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_uinput_write_event, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, uinput_dev, libevdev_uinput, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, code, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_libevdev_uinput___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_libevdev_uinput_pointer, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_libevdev_uinput_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(libevdev_uinput_create_from_device);
ZEND_FUNCTION(libevdev_uinput_destroy);
ZEND_FUNCTION(libevdev_uinput_get_fd);
ZEND_FUNCTION(libevdev_uinput_get_syspath);
ZEND_FUNCTION(libevdev_uinput_get_devnode);
ZEND_FUNCTION(libevdev_uinput_write_event);
ZEND_METHOD(libevdev_uinput, __construct);
ZEND_METHOD(libevdev_uinput, pointer);
ZEND_METHOD(libevdev_uinput, fromPointer);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(libevdev_uinput_create_from_device, arginfo_libevdev_uinput_create_from_device)
	ZEND_FE(libevdev_uinput_destroy, arginfo_libevdev_uinput_destroy)
	ZEND_FE(libevdev_uinput_get_fd, arginfo_libevdev_uinput_get_fd)
	ZEND_FE(libevdev_uinput_get_syspath, arginfo_libevdev_uinput_get_syspath)
	ZEND_FE(libevdev_uinput_get_devnode, arginfo_libevdev_uinput_get_devnode)
	ZEND_FE(libevdev_uinput_write_event, arginfo_libevdev_uinput_write_event)
	ZEND_FE_END
};

static const zend_function_entry class_libevdev_uinput_methods[] = {
	ZEND_ME(libevdev_uinput, __construct, arginfo_class_libevdev_uinput___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(libevdev_uinput, pointer, arginfo_class_libevdev_uinput_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(libevdev_uinput, fromPointer, arginfo_class_libevdev_uinput_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static void register_uinput_symbols(int module_number)
{
	REGISTER_LONG_CONSTANT("LIBEVDEV_UINPUT_OPEN_MANAGED", LIBEVDEV_UINPUT_OPEN_MANAGED, CONST_PERSISTENT);
}

static zend_class_entry *register_class_libevdev_uinput(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "libevdev_uinput", class_libevdev_uinput_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}
