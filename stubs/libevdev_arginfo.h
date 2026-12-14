/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 3cce074b6aaf5845f1f02a1bc284849fa72c42ab */

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_libevdev_new, 0, 0, libevdev, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_new_from_fd, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(1, dev, libevdev, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_free, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_set_log_priority, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, priority, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_get_log_priority, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_grab, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, grab, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_set_fd, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, fd, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_libevdev_change_fd arginfo_libevdev_set_fd

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_get_fd, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_next_event, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, flags, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(1, ev, input_event, 0)
ZEND_END_ARG_INFO()

#define arginfo_libevdev_has_event_pending arginfo_libevdev_get_fd

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_get_name, 0, 1, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_set_name, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_get_phys, 0, 1, IS_STRING, 1)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_set_phys, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, phys, IS_STRING, 1)
ZEND_END_ARG_INFO()

#define arginfo_libevdev_get_uniq arginfo_libevdev_get_phys

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_set_uniq, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, uniq, IS_STRING, 1)
ZEND_END_ARG_INFO()

#define arginfo_libevdev_get_id_product arginfo_libevdev_get_fd

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_set_id_product, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, product_id, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_libevdev_get_id_vendor arginfo_libevdev_get_fd

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_set_id_vendor, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, vendor_id, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_libevdev_get_id_bustype arginfo_libevdev_get_fd

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_set_id_bustype, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, bustype, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_libevdev_get_id_version arginfo_libevdev_get_fd

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_set_id_version, 0, 2, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, version, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_libevdev_get_driver_version arginfo_libevdev_get_fd

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_has_property, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, prop, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_libevdev_enable_property arginfo_libevdev_has_property

#define arginfo_libevdev_disable_property arginfo_libevdev_has_property

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_has_event_type, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_has_event_code, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, code, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_get_abs_minimum, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, code, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_libevdev_get_abs_maximum arginfo_libevdev_get_abs_minimum

#define arginfo_libevdev_get_abs_fuzz arginfo_libevdev_get_abs_minimum

#define arginfo_libevdev_get_abs_flat arginfo_libevdev_get_abs_minimum

#define arginfo_libevdev_get_abs_resolution arginfo_libevdev_get_abs_minimum

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_libevdev_get_abs_info, 0, 2, input_absinfo, 1)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, code, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_libevdev_get_event_value arginfo_libevdev_has_event_code

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_set_event_value, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, code, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_fetch_event_value, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, code, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_get_slot_value, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, slot, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, code, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_set_slot_value, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, slot, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, code, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_fetch_slot_value, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, slot, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, code, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_libevdev_get_num_slots arginfo_libevdev_get_fd

#define arginfo_libevdev_get_current_slot arginfo_libevdev_get_fd

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_set_abs_minimum, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, code, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, val, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_libevdev_set_abs_maximum arginfo_libevdev_set_abs_minimum

#define arginfo_libevdev_set_abs_fuzz arginfo_libevdev_set_abs_minimum

#define arginfo_libevdev_set_abs_flat arginfo_libevdev_set_abs_minimum

#define arginfo_libevdev_set_abs_resolution arginfo_libevdev_set_abs_minimum

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_set_abs_info, 0, 3, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, code, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, abs, input_absinfo, 0)
ZEND_END_ARG_INFO()

#define arginfo_libevdev_enable_event_type arginfo_libevdev_has_event_type

#define arginfo_libevdev_disable_event_type arginfo_libevdev_has_event_type

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_enable_event_code, 0, 4, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, code, IS_LONG, 0)
	ZEND_ARG_OBJ_TYPE_MASK(0, data, input_absinfo, MAY_BE_LONG|MAY_BE_NULL, NULL)
ZEND_END_ARG_INFO()

#define arginfo_libevdev_disable_event_code arginfo_libevdev_has_event_code

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_kernel_set_abs_info, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, code, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, abs, input_absinfo, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_kernel_set_led_value, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, code, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_set_clock_id, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(0, clockid, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_event_is_type, 0, 2, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, ev, input_event, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_event_is_code, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, ev, input_event, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, code, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_event_type_get_name, 0, 1, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, type, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_event_code_get_name, 0, 2, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, type, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, code, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_event_value_get_name, 0, 3, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, type, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, code, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_property_get_name, 0, 1, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, prop, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_event_type_get_max, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_event_type_from_name, 0, 1, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_event_type_from_name_n, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, len, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_event_code_from_name, 0, 2, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_event_code_from_name_n, 0, 3, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, len, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_event_value_from_name, 0, 3, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, code, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_libevdev_event_type_from_code_name arginfo_libevdev_event_type_from_name

#define arginfo_libevdev_event_type_from_code_name_n arginfo_libevdev_event_type_from_name_n

#define arginfo_libevdev_event_code_from_code_name arginfo_libevdev_event_type_from_name

#define arginfo_libevdev_event_code_from_code_name_n arginfo_libevdev_event_type_from_name_n

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_event_value_from_name_n, 0, 4, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, type, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, code, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, len, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_libevdev_property_from_name arginfo_libevdev_event_type_from_name

#define arginfo_libevdev_property_from_name_n arginfo_libevdev_event_type_from_name_n

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_libevdev_get_repeat, 0, 3, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, dev, libevdev, 0)
	ZEND_ARG_TYPE_INFO(1, delay, IS_LONG, 1)
	ZEND_ARG_TYPE_INFO(1, period, IS_LONG, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_libevdev___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_libevdev_pointer arginfo_libevdev_get_log_priority

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_libevdev_fromPointer, 0, 1, IS_STATIC, 0)
	ZEND_ARG_TYPE_INFO(0, pointer, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_FUNCTION(libevdev_new);
ZEND_FUNCTION(libevdev_new_from_fd);
ZEND_FUNCTION(libevdev_free);
ZEND_FUNCTION(libevdev_set_log_priority);
ZEND_FUNCTION(libevdev_get_log_priority);
ZEND_FUNCTION(libevdev_grab);
ZEND_FUNCTION(libevdev_set_fd);
ZEND_FUNCTION(libevdev_change_fd);
ZEND_FUNCTION(libevdev_get_fd);
ZEND_FUNCTION(libevdev_next_event);
ZEND_FUNCTION(libevdev_has_event_pending);
ZEND_FUNCTION(libevdev_get_name);
ZEND_FUNCTION(libevdev_set_name);
ZEND_FUNCTION(libevdev_get_phys);
ZEND_FUNCTION(libevdev_set_phys);
ZEND_FUNCTION(libevdev_get_uniq);
ZEND_FUNCTION(libevdev_set_uniq);
ZEND_FUNCTION(libevdev_get_id_product);
ZEND_FUNCTION(libevdev_set_id_product);
ZEND_FUNCTION(libevdev_get_id_vendor);
ZEND_FUNCTION(libevdev_set_id_vendor);
ZEND_FUNCTION(libevdev_get_id_bustype);
ZEND_FUNCTION(libevdev_set_id_bustype);
ZEND_FUNCTION(libevdev_get_id_version);
ZEND_FUNCTION(libevdev_set_id_version);
ZEND_FUNCTION(libevdev_get_driver_version);
ZEND_FUNCTION(libevdev_has_property);
ZEND_FUNCTION(libevdev_enable_property);
ZEND_FUNCTION(libevdev_disable_property);
ZEND_FUNCTION(libevdev_has_event_type);
ZEND_FUNCTION(libevdev_has_event_code);
ZEND_FUNCTION(libevdev_get_abs_minimum);
ZEND_FUNCTION(libevdev_get_abs_maximum);
ZEND_FUNCTION(libevdev_get_abs_fuzz);
ZEND_FUNCTION(libevdev_get_abs_flat);
ZEND_FUNCTION(libevdev_get_abs_resolution);
ZEND_FUNCTION(libevdev_get_abs_info);
ZEND_FUNCTION(libevdev_get_event_value);
ZEND_FUNCTION(libevdev_set_event_value);
ZEND_FUNCTION(libevdev_fetch_event_value);
ZEND_FUNCTION(libevdev_get_slot_value);
ZEND_FUNCTION(libevdev_set_slot_value);
ZEND_FUNCTION(libevdev_fetch_slot_value);
ZEND_FUNCTION(libevdev_get_num_slots);
ZEND_FUNCTION(libevdev_get_current_slot);
ZEND_FUNCTION(libevdev_set_abs_minimum);
ZEND_FUNCTION(libevdev_set_abs_maximum);
ZEND_FUNCTION(libevdev_set_abs_fuzz);
ZEND_FUNCTION(libevdev_set_abs_flat);
ZEND_FUNCTION(libevdev_set_abs_resolution);
ZEND_FUNCTION(libevdev_set_abs_info);
ZEND_FUNCTION(libevdev_enable_event_type);
ZEND_FUNCTION(libevdev_disable_event_type);
ZEND_FUNCTION(libevdev_enable_event_code);
ZEND_FUNCTION(libevdev_disable_event_code);
ZEND_FUNCTION(libevdev_kernel_set_abs_info);
ZEND_FUNCTION(libevdev_kernel_set_led_value);
ZEND_FUNCTION(libevdev_set_clock_id);
ZEND_FUNCTION(libevdev_event_is_type);
ZEND_FUNCTION(libevdev_event_is_code);
ZEND_FUNCTION(libevdev_event_type_get_name);
ZEND_FUNCTION(libevdev_event_code_get_name);
ZEND_FUNCTION(libevdev_event_value_get_name);
ZEND_FUNCTION(libevdev_property_get_name);
ZEND_FUNCTION(libevdev_event_type_get_max);
ZEND_FUNCTION(libevdev_event_type_from_name);
ZEND_FUNCTION(libevdev_event_type_from_name_n);
ZEND_FUNCTION(libevdev_event_code_from_name);
ZEND_FUNCTION(libevdev_event_code_from_name_n);
ZEND_FUNCTION(libevdev_event_value_from_name);
ZEND_FUNCTION(libevdev_event_type_from_code_name);
ZEND_FUNCTION(libevdev_event_type_from_code_name_n);
ZEND_FUNCTION(libevdev_event_code_from_code_name);
ZEND_FUNCTION(libevdev_event_code_from_code_name_n);
ZEND_FUNCTION(libevdev_event_value_from_name_n);
ZEND_FUNCTION(libevdev_property_from_name);
ZEND_FUNCTION(libevdev_property_from_name_n);
ZEND_FUNCTION(libevdev_get_repeat);
ZEND_METHOD(libevdev, __construct);
ZEND_METHOD(libevdev, pointer);
ZEND_METHOD(libevdev, fromPointer);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(libevdev_new, arginfo_libevdev_new)
	ZEND_FE(libevdev_new_from_fd, arginfo_libevdev_new_from_fd)
	ZEND_FE(libevdev_free, arginfo_libevdev_free)
	ZEND_FE(libevdev_set_log_priority, arginfo_libevdev_set_log_priority)
	ZEND_FE(libevdev_get_log_priority, arginfo_libevdev_get_log_priority)
	ZEND_FE(libevdev_grab, arginfo_libevdev_grab)
	ZEND_FE(libevdev_set_fd, arginfo_libevdev_set_fd)
	ZEND_FE(libevdev_change_fd, arginfo_libevdev_change_fd)
	ZEND_FE(libevdev_get_fd, arginfo_libevdev_get_fd)
	ZEND_FE(libevdev_next_event, arginfo_libevdev_next_event)
	ZEND_FE(libevdev_has_event_pending, arginfo_libevdev_has_event_pending)
	ZEND_FE(libevdev_get_name, arginfo_libevdev_get_name)
	ZEND_FE(libevdev_set_name, arginfo_libevdev_set_name)
	ZEND_FE(libevdev_get_phys, arginfo_libevdev_get_phys)
	ZEND_FE(libevdev_set_phys, arginfo_libevdev_set_phys)
	ZEND_FE(libevdev_get_uniq, arginfo_libevdev_get_uniq)
	ZEND_FE(libevdev_set_uniq, arginfo_libevdev_set_uniq)
	ZEND_FE(libevdev_get_id_product, arginfo_libevdev_get_id_product)
	ZEND_FE(libevdev_set_id_product, arginfo_libevdev_set_id_product)
	ZEND_FE(libevdev_get_id_vendor, arginfo_libevdev_get_id_vendor)
	ZEND_FE(libevdev_set_id_vendor, arginfo_libevdev_set_id_vendor)
	ZEND_FE(libevdev_get_id_bustype, arginfo_libevdev_get_id_bustype)
	ZEND_FE(libevdev_set_id_bustype, arginfo_libevdev_set_id_bustype)
	ZEND_FE(libevdev_get_id_version, arginfo_libevdev_get_id_version)
	ZEND_FE(libevdev_set_id_version, arginfo_libevdev_set_id_version)
	ZEND_FE(libevdev_get_driver_version, arginfo_libevdev_get_driver_version)
	ZEND_FE(libevdev_has_property, arginfo_libevdev_has_property)
	ZEND_FE(libevdev_enable_property, arginfo_libevdev_enable_property)
	ZEND_FE(libevdev_disable_property, arginfo_libevdev_disable_property)
	ZEND_FE(libevdev_has_event_type, arginfo_libevdev_has_event_type)
	ZEND_FE(libevdev_has_event_code, arginfo_libevdev_has_event_code)
	ZEND_FE(libevdev_get_abs_minimum, arginfo_libevdev_get_abs_minimum)
	ZEND_FE(libevdev_get_abs_maximum, arginfo_libevdev_get_abs_maximum)
	ZEND_FE(libevdev_get_abs_fuzz, arginfo_libevdev_get_abs_fuzz)
	ZEND_FE(libevdev_get_abs_flat, arginfo_libevdev_get_abs_flat)
	ZEND_FE(libevdev_get_abs_resolution, arginfo_libevdev_get_abs_resolution)
	ZEND_FE(libevdev_get_abs_info, arginfo_libevdev_get_abs_info)
	ZEND_FE(libevdev_get_event_value, arginfo_libevdev_get_event_value)
	ZEND_FE(libevdev_set_event_value, arginfo_libevdev_set_event_value)
	ZEND_FE(libevdev_fetch_event_value, arginfo_libevdev_fetch_event_value)
	ZEND_FE(libevdev_get_slot_value, arginfo_libevdev_get_slot_value)
	ZEND_FE(libevdev_set_slot_value, arginfo_libevdev_set_slot_value)
	ZEND_FE(libevdev_fetch_slot_value, arginfo_libevdev_fetch_slot_value)
	ZEND_FE(libevdev_get_num_slots, arginfo_libevdev_get_num_slots)
	ZEND_FE(libevdev_get_current_slot, arginfo_libevdev_get_current_slot)
	ZEND_FE(libevdev_set_abs_minimum, arginfo_libevdev_set_abs_minimum)
	ZEND_FE(libevdev_set_abs_maximum, arginfo_libevdev_set_abs_maximum)
	ZEND_FE(libevdev_set_abs_fuzz, arginfo_libevdev_set_abs_fuzz)
	ZEND_FE(libevdev_set_abs_flat, arginfo_libevdev_set_abs_flat)
	ZEND_FE(libevdev_set_abs_resolution, arginfo_libevdev_set_abs_resolution)
	ZEND_FE(libevdev_set_abs_info, arginfo_libevdev_set_abs_info)
	ZEND_FE(libevdev_enable_event_type, arginfo_libevdev_enable_event_type)
	ZEND_FE(libevdev_disable_event_type, arginfo_libevdev_disable_event_type)
	ZEND_FE(libevdev_enable_event_code, arginfo_libevdev_enable_event_code)
	ZEND_FE(libevdev_disable_event_code, arginfo_libevdev_disable_event_code)
	ZEND_FE(libevdev_kernel_set_abs_info, arginfo_libevdev_kernel_set_abs_info)
	ZEND_FE(libevdev_kernel_set_led_value, arginfo_libevdev_kernel_set_led_value)
	ZEND_FE(libevdev_set_clock_id, arginfo_libevdev_set_clock_id)
	ZEND_FE(libevdev_event_is_type, arginfo_libevdev_event_is_type)
	ZEND_FE(libevdev_event_is_code, arginfo_libevdev_event_is_code)
	ZEND_FE(libevdev_event_type_get_name, arginfo_libevdev_event_type_get_name)
	ZEND_FE(libevdev_event_code_get_name, arginfo_libevdev_event_code_get_name)
	ZEND_FE(libevdev_event_value_get_name, arginfo_libevdev_event_value_get_name)
	ZEND_FE(libevdev_property_get_name, arginfo_libevdev_property_get_name)
	ZEND_FE(libevdev_event_type_get_max, arginfo_libevdev_event_type_get_max)
	ZEND_FE(libevdev_event_type_from_name, arginfo_libevdev_event_type_from_name)
	ZEND_FE(libevdev_event_type_from_name_n, arginfo_libevdev_event_type_from_name_n)
	ZEND_FE(libevdev_event_code_from_name, arginfo_libevdev_event_code_from_name)
	ZEND_FE(libevdev_event_code_from_name_n, arginfo_libevdev_event_code_from_name_n)
	ZEND_FE(libevdev_event_value_from_name, arginfo_libevdev_event_value_from_name)
	ZEND_FE(libevdev_event_type_from_code_name, arginfo_libevdev_event_type_from_code_name)
	ZEND_FE(libevdev_event_type_from_code_name_n, arginfo_libevdev_event_type_from_code_name_n)
	ZEND_FE(libevdev_event_code_from_code_name, arginfo_libevdev_event_code_from_code_name)
	ZEND_FE(libevdev_event_code_from_code_name_n, arginfo_libevdev_event_code_from_code_name_n)
	ZEND_FE(libevdev_event_value_from_name_n, arginfo_libevdev_event_value_from_name_n)
	ZEND_FE(libevdev_property_from_name, arginfo_libevdev_property_from_name)
	ZEND_FE(libevdev_property_from_name_n, arginfo_libevdev_property_from_name_n)
	ZEND_FE(libevdev_get_repeat, arginfo_libevdev_get_repeat)
	ZEND_FE_END
};

static const zend_function_entry class_libevdev_methods[] = {
	ZEND_ME(libevdev, __construct, arginfo_class_libevdev___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(libevdev, pointer, arginfo_class_libevdev_pointer, ZEND_ACC_PUBLIC)
	ZEND_ME(libevdev, fromPointer, arginfo_class_libevdev_fromPointer, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static void register_libevdev_symbols(int module_number)
{
	REGISTER_LONG_CONSTANT("LIBEVDEV_READ_FLAG_SYNC", LIBEVDEV_READ_FLAG_SYNC, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("LIBEVDEV_READ_FLAG_NORMAL", LIBEVDEV_READ_FLAG_NORMAL, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("LIBEVDEV_READ_FLAG_FORCE_SYNC", LIBEVDEV_READ_FLAG_FORCE_SYNC, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("LIBEVDEV_READ_FLAG_BLOCKING", LIBEVDEV_READ_FLAG_BLOCKING, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("LIBEVDEV_LOG_ERROR", LIBEVDEV_LOG_ERROR, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("LIBEVDEV_LOG_INFO", LIBEVDEV_LOG_INFO, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("LIBEVDEV_LOG_DEBUG", LIBEVDEV_LOG_DEBUG, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("LIBEVDEV_GRAB", LIBEVDEV_GRAB, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("LIBEVDEV_UNGRAB", LIBEVDEV_UNGRAB, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("LIBEVDEV_READ_STATUS_SUCCESS", LIBEVDEV_READ_STATUS_SUCCESS, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("LIBEVDEV_READ_STATUS_SYNC", LIBEVDEV_READ_STATUS_SYNC, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("LIBEVDEV_LED_ON", LIBEVDEV_LED_ON, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("LIBEVDEV_LED_OFF", LIBEVDEV_LED_OFF, CONST_PERSISTENT);
}

static zend_class_entry *register_class_libevdev(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "libevdev", class_libevdev_methods);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	return class_entry;
}

static zend_class_entry *register_class_timeval(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "timeval", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_tv_sec_default_value;
	ZVAL_LONG(&property_tv_sec_default_value, 0);
	zend_string *property_tv_sec_name = zend_string_init("tv_sec", sizeof("tv_sec") - 1, 1);
	zend_declare_typed_property(class_entry, property_tv_sec_name, &property_tv_sec_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_tv_sec_name);

	zval property_tv_usec_default_value;
	ZVAL_LONG(&property_tv_usec_default_value, 0);
	zend_string *property_tv_usec_name = zend_string_init("tv_usec", sizeof("tv_usec") - 1, 1);
	zend_declare_typed_property(class_entry, property_tv_usec_name, &property_tv_usec_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_tv_usec_name);

	return class_entry;
}

static zend_class_entry *register_class_input_event(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "input_event", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_time_default_value;
	ZVAL_UNDEF(&property_time_default_value);
	zend_string *property_time_name = zend_string_init("time", sizeof("time") - 1, 1);
	zend_string *property_time_class_timeval = zend_string_init("timeval", sizeof("timeval")-1, 1);
	zend_declare_typed_property(class_entry, property_time_name, &property_time_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_time_class_timeval, 0, 0));
	zend_string_release(property_time_name);

	zval property_type_default_value;
	ZVAL_LONG(&property_type_default_value, 0);
	zend_string *property_type_name = zend_string_init("type", sizeof("type") - 1, 1);
	zend_declare_typed_property(class_entry, property_type_name, &property_type_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_type_name);

	zval property_code_default_value;
	ZVAL_LONG(&property_code_default_value, 0);
	zend_string *property_code_name = zend_string_init("code", sizeof("code") - 1, 1);
	zend_declare_typed_property(class_entry, property_code_name, &property_code_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_code_name);

	zval property_value_default_value;
	ZVAL_LONG(&property_value_default_value, 0);
	zend_string *property_value_name = zend_string_init("value", sizeof("value") - 1, 1);
	zend_declare_typed_property(class_entry, property_value_name, &property_value_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_value_name);

	return class_entry;
}

static zend_class_entry *register_class_input_absinfo(void)
{
	zend_class_entry ce, *class_entry;

	INIT_CLASS_ENTRY(ce, "input_absinfo", NULL);
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL);

	zval property_value_default_value;
	ZVAL_LONG(&property_value_default_value, 0);
	zend_string *property_value_name = zend_string_init("value", sizeof("value") - 1, 1);
	zend_declare_typed_property(class_entry, property_value_name, &property_value_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_value_name);

	zval property_minimum_default_value;
	ZVAL_LONG(&property_minimum_default_value, 0);
	zend_string *property_minimum_name = zend_string_init("minimum", sizeof("minimum") - 1, 1);
	zend_declare_typed_property(class_entry, property_minimum_name, &property_minimum_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_minimum_name);

	zval property_maximum_default_value;
	ZVAL_LONG(&property_maximum_default_value, 0);
	zend_string *property_maximum_name = zend_string_init("maximum", sizeof("maximum") - 1, 1);
	zend_declare_typed_property(class_entry, property_maximum_name, &property_maximum_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_maximum_name);

	zval property_fuzz_default_value;
	ZVAL_LONG(&property_fuzz_default_value, 0);
	zend_string *property_fuzz_name = zend_string_init("fuzz", sizeof("fuzz") - 1, 1);
	zend_declare_typed_property(class_entry, property_fuzz_name, &property_fuzz_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_fuzz_name);

	zval property_flat_default_value;
	ZVAL_LONG(&property_flat_default_value, 0);
	zend_string *property_flat_name = zend_string_init("flat", sizeof("flat") - 1, 1);
	zend_declare_typed_property(class_entry, property_flat_name, &property_flat_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_flat_name);

	zval property_resolution_default_value;
	ZVAL_LONG(&property_resolution_default_value, 0);
	zend_string *property_resolution_name = zend_string_init("resolution", sizeof("resolution") - 1, 1);
	zend_declare_typed_property(class_entry, property_resolution_name, &property_resolution_default_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release(property_resolution_name);

	return class_entry;
}
