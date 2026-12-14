---
okf_version: "0.2"
---

# ext-evdev

1:1 PHP bindings of libevdev at the 1.13.0 API. Version 0.11.0. Linux only.

# API

* [Bindings](api/bindings.md) — Functions, handles, the value structs and constants by stub, and the three functions that are not bound.

# Architecture

* [Handles](architecture/handles.md) — Identity table, the copies of `input_event` and `input_absinfo`, and the NULL-handle refusal.

# Runbooks

* [Build, install, test](runbooks/build.md) — libevdev from the distribution, release and probe builds.
* [Adding a binding](runbooks/adding-a-binding.md) — Stub, gen_stub, one C file per stub, `config.m4`, coverage.
