# mc_rtc Connect Robot Modules

This repository showcase how to connect two mc_rtc robot module together. 
Goal of this is to be able to attach robot together such that one robot can be considered as an assembly of multiple robots. 


This example is attaching a box to the end effector, please note that any kind of tools, robots or objects can be connected. 


## Dependencies 

* UR10 (Please install with [mc-rtc-superbuild](https://github.com/mc-rtc/mc-rtc-superbuild))

## Build the controller 

```bash
git clone https://github.com/ThomasDuvinage/mc_connect_modules.git
cd mc_connect_modules
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_INSTALL_PREFIX={path to your mc_rtc install folder}
make 
make install
```

## Run the controller 

```bash
mc_rtc_ticker -f etc/mc_rtc.yaml
```