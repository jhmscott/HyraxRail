## Overview

The battery percentage is available on desktop Linux via the `/sys/class/power_supply/BAT0/capacity` pseudo file. Reading this file provides the battery capacity in percentage.

## Watcher

Unlike the [[Languages]] config, this is not a true file, and changes to this can be detected via [`QFileSystemWatcher`](https://doc.qt.io/qt-6/qfilesystemwatcher.html) . We can listen for [[udev]] events, but this only provides a signal when the power state changes (i.e. starts or stops charging), not when the remaining percentage changes. There is a D-Bus object for the battery, but according to this [StackOverflow](https://stackoverflow.com/questions/38360089/monitor-battery-status-on-linux) it only supports manual polling, not signalling. 

## Timer

Given none of the explored watcher options seem to pan out, the only option left is unfortunately a timer. With this we can regularly poll the battery file to see if the value changed.