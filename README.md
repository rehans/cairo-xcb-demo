# Cairo XCB Demo

A project demonstrating reference counting peculiarities with Cairo when using the XCB backend.

# Get Started

```sh
git clone https://github.com/rehans/cairo-xcb-demo.git
mkdir build
cd build
cmake -DCMAKE_BUILD_TYPE=Debug ../cairo-xcb-demo
./main
```

The device's ref count is `1`. The function `cairo_device_finish(...)` was not called, leaving the XCB connection "dangling" inside the static connection list of cairo.  

(or use Visual Studio Code for debugging)

# See also

About the same problem:
* https://cairo.cairographics.narkive.com/eXgzeIgH/concerns-regarding-xcb-backend#