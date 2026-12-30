# PGSuper Python Scripting Extension
Experimental features for PGSuper/PGSplice

This project is a sandbox for developing experimental Python scripting features for [BridgeLink](https://github.com/wsdot/bridgelink) [PGSuper and PGSplice](https://github.com/wsdot/pgsuper).
It embeds a Python interpreter in BridgeLink and provides the `bridgelink` module, written with [pybind11](https://pybind11.readthedocs.io).

## Prerequisites
* The Alternate Route Project (ARP) development environment: WBFL, PGSuper and BridgeLink, built for x64, with `ARPDIR` set.
* Visual Studio with the v145 platform toolset.
* 64-bit Python 3 from [python.org](https://www.python.org) (or any installation with `include\Python.h` and `libs\python3XX.lib`).

## Getting the source
pybind11 is a git submodule, so clone with `--recursive`:

```
git clone --recursive https://github.com/RickBrice/PGSuperScriptingExtension.git
```

If you already cloned without it, run `git submodule update --init`.

## Building
1. Set the `PYTHONDIR` environment variable to your Python installation folder, for example `C:\Python313`.
   It must be a literal path. Restart Visual Studio after setting it.
2. Open `PGSuperScriptingExtension.sln` and build the x64 configuration you need.
   Debug builds use the release Python library, so you don't need a debug build of Python.

The build writes `PGSuperScriptingExtension.dll` and `Scripting.Manifest.PGSuper` to
`%ARPDIR%\BridgeLink\RegFreeCOM\x64\<Configuration>`.

## Running
The extension is built against one Python version (3.13 needs `python313.dll`).
BridgeLink must be able to find that DLL when it loads the extension, so put your Python folder
on `PATH`. Python finds its standard library relative to that DLL.

## Changing the Python version
Nothing in the project names a Python version. Install the new Python, point `PYTHONDIR` at it,
make sure its folder is on `PATH`, and rebuild.

## Using it
```python
import bridgelink

pgsuper = bridgelink.get_pgsuper()
print(pgsuper.version_string)

bridge = pgsuper.bridge
for group in range(bridge.girder_group_count):
    for girder in range(bridge.get_girder_count(group)):
        key = bridgelink.GirderKey(group, girder)
        print(key, bridge.get_girder_length(key))

graph = pgsuper.views.create_graph_view_by_name("Girder Stability")  # returns a StabilityGraph
graph.mode = bridgelink.StabilityGraphMode.HAULING
```

Naming follows Python conventions:
* classes are `CapWords`,
* functions, methods and properties are `snake_case`; getters without arguments and getter/setter pairs are properties,
* enumeration members (Python `enum.Enum`) and constants such as `ALL_GROUPS` are `UPPER_CASE`.

Values are in PGSuper's internal (SI) units.

See the `Macros` folder for examples.

## WBFL types: the `wbfl` package
WBFL's own Python bindings come from [pyWBFL](https://github.com/RickBrice/pyWBFL), the `wbfl` package:
`wbfl.units`, `wbfl.geometry`, `wbfl.cogo` and so on. Scripts can import it inside BridgeLink, and the
`bridgelink` module doesn't register WBFL types itself, so a `wbfl.cogo.Station` or `wbfl.geometry.Point2d`
is the same class everywhere.

In a development setup, build pyWBFL (the same configuration as BridgeLink) next to the other ARP
repositories. The extension adds `%ARPDIR%\pyWBFL\build\x64\<Configuration>` to `sys.path` when it
starts; a `wbfl` package on `PYTHONPATH` takes precedence. pyWBFL must be built against the same WBFL as
BridgeLink, because inside BridgeLink it uses BridgeLink's WBFL DLLs: rebuild it when WBFL changes.

`Macros\TestWBFL.py` checks that it works.

These return WBFL types:
* `pgsuper.strand_geometry`: strand eccentricity and CG as `wbfl.geometry.Point2d`.
* `pgsuper.section_properties.stress_points(...)`: a list of `Point2d`.
* `pgsuper.tendon_geometry`: girder and segment tendon eccentricities as `Point2d`.
* `pgsuper.product_forces`, `pgsuper.combined_forces` and `pgsuper.limit_state_forces`: shears as
  `wbfl.system.SectionValue` (the shear just left and just right of the point of interest). Envelopes are
  `(min, max)` pairs.

Analysis queries take an interval index; `pgsuper.intervals` finds them (`live_load_interval`,
`prestress_release_interval(segment_key)`, ...). See `Macros\TestAnalysisResults.py`.

BridgeLink and pyWBFL must be the same configuration (both Release or both Debug): pybind11 keeps Debug
and Release builds apart, so a Release BridgeLink can't use a Debug pyWBFL's `Point2d`.

## Third-party code
* `extern/pybind11`: pybind11, git submodule (BSD license).
* `extern/scintilla`: headers from Scintilla 4.0.2 (see `extern/scintilla/License.txt`).
* `ScintillaCtrl.*`, `ScintillaDocView.*`: MFC wrappers for Scintilla by PJ Naughter; see the usage terms at the top of each file.
