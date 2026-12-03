## Overview

GPIO support will be implemented using the [libgpiod](https://github.com/brgl/libgpiod/tree/master?tab=readme-ov-file) library. This was chosen for the following reasons:

* Multi platform support: This is not limited to the raspberry Pi's GPIO, and thus other SBCs will be supported with little to no additional code
* C++ Wrapper: A c++ wrapper library is included, which is much more cohesive with the rest of my code base.