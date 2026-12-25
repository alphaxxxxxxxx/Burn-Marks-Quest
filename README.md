# Burn Marks

A small standalone Quest mod for Beat Saber **1.40.8_7379**.

It adds a **Floor burn marks** toggle to the in-game Mod Settings menu. When disabled, the mod skips the game's update methods for floor burn marks and their contact sparkles.

## Build

Requirements: QPM, Android NDK, CMake 3.22+, Ninja, and PowerShell 7+.

```powershell
qpm ndk resolve -d
qpm restore
qpm s build
qpm qmod zip
```

The resulting package is `BurnMarks.qmod`.

## Important

This project has not yet been compiled or tested on a headset. The hook signatures and BSML settings-menu API must be confirmed by the first build and in-game test.

Target: Quest standalone, Beat Saber 1.40.8 (build 7379), Scotland2.