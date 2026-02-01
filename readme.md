# Port of the Waveshare code

Testing
```bash
export PICO_SDK_PATH=../../pico-sdk

mkdir build
cd build

cmake -DPICO_BOARD=pico_w -DPICO_PLATFORM=rp2040 ..

make -j9
```


*To Enable Debug Mode, update `EPD_Test.h`*
```h
++ #define DEBUG 1 // for logging
```