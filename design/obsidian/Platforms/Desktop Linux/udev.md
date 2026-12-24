## Overview

Udev is the device manager for the systemd that manages `/dev` nodes. It provides an interface to enumerate and monitor devices for changes. 

## libuv

[libuv](https://man7.org/linux/man-pages/man3/libudev.3.html) is a C API for the udev manager. This is not reccomended for new projects according to this [StackOverflow](https://stackoverflow.com/questions/78573635/how-to-detect-the-attachment-or-removal-of-storage-device-in-linux). Even if it was, it doesn't provide a mechanism for passing a callback to the monitor.

## sd-device

[sd-device](https://man7.org/linux/man-pages/man3/sd-device.3.html) is the new alternative to libuv. Like libuv, this is a pure C API, but it provides the `sd_device_monitor_start()` function, which takes a callback function.