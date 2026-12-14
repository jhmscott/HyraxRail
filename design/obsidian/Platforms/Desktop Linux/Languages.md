## Overview

The [`QLocale::system()`](https://doc.qt.io/qt-6/qlocale.html#system) only ever returns the locale of the app at startup, and thus gives an incorrect value if the system language changes. Furthermore, Qt provides no mechanism for signalling when the system language changes. Thus this must be implemented ourselves using platform specific code.

Desktop Linux stores the current locale information in a config file. The particular config file varies based on the distro and version, but generally follows the same format:

```ini
LANG=en_US.UTF-8
LC_ADDRESS=en_US.UTF-8
LC_MEASUREMENT=en_US.UTF-8
LC_MONETARY=en_US.UTF-8
LC_NAME=en_US.UTF-8
LC_NUMERIC=en_US.UTF-8
LC_PAPER=en_US.UTF-8
LC_TELEPHONE=en_US.UTF-8
LC_TIME=en_US.UTF-8
```

We only care about the `LANG` key for this.

## Config File Location

The location of the config file depends on the distro and version. Some distros have multiple, allowing a hierarchical config (system vs user).

| File                        | Distro(s)                        | Scope  |
| --------------------------- | -------------------------------- | ------ |
| `/etc/locale.conf`          | systemd bases system             | System |
| `/etc/default/locale`       | Older Debian versions            | System |
| `~/.config/plasma-localerc` | KDE based distros (like Kubuntu) | User   |

## Monitoring for changes

Qt provides the [`QFileSystemWatcher`](https://doc.qt.io/qt-6/qfilesystemwatcher.html) which signals when a file or directory changes. This works for the config file as well. However, Linux modifies this file in such a way that removes it from the watcher. See this [StackOverflow](https://stackoverflow.com/questions/18300376/qt-qfilesystemwatcher-signal-filechanged-gets-emited-only-once) for details. Thus when [`QfileSystemWatcherr::fileChanged()`](https://doc.qt.io/qt-6/qfilesystemwatcher.html#fileChanged) is emitted, we need to re-add the config file. 
