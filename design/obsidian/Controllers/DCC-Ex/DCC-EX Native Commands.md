## Overview

This is the main protocol used to communicate between the app and DCC-Ex. The [summary reference](https://dcc-ex.com/reference/software/command-summary-consolidated.html#cab-loco-commands) is available from the DCC-EX site and is the main resource to use while implementing this protocol.

## Transport  Layer

These commands can be sent over serial, bluetooth, ethernet or WiFi. By default, network connections use **TCP** port **2560** by default. This can be changed by setting [`IP_PORT`](https://dcc-ex.com/ex-commandstation/advanced-setup/supported-wifi/wifi-config.html#define-ip-port-2560) in the DCC-Ex's config.h.

Serial connections use a baud rate of **115200**.
