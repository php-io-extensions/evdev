#include "runtime.h"

#include <string.h>

typedef struct {
	void *ptr;
	zend_class_entry *ce;
} phpev_box_key;

static zend_object_handlers phpev_struct_handlers;

zend_class_entry *phpev_ce_libevdev;
zend_class_entry *phpev_ce_libevdev_uinput;
zend_class_entry *phpev_ce_input_event;
zend_class_entry *phpev_ce_input_absinfo;
zend_class_entry *phpev_ce_timeval;

static zend_object *phpev_create_object(zend_class_entry *ce)
{
	phpev_handle *intern = zend_object_alloc(sizeof(phpev_handle), ce);

	zend_object_std_init(&intern->std, ce);
	object_properties_init(&intern->std, ce);
	intern->std.handlers = ce->default_object_handlers;
	intern->ptr = NULL;

	return &intern->std;
}

static void phpev_forget(phpev_handle *intern)
{
	phpev_box_key key = { intern->ptr, intern->std.ce };

	if (intern->ptr != NULL
		&& zend_hash_str_find_ptr(&PHPEV_G(boxes), (const char *) &key, sizeof(key)) == &intern->std) {
		zend_hash_str_del(&PHPEV_G(boxes), (const char *) &key, sizeof(key));
	}
}

static void phpev_free_object(zend_object *object)
{
	phpev_handle *intern = phpev_handle_from(object);

	phpev_forget(intern);
	intern->ptr = NULL;
	zend_object_std_dtor(object);
}

void phpev_handle_setup_in(zend_object_handlers *h, zend_class_entry *ce)
{
	memcpy(h, zend_get_std_object_handlers(), sizeof(zend_object_handlers));
	h->offset = XtOffsetOf(phpev_handle, std);
	h->free_obj = phpev_free_object;
	h->clone_obj = NULL;
	ce->create_object = phpev_create_object;
	ce->default_object_handlers = h;
	ce->ce_flags |= ZEND_ACC_NOT_SERIALIZABLE | ZEND_ACC_FINAL;
}

void phpev_struct_setup(zend_class_entry *ce)
{
	static bool ready = false;

	if (!ready) {
		memcpy(&phpev_struct_handlers, zend_get_std_object_handlers(), sizeof(zend_object_handlers));
		phpev_struct_handlers.clone_obj = NULL;
		ready = true;
	}
	ce->default_object_handlers = &phpev_struct_handlers;
	ce->ce_flags |= ZEND_ACC_NOT_SERIALIZABLE | ZEND_ACC_FINAL;
}

void phpev_box(zval *rv, void *ptr, zend_class_entry *ce)
{
	phpev_box_key key = { ptr, ce };
	zend_object *existing;

	if (ptr == NULL) {
		ZVAL_NULL(rv);
		return;
	}
	existing = zend_hash_str_find_ptr(&PHPEV_G(boxes), (const char *) &key, sizeof(key));
	if (existing != NULL) {
		ZVAL_OBJ_COPY(rv, existing);
		return;
	}
	object_init_ex(rv, ce);
	phpev_handle_from(Z_OBJ_P(rv))->ptr = ptr;
	zend_hash_str_update_ptr(&PHPEV_G(boxes), (const char *) &key, sizeof(key), Z_OBJ_P(rv));
}

void *phpev_handle_ptr(zval *zv)
{
	return phpev_handle_from(Z_OBJ_P(zv))->ptr;
}

void phpev_released(zend_object *obj)
{
	phpev_handle *intern = phpev_handle_from(obj);

	phpev_forget(intern);
	intern->ptr = NULL;
}

void *phpev_live(zval *zv, uint32_t arg_num)
{
	void *ptr = phpev_handle_ptr(zv);

	if (!PHPEV_PROBE_OFF("libevdev-null-handle") && ptr == NULL) {
		zend_argument_value_error(arg_num, "holds NULL: it was released, or made from address 0"); /* binding:libevdev-null-handle */
	}
	return ptr;
}

bool phpev_i32(zend_long value, uint32_t arg_num, int *out)
{
	if (value < INT_MIN || value > INT_MAX) {
		zend_argument_value_error(arg_num, "must be between %d and %d", INT_MIN, INT_MAX);
		return false;
	}
	*out = (int) value;
	return true;
}

bool phpev_u32(zend_long value, uint32_t arg_num, unsigned int *out)
{
	/* Where a PHP int is 32 bits it holds every unsigned int by its bits, and there is no range to refuse. */
#if SIZEOF_ZEND_LONG > 4
	if (value < 0 || value > (zend_long) UINT_MAX) {
#else
	if (0) {
#endif
		zend_argument_value_error(arg_num, "must be between 0 and %u", UINT_MAX);
		return false;
	}
	*out = (unsigned int) value;
	return true;
}

bool phpev_size(zend_long value, uint32_t arg_num, size_t *out)
{
	if (value < 0) {
		zend_argument_value_error(arg_num, "must be greater than or equal to 0");
		return false;
	}
	*out = (size_t) value;
	return true;
}

static bool phpev_long_field(zval *obj, const char *field, uint32_t arg_num, zend_long *out)
{
	zval *z = zend_read_property(Z_OBJCE_P(obj), Z_OBJ_P(obj), field, strlen(field), 0, NULL);

	if (EG(exception)) {
		return false;
	}
	if (Z_TYPE_P(z) != IS_LONG) {
		zend_argument_type_error(arg_num, "property $%s must be of type int, %s given", field, zend_zval_type_name(z));
		return false;
	}
	*out = Z_LVAL_P(z);
	return true;
}

static void phpev_set_long(zval *obj, const char *field, zend_long value)
{
	zend_update_property_long(Z_OBJCE_P(obj), Z_OBJ_P(obj), field, strlen(field), value);
}

bool phpev_event_in(zval *obj, uint32_t arg_num, struct input_event *ev)
{
	zval *time;
	zend_long sec, usec, type, code, value;

	memset(ev, 0, sizeof(*ev));
	time = zend_read_property(phpev_ce_input_event, Z_OBJ_P(obj), "time", sizeof("time") - 1, 0, NULL);
	if (EG(exception)) {
		return false;
	}
	if (Z_TYPE_P(time) != IS_OBJECT || !instanceof_function(Z_OBJCE_P(time), phpev_ce_timeval)) {
		zend_argument_type_error(arg_num, "property $time must be of type timeval, %s given", zend_zval_type_name(time));
		return false;
	}
	if (!phpev_long_field(time, "tv_sec", arg_num, &sec)
		|| !phpev_long_field(time, "tv_usec", arg_num, &usec)
		|| !phpev_long_field(obj, "type", arg_num, &type)
		|| !phpev_long_field(obj, "code", arg_num, &code)
		|| !phpev_long_field(obj, "value", arg_num, &value)) {
		return false;
	}
	ev->input_event_sec = (time_t) sec;
	ev->input_event_usec = (suseconds_t) usec;
	ev->type = (__u16) type;
	ev->code = (__u16) code;
	ev->value = (__s32) value;
	return true;
}

void phpev_event_write(zval *obj, const struct input_event *ev)
{
	zval time;

	object_init_ex(&time, phpev_ce_timeval);
	phpev_set_long(&time, "tv_sec", (zend_long) ev->input_event_sec);
	phpev_set_long(&time, "tv_usec", (zend_long) ev->input_event_usec);
	zend_update_property(phpev_ce_input_event, Z_OBJ_P(obj), "time", sizeof("time") - 1, &time);
	zval_ptr_dtor(&time);
	phpev_set_long(obj, "type", (zend_long) ev->type);
	phpev_set_long(obj, "code", (zend_long) ev->code);
	phpev_set_long(obj, "value", (zend_long) ev->value);
}

bool phpev_abs_in(zval *obj, uint32_t arg_num, struct input_absinfo *abs)
{
	zend_long value, minimum, maximum, fuzz, flat, resolution;

	memset(abs, 0, sizeof(*abs));
	if (!phpev_long_field(obj, "value", arg_num, &value)
		|| !phpev_long_field(obj, "minimum", arg_num, &minimum)
		|| !phpev_long_field(obj, "maximum", arg_num, &maximum)
		|| !phpev_long_field(obj, "fuzz", arg_num, &fuzz)
		|| !phpev_long_field(obj, "flat", arg_num, &flat)
		|| !phpev_long_field(obj, "resolution", arg_num, &resolution)) {
		return false;
	}
	abs->value = (__s32) value;
	abs->minimum = (__s32) minimum;
	abs->maximum = (__s32) maximum;
	abs->fuzz = (__s32) fuzz;
	abs->flat = (__s32) flat;
	abs->resolution = (__s32) resolution;
	return true;
}

void phpev_abs_out(zval *rv, const struct input_absinfo *abs)
{
	object_init_ex(rv, phpev_ce_input_absinfo);
	phpev_set_long(rv, "value", (zend_long) abs->value);
	phpev_set_long(rv, "minimum", (zend_long) abs->minimum);
	phpev_set_long(rv, "maximum", (zend_long) abs->maximum);
	phpev_set_long(rv, "fuzz", (zend_long) abs->fuzz);
	phpev_set_long(rv, "flat", (zend_long) abs->flat);
	phpev_set_long(rv, "resolution", (zend_long) abs->resolution);
}

zval *phpev_ref(zval *zv)
{
	return Z_ISREF_P(zv) ? Z_REFVAL_P(zv) : zv;
}

zval *phpev_slot_event(zval *zv, uint32_t arg_num)
{
	zval *slot = phpev_ref(zv);

	if (Z_TYPE_P(slot) != IS_OBJECT || !instanceof_function(Z_OBJCE_P(slot), phpev_ce_input_event)) {
		zend_argument_type_error(arg_num, "must be of type input_event, %s given", zend_zval_type_name(slot));
		return NULL;
	}
	return slot;
}

bool phpev_optional_out_int(zval *zv, uint32_t arg_num, int *storage, int **out)
{
	zval *slot = phpev_ref(zv);

	if (Z_TYPE_P(slot) == IS_NULL) {
		*out = NULL;
		return true;
	}
	if (Z_TYPE_P(slot) != IS_LONG) {
		zend_argument_type_error(arg_num, "must be of type ?int, %s given", zend_zval_type_name(slot));
		return false;
	}
	*out = storage;
	return true;
}

void phpev_return_string(zval *return_value, const char *s)
{
	if (s == NULL) {
		ZVAL_NULL(return_value);
		return;
	}
	ZVAL_STRING(return_value, s);
}

#ifdef PHPEV_PROBES
bool phpev_probe_off(const char *id)
{
	const char *off = getenv("PHPEV_PROBE_OFF");

	return off != NULL && strcmp(off, id) == 0;
}
#endif
