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

### Several changes as one edit

Every change of the project is an edit: it is checked, and it is a step in the Undo list. `Edit` makes one edit of several changes:

```python
pgsuper = BridgeLink.GetPGSuper()
with pgsuper.Edit("Ignore creep and shrinkage"):
    pgsuper.LossParameters.SetIgnoreCreepEffects(True)
    pgsuper.LossParameters.SetIgnoreShrinkageEffects(True)
```

- The project is checked at the end of the block, so the changes can be made in any order.
- If the project refuses the result, or the script raises an exception in the block, all of the changes are put back.
- Results that are read inside the block are from before the edit.

A change or a calculation that isn't possible raises a `RuntimeError` with the message that a user would get. `Edit` was compiled, but not run, because of the problem below.

### The Status Center

```python
for item in pgsuper.Status:
    print(item.Severity, item.Rule, item.Message, [r["ID"] for r in item.Resolutions])
    if item.Rule == "PGS.LiveLoad.RangeOfApplicability":
        item.Resolve("LeverRule")
```

- Some items have resolutions: changes that solve the problem. Which one is right is an engineering decision. `Resolve(resolutionID, values)` applies one, as one step in the Undo list. `values` is a dict with the `Inputs` of the resolution.
- `Remove()` removes information or a warning. An error stays until its cause is corrected.
- `pgsuper.Status` is a new list each time. An item that is gone raises a `RuntimeError`.

This was compiled, but not run, because of the problem below.

### Library entries that differ from the master library

PGSuper asks the user what to do if a project and the master library have an entry with the same name and other values. A script makes that choice before it opens a project:

```python
import BridgeLink
previous = BridgeLink.SetLibraryConflicts(BridgeLink.LibraryConflicts.KeepProject)
```

| Choice | Meaning |
|---|---|
| `KeepProject` | The project keeps its entry under a new name, such as "WSDOT (2)". Its results don't change |
| `UseMaster` | The project uses the master library's entry. Its results can change |
| `Ask` | Ask the user, as without the script |

The choice stays until it is changed. The function returns the choice from before, so a script can put it back. The Status Center lists what happened to the entries. The function was compiled, but not run, because of the problem below.

**Known problem (2026-12-27): keep the extension disabled in PGSuper.** When it is enabled, PGSuper stops responding as soon as a progress window opens: `CProgressDlg::PumpMessage` handles window messages without end. The cause isn't known yet. The floating console window (`CConsole`, created in `CPGSuperScriptingAgent::IntegrateWithUI`) is the first suspect.
