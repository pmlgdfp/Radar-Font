# Radar Font as a plug-in

**English** · [Português](README.pt.md)

`Radar-Font.dll` puts the radar letters in the whole EuroScope with nothing to install in Windows. All the code is in [`radar_font.cpp`](radar_font.cpp).

## What it does

1. Loads the font, which is inside the .dll, only for this EuroScope. It has its own name, `Radar Font ES`.
2. When EuroScope, TopSky or Ground Radar ask Windows for the font called `EuroScope`, they get this one. Other fonts stay as they were.
3. When it is unloaded, everything goes back to how it was. It changes no file and no registry value.

## Building it

1. Python 3 with `pip install ziglang`.
2. The file `EuroScopePlugIn.h` (EuroScope plug-in development files) in the folder `plugin/inc`.
3. `bash plugin/build.sh`

`font.h` is `EuroScope.ttf` as numbers, `rt.cpp` has the basic functions that normally come with the compiler, `win32.h` the Windows declarations, and `lib` the list of functions that are used.
