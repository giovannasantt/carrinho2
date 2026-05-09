<<<<<<< HEAD
<<<<<<< HEAD
=======
>>>>>>> 3d6fa45b252d6fc7cf3e705be2f17a4530c0aa5d
How to build PlatformIO based project
=====================================

1. [Install PlatformIO Core](https://docs.platformio.org/page/core.html)
2. Download [development platform with examples](https://github.com/platformio/platform-freescalekinetis/archive/develop.zip)
3. Extract ZIP archive
4. Run these commands:

```shell
# Change directory to example
$ cd platform-freescalekinetis/examples/zephyr-blink

# Build project
$ pio run

# Upload firmware
$ pio run --target upload

# Build specific environment
$ pio run -e frdm_k64f

# Upload firmware for the specific environment
$ pio run -e frdm_k64f --target upload

# Clean build files
$ pio run --target clean
```
<<<<<<< HEAD
=======
How to build PlatformIO based project
=====================================

1. [Install PlatformIO Core](https://docs.platformio.org/page/core.html)
2. Download [development platform with examples](https://github.com/platformio/platform-freescalekinetis/archive/develop.zip)
3. Extract ZIP archive
4. Run these commands:

```shell
# Change directory to example
$ cd platform-freescalekinetis/examples/zephyr-blink

# Build project
$ pio run

# Upload firmware
$ pio run --target upload

# Build specific environment
$ pio run -e frdm_k64f

# Upload firmware for the specific environment
$ pio run -e frdm_k64f --target upload

# Clean build files
$ pio run --target clean
```
>>>>>>> 3d6fa45b252d6fc7cf3e705be2f17a4530c0aa5d
=======
>>>>>>> 3d6fa45b252d6fc7cf3e705be2f17a4530c0aa5d
