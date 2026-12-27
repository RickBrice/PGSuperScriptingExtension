# PGSuper Python Scripting Extensions
Experimental features for PGSuper/PGSplice

This project is a sandbox for developing experimental Python scripting features for [BridgeLink](github.com/wsdot/bridgelink) [PGSuper and PGSplice](github.com/wsdot/pgsuper).

## Building

The project is part of the `BridgeLinkCompleteEx` solution, so that it keeps building while PGSuper and the WBFL change. Build `WBFL.sln` first. The project can also be built from its own solution, after BridgeLink.

It is experimental. It isn't part of an installer.

| Needs | Where it is found |
|---|---|
| Python 3.13, 64 bit | `PYTHONDIR`: Python's folder (the one with `include` and `libs`), or its `Lib\site-packages` |
| Boost, with Boost.Python built for that Python as static libraries | `BOOSTDIR`, libraries in `stage\lib`. `BuildBoostPython.bat` builds them |
| Scintilla 3.x header files | `\scintilla\include` on the drive of the source code |

Debug builds use Python's release library too, so Python's debug files aren't needed.

## Running

The build puts `PGSuperScriptingExtension.dll` and `Scripting.Manifest.PGSuper` in `BridgeLink\RegFreeCOM\x64\<configuration>`. PGSuper then loads the extension when a project is opened. PGSplice doesn't load it yet.

`python313.dll` must be on the `PATH`. Without it, the extension can't be loaded.

**Known problem (2026-12-27): keep the extension disabled in PGSuper.** When it is enabled, PGSuper stops responding as soon as a progress window opens: `CProgressDlg::PumpMessage` handles window messages without end. The cause isn't known yet. The floating console window (`CConsole`, created in `CPGSuperScriptingAgent::IntegrateWithUI`) is the first suspect.
