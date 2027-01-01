## Overview

Qt builds can be automated by github workflows involving the following high level steps:

* Checkout repository
* Install dependencies (OS dependent)
* Install Qt
* Invoke CMake or MSBuild
* Save artefact(s)

## Qt Installation

The [`jurplel/install-qt-action`](https://github.com/jurplel/install-qt-action) can be used to automate installation of Qt and its dependencies on the runner. Most settings are inferred from the host. However, `target` must be set manually, as this is often different when deploying to a mobile version.
