# libevdev 1.13.0 support

84 of 87 public functions (96.6%). libevdev 1.13.1 declares the same functions.

| Function | Why it is not bound |
| --- | --- |
| `libevdev_set_log_function` | its log callback takes a va_list |
| `libevdev_set_device_log_function` | its log callback takes a va_list |
| `libevdev_kernel_set_led_values` | it is variadic |

The Linux `KEY_*` / `ABS_*` / `EV_*` constants are not copied in. `libevdev_event_type_from_name` and `libevdev_event_code_from_name` resolve them, and an `int` is passed straight through.
