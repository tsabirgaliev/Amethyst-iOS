# LWJGL 3.4.3 iOS natives (for Minecraft 26.4)

Minecraft 26.4 is compiled against LWJGL 3.4.3 and calls
`MemoryUtil.ngetPageSize()` plus the libffi "call plan" API. The LWJGL 3.3.3
and 3.4.1 natives bundled with Amethyst do not have those symbols, so 26.4
failed with `Failed to locate library: liblwjgl.dylib` /
`UnsatisfiedLinkError: ngetPageSize`.

Built here with:

- base: `AngelAuraMC/lwjgl3` branch `wip/rebase_3.4.1`
- merged: upstream tag `3.4.3`
- libffi: **3.8.0** (the call-plan API was added in libffi 3.7)
- `ci_build_ios.bash` changes:
  - `LIBFFI_VERSION=3.8.0`
  - `-Dbuild.type=release/3.4.3`
  - `-Dbinding.sdl=true`
  - set `IPHONEOS_DEPLOYMENT_TARGET=15.0` (Xcode 27 minimum)
  - comment out the iOS simulator libffi generator targets
- built with Xcode 27.2 / iOS 26.5 SDK, `JAVA8_HOME` + JDK 25

The resulting dylibs (device iOS arm64; the app's `payload` step retags them
for the simulator and signs them) were copied to
`Natives/resources/Frameworks/lwjgl34/`:

```
liblwjgl.dylib
liblwjgl_opengl.dylib
liblwjgl_stb.dylib
liblwjgl_tinyfd.dylib
liblwjgl_vma.dylib
liblwjgl_nanovg.dylib
liblwjgl_msdfgen.dylib
libfreetype.dylib
libshaderc.dylib
libspirv-cross.dylib   (from bin/libs/native/.../spvc)
libSDL3.dylib          (kept from the Amethyst SDL3 build, not the macOS one)
libSDL3BridgeReg.dylib (Amethyst SDL3Bridge JNI registration, see sdl3_bridge_reg.c)
```

## Minecraft 26.4 status after this

The launcher now starts Java 25, loads LWJGL 3.4.3, initializes SDL, selects
the graphics backend and reaches `Minecraft` construction.

On the iOS Simulator, both 26.4 backends are blocked:

- **Vulkan (default):** Minecraft's `RenderPearl` Vulkan backend creates a
  MoltenVK instance. The simulator's `MTLSimDevice
  minimumTextureBufferAlignmentForPixelFormat:` asserts and the process dies
  in `Metal`/`libMoltenVK.dylib`.
- **OpenGL (forced with `--graphicsBackend opengl`):**
  `SDL_GL_CreateContext` fails because the simulator has no
  "OpenGL ES 3.3" context.

Real iPad hardware (GLES 3.2, working MoltenVK) needs testing; the simulator
cannot validate either backend. This is now a graphics-backend issue, not a
missing-runtime one.

### MoltenVK update attempt

MoltenVK 1.4.2 (latest, iOS arm64 from Khronos) was retagged for the simulator
and substituted for the bundled build. It fails at the same
`MTLSimDevice minimumTextureBufferAlignmentForPixelFormat:` assertion, so the
simulator's Metal driver—not the MoltenVK version—is the blocker.
