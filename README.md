# obs-streamelements-core — versión arreglada (fork)

> **Esto no es el repositorio oficial de StreamElements.** Es una copia (fork) de
> [StreamElements/obs-streamelements-core](https://github.com/StreamElements/obs-streamelements-core)
> compilada para OBS 33.
>
> **El arreglo de este fork ya está en el SE.Live oficial** desde noviembre de 2026. Si lo tienes al día, no necesitas esta versión.
> **Official SE.Live has included an equivalent fix since November 2026.** If yours is up to date, you don't need this fork.

## 🇪🇸 Qué arregla

Con SE.Live instalado, **OBS se quedaba congelado** (sin responder, había que cerrarlo a la fuerza), a veces en mitad de un directo, cuando un lienzo extra, como el **vertical**, usaba transiciones de verdad:

- al activar «usar las transiciones de OBS» en el lienzo vertical;
- al abrir OBS con esa opción ya activada;
- al cambiar de escena muy rápido varias veces seguidas.

**Por qué pasaba:** al cambiar de escena, SE.Live se quedaba «agarrando» la escena actual mientras le pedía a OBS que empezara la transición. Al mismo tiempo, OBS terminaba la transición anterior y necesitaba esa misma escena. Cada uno esperaba al otro y ninguno avanzaba.

**El arreglo:** SE.Live suelta la escena antes de pedirle nada a OBS. El orden de las cosas y el comportamiento son los mismos; solo desaparece la espera infinita. Está en [`streamelements/SEVideoComposition.cpp`](streamelements/SEVideoComposition.cpp). Desde la versión 26.12.16.1181, este fork usa directamente el código oficial, que lo resuelve de la misma manera.

## 🇪🇸 Cómo instalarlo

1. Ten instalado SE.Live normal (la versión oficial) en OBS 33.
2. Descarga **SE.Live-arreglado.zip** de [Releases](../../releases) y descomprímelo.
3. **Cierra OBS.**
4. Abre **Instalar arreglo.exe** y acepta el permiso de administrador. Guarda una copia del original (`.bak`) y pone el arreglo.
5. Abre OBS.

A mano: copia `obs-streamelements-core.dll` (y `.pdb`) donde ya esté ese archivo, en `C:\ProgramData\obs-studio\plugins\obs-streamelements-core\` (SE.Live nuevo) o en `C:\Program Files\obs-studio\obs-plugins\64bit\` (SE.Live antiguo).

Si actualizas SE.Live con su instalador oficial, se vuelve a poner la versión oficial.

## 🇬🇧 In English

**Fixes:** OBS freezing (not crashing) with SE.Live when a custom canvas, such as the vertical one, uses a real transition: when enabling OBS transitions on the vertical canvas, on start-up with that option saved, and when switching scenes quickly. The cause was a lock-order deadlock between the UI thread (`SetCurrentScene` holding the current-scene lock across `obs_transition_start`) and the graphics thread (`transition_stop` → `GetCurrentSceneRef`). The fix releases the lock before calling into libobs.

**Install:** close OBS, unzip **SE.Live-arreglado.zip** ([Releases](../../releases)), run `Instalar arreglo.exe` and start OBS. It backs up the original first. Built for OBS 33 (Windows x64), with crash reporting disabled.

---

*Original README below.*

# obs-streamelements-core

Core SE.Live OBS plugin.

Documentation: **[Architecture](docs/architecture/)** — how the plugin is put
together · **[JavaScript OBS API](docs/api/)** — the `window.host` surface a
page sees · **[Analytics](docs/analytics/)** — every event we report and its
payload. All three are published on GitHub Pages; links and detail in the
three sections below.

# JavaScript OBS API

The host API this plugin exposes to page JavaScript — 217 `window.host` calls,
104 `window` events and methods, and 70 data structures — is documented in
**[`docs/api/`](docs/api/)**, accessible at <a href="https://streamelements.github.io/obs-streamelements-core/api/" target="_blank">https://streamelements.github.io/obs-streamelements-core/api/</a> currently at API version 6.6.

That tree is the source of truth. It replaces `JavaScript OBS API Version
6.6.docx`, which is not in version control; see
[`tools/docx-to-markdown/`](tools/docx-to-markdown/) for how it was converted
and verified.

# Architecture

How the plugin itself is put together — lifecycle, the service container and
the injection rules, the host API bridge, compositions, outputs, UI,
threading, diagnostics, build and testing — is documented in
**[`docs/architecture/`](docs/architecture/)**, published beside the API
reference at <a href="https://streamelements.github.io/obs-streamelements-core/architecture/" target="_blank">https://streamelements.github.io/obs-streamelements-core/architecture/</a>.

Start with [the overview](docs/architecture/README.md); it has a map of the
chapters and a table of where to start by what you are doing.

# Analytics

Every analytics event SE.Live reports — 22 names across three producers, the
plugin, the Windows installer and the Windows uninstaller — and the exact
payload each one carries is documented in
**[`docs/analytics/`](docs/analytics/)**, published beside the other two at
<a href="https://streamelements.github.io/obs-streamelements-core/analytics/" target="_blank">https://streamelements.github.io/obs-streamelements-core/analytics/</a>.

Start with [the overview](docs/analytics/README.md). If you are about to
write a query, read
[Reading the data](docs/analytics/reading-the-data.md) first — it lists the
places where the obvious reading of a field is wrong, and the rates whose
denominator is not what it looks like.

The events land in the SE.Live analytics dashboard: <a href="https://observatory.streamelements.dev/superset/dashboard/p/EwdyM758jQG/" target="_blank">https://observatory.streamelements.dev/superset/dashboard/p/EwdyM758jQG/</a>
(internal, Superset). The docs stop at the wire — what the dashboard does
with the payloads after that is defined there, not here.

# Building locally

This plugin does not build on its own. It is built as part of an obs-studio
tree, and it has a hard dependency on the `obs-browser` plugin being present
as a sibling — `SEBrowserWidget.cpp` includes
`../../obs-browser/panel/browser-panel.hpp` by relative path.

## Layout

```
obs-studio/
├── CMakeUserPresets.json          <- copy of this repo's CMakeUserPresets.json (Windows)
└── plugins/
    ├── CMakeLists.txt             <- must contain: add_obs_plugin(obs-streamelements-core)
    ├── obs-browser/               <- required
    └── obs-streamelements-core/   <- this repo
```

Clone obs-studio with `--recursive` so `obs-browser` comes along. CI pins
obs-studio to tag `32.2.2`, the oldest OBS we support. That is deliberate:
libobs refuses to load a module built against a newer libobs than its own, so
building against the newest OBS makes the artifact inert on every older host.

Register the plugin in the obs-studio tree by adding one line to
`plugins/CMakeLists.txt`:

```cmake
add_obs_plugin(obs-streamelements-core)
```

On OBS 33.0.0 and later the macro is spelled `add_core_module(...)` and the line
must go **before** that file's trailing `set_obs_core_modules()`; the rename
landed in 33.0.0.

## Windows

CMake reads `CMakeUserPresets.json` only from the top-level source directory,
so the preset has to be copied up to the obs-studio root before configuring:

```cmd
copy plugins\obs-streamelements-core\CMakeUserPresets.json CMakeUserPresets.json
cmake --preset=windows-x64-streamelements
msbuild build_x64\obs-studio.sln -p:Configuration=RelWithDebInfo
```

The `windows-x64-streamelements` preset just inherits obs-studio's own
`windows-x64` preset, so configuring with `--preset=windows-x64` works too.

## macOS

`deps/BugSplat.xcframework.zip` must be unpacked first or CMake stops with a
fatal error:

```bash
(cd plugins/obs-streamelements-core/deps && unzip -o BugSplat.xcframework.zip)
cmake --preset=macos -DCMAKE_OSX_ARCHITECTURES=arm64 -B build_macos_arm64
cd build_macos_arm64 && xcodebuild -configuration RelWithDebInfo \
    -scheme obs-streamelements-core \
    -destination "generic/platform=macOS,name=Any Mac"
```

## Notes

- `streamelements/Version.generated.hpp` must define
  `STREAMELEMENTS_PLUGIN_VERSION`. A placeholder is committed so a fresh
  checkout compiles; CI overwrites it with the real build number. Don't edit
  it by hand.
- Don't copy the `-DENABLE_*=OFF` flags out of `.github/workflows/build.yml`.
  CI turns off nearly every OBS feature — including `-DENABLE_UI=OFF` —
  because it only needs the plugin binary as an artifact. For local work you
  want the OBS UI built so there is something to run the plugin in.
- There are no tests. Compiling is the only automated check, alongside
  `CI/check-format.sh`.
- Format only what you changed:
  `clang-format -i -style=file -fallback-style=none <file>`. Do not run
  `formatcode.sh` — it has no exclusions and rewrites all of `deps/` and
  `streamelements/deps/`.

# Release channels status

<a href="https://streamelements.github.io/obs-streamelements-core/status.html" target="_blank">Extended Status Page</a> — every channel on both platforms, with build dates, promotion drift and release notes, read live from the CDN manifests. Source: <a href="docs/status.html">docs/status.html</a>.

# Deployment

1. Make sure RELEASE_NOTES.md reflects the release content of the plug-in since previous release to the public (`latest` release group).

2. Once this repository is built, run the <a href="https://github.com/StreamElements/obs-streamelements-core/actions/workflows/release.yml" target="_blank">Release Signed Binaries</a> action in github.

# Proper deployment order

| From Environment | To Environment | Predicate |
|--- |--- |---
| `signed` | `qa` | none |
| `qa` | `beta` | passes internal and closed beta testing |
| `beta` | `latest` | 2 weeks without serious issues on `beta` |
| `latest` | `stable` | 2 weeks without stability issues on `latest` |

