# librenderdoc - Frame-capture graphics debugger C++ library

This is a `build2` package for the [RenderDoc](https://renderdoc.org) C++
library. It captures and replays frames from Vulkan, OpenGL, D3D11, and D3D12
applications. The `qrenderdoc` UI is not packaged.


## Usage

To start using `librenderdoc` in your project, add the following `depends`
value to your `manifest`, adjusting the version constraint as appropriate:

```
depends: librenderdoc ^1.45.0
```

Then import the library in your `buildfile`:

```
import libs = librenderdoc%lib{renderdoc}
```

Include the public header as `<renderdoc_app.h>`. The header typedefs
`pRENDERDOC_GetAPI` and does not declare `RENDERDOC_GetAPI`. Linking
consumers that want the exported symbol must declare it themselves.


### Vulkan capture layer registration

When the shared library is built, the Vulkan capture-layer manifest is
installed to `etc/vulkan/implicit_layer.d/renderdoc_capture.json` under
`config.install.root`. The Vulkan loader only finds it there if it scans that
directory, for example `/etc/vulkan/implicit_layer.d/` on Linux and macOS. On
Windows it reads implicit layers from the registry instead. In all other cases
either add the directory to `VK_ADD_IMPLICIT_LAYER_PATH` or register the layer
with `renderdoccmd` (see its `PACKAGE-README.md`).


## Importable targets

This package provides the following importable targets:

```
lib{renderdoc}
json{renderdoc_capture}
```

`lib{renderdoc}` is the capture/replay library. As in upstream, the replay
headers are not installed. A final release uses upstream's unversioned names
(`librenderdoc.so`, `librenderdoc.dylib`, `renderdoc.dll`), which is how
applications find the loaded module. It provides the following metadata:

```
[path]   librenderdoc.layer_json
[uint64] librenderdoc.api_version.major
[uint64] librenderdoc.api_version.minor
[uint64] librenderdoc.api_version.patch
[bool]   librenderdoc.xlib
[bool]   librenderdoc.xcb
[bool]   librenderdoc.wayland
```

`librenderdoc.layer_json` is the path of the Vulkan capture-layer manifest,
`librenderdoc.api_version.*` is the in-application API version, and the others
tell which Linux windowing systems are enabled.

`json{renderdoc_capture}` is the manifest in the build tree. It cannot be
imported from an installed `librenderdoc`, so prefer the metadata.

On macOS the library requires Clang, since GCC does not support Objective-C
blocks. On Windows it requires the MSVC toolset and is only available as a
shared library.

The following upstream features are not available: OpenGL ES and EGL on Linux,
the NVIDIA PerfKit counters (the license does not permit redistribution), and
D3D12On7 (D3D12 on Windows 7).

The library uses stock `libglslang` instead of upstream's modified copy. The
modification, a base for automatically assigned shader input/output locations
(`TShader::setIOLocationBase()`), is emulated in
`src/3rdparty/glslang/glslang/Public/ShaderLang.h` with the same result.

Besides RenderDoc's own MIT license, the package contains the Source Code Pro
font (OFL-1.1), which is embedded in the library, and the Superluminal API and
FreeBSD ELF headers (BSD-2-Clause).


## Configuration variables

This package provides the following configuration variables:

```
[bool] config.librenderdoc.vulkan  ?= true
[bool] config.librenderdoc.gl      ?= ($cxx.target.class != 'windows')
[bool] config.librenderdoc.metal   ?= false
[bool] config.librenderdoc.d3d11   ?= ($cxx.target.class == 'windows')
[bool] config.librenderdoc.d3d12   ?= ($cxx.target.class == 'windows')
[bool] config.librenderdoc.nvperf  ?= (x86_64 && (windows || linux))
[bool] config.librenderdoc.xlib    ?= [null]
[bool] config.librenderdoc.xcb     ?= [null]
[bool] config.librenderdoc.wayland ?= false
```

The first five enable capture and replay for the corresponding graphics API.
Metal can only be enabled on macOS, and D3D11 and D3D12 only on Windows.
Upstream does not list Metal as supported and disables it by default.

On Linux, OpenGL requires Xlib and the system's OpenGL library (`libgl-dev` on
Debian). Without them, set `config.librenderdoc.gl=false`.

`config.librenderdoc.nvperf` enables the NVIDIA performance counters, which need
`libnvperf`. It downloads NVIDIA's Nsight Perf SDK when built.

The last three control the Linux windowing systems. If unset, the system is
enabled if its libraries are found, `false` disables it, and `true` requires it.
On Debian the libraries are `libx11-dev` for Xlib, `libxcb1-dev` and
`libxcb-keysyms1-dev` for XCB, and `libwayland-dev` for Wayland. For libraries
outside the compiler's default search paths, add their directory with
`config.cc.loptions=-L<dir>`. As in upstream, Wayland is experimental, disabled
by default, and cannot be combined with OpenGL without EGL, so it requires
`config.librenderdoc.gl=false`.
