# ZygoGL

My small graphics library for simulations, built on [ZygoCore](https://github.com/ValkaVales/ZygoCore) and GLUT (freeglut). It is what draws my robot-dog simulator [RoboDog_Sim](https://github.com/ValkaVales/RoboDog_Sim) and the RL training view in [TestRobotPPO](https://github.com/ValkaVales/TestRobotPPO).

## What's inside

Everything lives under `src/zygogl/`; `zygogl/zygogl.h` includes the whole library at once.

| Folder | Contents |
|---|---|
| `core/` | window and GL state, colour constants, error checks |
| `camera/` | perspective and orthographic cameras, an orbital camera controller, world scale |
| `draw/` | 3D and 2D drawing, HUD, text, meshes, height-field terrain |
| `input/` | keyboard and mouse handling |
| `debug/` | debug drawing of the ZygoCore physics world, the standard simulation keys (pause, single step, camera modes, exit), a time diagram |

## Building

Visual Studio 2022 (toolset v143), C++20, x64. ZygoGL needs [ZygoCore](https://github.com/ValkaVales/ZygoCore) next to it:

```
git clone https://github.com/ValkaVales/ZygoCore.git
git clone https://github.com/ValkaVales/ZygoGL.git
```

Open `ZygoGL.sln` and build `Debug|x64` or `Release|x64`: the result is the static library `ZygoGL.lib`. It contains only ZygoGL itself; an application links ZygoCore and freeglut too.

## Using it in a project

- Add `..\ZygoGL\src` and `..\ZygoCore\src` to the include directories.
- Add `..\ZygoCore\ZygoCore.vcxproj` and `..\ZygoGL\ZygoGL.vcxproj` to your solution and reference both from your project.
- Add `..\ZygoGL\src\thirdparty\freeglut` to the library directories: the freeglut headers ask the linker for `freeglut.lib` themselves.
- Copy `freeglut.dll` from the same folder next to your executable, for example with a post-build step.

[RoboDog_Sim](https://github.com/ValkaVales/RoboDog_Sim) is a complete example of this setup.

## Third-party code

`src/thirdparty/freeglut/` holds the freeglut headers, import library and DLL. freeglut is Copyright (c) 1999-2000 Pawel W. Olszta and is distributed under an X11-style license; the full notice is at the top of each freeglut header.

## License

My code is licensed under the Apache License, Version 2.0 — see `LICENSE`. Copyright 2026 Oleksii Kharkov.
