# renderdoccmd - Frame-capture graphics debugger command-line tool

This is a `build2` package for the [RenderDoc](https://renderdoc.org)
command-line tool. It captures programs, injects the capture library into
running processes, replays and converts captures, and registers the Vulkan
capture layer.


## Usage

To start using `renderdoccmd` in your project, add the following build-time
`depends` value to your `manifest`, adjusting the version constraint as
appropriate:

```
depends: * renderdoccmd ^1.45.0
```

Then import the executable in your `buildfile`:

```
import! renderdoccmd = renderdoccmd%exe{renderdoccmd}
```


### Vulkan capture layer registration

To capture Vulkan applications, the Vulkan loader must be able to find the
capture layer. If it is not installed to a directory that the loader scans,
register it for the current user (Linux and macOS):

```
renderdoccmd vulkanlayer --register --user
```

Or system-wide, which requires administrator privileges and is the only option
on Windows:

```
renderdoccmd vulkanlayer --register --system
```

The registration contains the absolute path of the `librenderdoc` library, so
repeat it if the library is moved.


## Importable targets

This package provides the following importable targets:

```
exe{renderdoccmd}
```

The command-line tool. It has the same compiler requirements as `librenderdoc`:
Clang on macOS and the MSVC toolset on Windows. On Windows, install both
packages to the same location, since `renderdoc.dll` starts `renderdoccmd.exe`
from its own directory for the global capture hook.

On Linux the replay preview window needs both Xlib and XCB to be enabled in
`librenderdoc`. With Xlib enabled, this package also requires `libX11-xcb`
(`libx11-xcb-dev` on Debian).


## Configuration variables

This package provides no configuration variables. The supported graphics APIs
and windowing systems are those enabled in `librenderdoc`.
