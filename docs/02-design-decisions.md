# Design decisions

- **Thin main window (delegation over implementation)**: every slot of `MainWindow` only checks that there is a free/active image and then delegates to a dialog or to `imagenes`/`video`. The user interface never contains OpenCV logic, so adding a new operation means adding one dialog triple plus one processing function, without touching the rest of the window.

- **Global fixed-size array of `ventana` structs**: the open images live in `foto[MAX_VENTANAS]` (100 entries) instead of a dynamic collection. Each slot index is also the identifier of the HighGUI window, so lookups are direct `O(1)` accesses with no allocation or reallocation, and `primera_libre()` just scans for the first free entry. The constants `DESP_X_HIJO`/`DESP_Y_HIJO` cascade the dialogs over the main window.

- **Preview/commit with the `guardar` flag**: the processing functions take `bool guardar = false`. The adjustment operations (`ver_brillo_contraste_gama`, `ver_ajuste_rgb`, `ver_ajuste_lineal`, `ver_matiz_sat_lum`, `ver_suavizado`) show the result with `imshow` **without touching** `foto[nfoto].img` (`false`) and `copyTo()` + `modificada = true` (`true`), so `Cancel` only has to call `mostrar(nfoto)` to display the stored image again. `ver_pinchar_estirar` uses the same flag but previews in an auxiliary window (`"Pinchar/estirar"`), `ver_bajorrelieve` uses it to choose between that preview and `crear_nueva()` on the reserved slot, `ver_perspectiva` instead warps the source into the destination image chosen in the dialog, and `media_ponderada` previews with `addWeighted` into a temporary matrix before generating the new image. In every case the stored images are not modified until the user accepts, which gives live preview for free and avoids keeping a backup copy of the whole image while the dialog is open.

- **Callbacks disabled while a dialog is open**: 11 of the 16 dialogs call `activar_callback_fotos(false)` in their constructor and re-enable it in their destructor, so the mouse cannot modify an image in the middle of a preview, and the callback is restored even if the dialog is closed early. The remaining five (`DialogNueva`, `acercade`, `PincharEstirar`, `TextoConSombra`, `TransicionVideo`) leave the callbacks alone.

- **ROI-limited processing in the brush callbacks**: each brush event only processes a square of side `2·(radio+difuminado)+1` centred on the cursor, clipped to the image bounds (the centre is clipped too). The result is written into a `Mat` view that **shares memory** with the original, so there are no intermediate copies and painting stays fluid even on large images. The same clipping technique is used by the `Punto` tool.

- **Soft circular mask instead of a hard circle**: the smoothing tool builds a circular mask of the brush radius, blurs it with the brush blur and blends `smoothed·mask + original·(1−mask)` with `multiply`/`bitwise_not`. The transition between the processed zone and the original is gradual, with no visible circular edge.

- **BGR internally, RGB only at the boundaries**: the clipboard path converts the `QImage` to `Format_RGB888` (dropping alpha/indexed formats), passes `bytesPerLine()` explicitly to the `Mat` constructor (avoiding skewed rows) and then applies `cvtColor` with `COLOR_RGB2BGR`; that call allocates a new matrix, so no dangling pointer remains when the `QImage` is destroyed. Likewise, `split()` yields the blue channel at index 0 and `mean()` returns BGR, which is reordered to display `R, G, B`.

- **Slider/spinbox sync with integer scaling and a single preview call**: sliders work with integers, so the products (range 0–3, two decimals) use a 0–300 slider divided/multiplied by 100, while the sums use −255…255. The spin box only updates the slider, and only the slider slot calls `actualizar()`: Qt does not emit `valueChanged` when the assigned value equals the current one, so the signal chain stops itself and the preview runs exactly once per change, with no loops.

- **Dynamic percentile limits in the linear adjustment**: `actualizar_limites()` enforces `pmin + pmax ≤ 100`, capping each control at `100 − other` from all four slots, so the user cannot ask to discard more than 100% of the pixels between both extremes. The crossing case is still guarded inside `ver_ajuste_lineal` with `M = m + 1` to avoid a division by zero.

- **Rainbow colour as a six-state machine with a global increment**: `color_arcoiris()` keeps a `static` colour and advances one channel per call through six states (green up → red down → blue up → green down → red up → blue down), walking the colour circle from red back to red. The increment is read from the global `incr_arcoiris` (toolbar slider, default 10) at the start of every call, so it takes effect immediately: small increments give smooth gradients, large ones give sharp colour bands.

- **Unified point/rainbow callback**: `cb_punto` gained a `bool arcoiris = false` parameter, so the rainbow tool reuses the whole point drawing path (direct draw without blur, ROI clipping and mask blending with blur) instead of duplicating it; only the colour is chosen at the top of the function.

- **Centralised `actualizar()` in the dialogs**: every control slot reduces to a single call to a private `actualizar()` that reads all the controls and invokes the processing function; the accept slot repeats the same call with `guardar = true`. There is a single source of truth per dialog (used by brightness/contrast, HSL, bas-relief…), so no behaviour can drift between controls.

- **Exclusive checkable actions for the smoothing tool**: `Gaussiana` and `Media` are checkable actions of which exactly one is always checked, and the toolbar button tooltip is updated on each change, so the active mode is visible at a glance without extra state in the UI.

- **Text encoding: UTF-8 for window names, Latin1 for file names**: window names are UTF-8 and file names are converted with `Lt1()`, while dialog output goes back through `QString::fromStdString`, so accents and the `ñ` are displayed correctly both in the OpenCV windows and in the Qt dialogs.

- **Video generation as functions over the window array**: `rotar_video` works on the active image while `generar_transicion_video` takes the two images chosen in the combo boxes; both write the frames with `cv::VideoWriter` (frames and FPS taken from the spin boxes), optionally previewing the result, so the dialog stays free of OpenCV calls and the video logic remains in `video.cpp`.

See [Architecture](01-architecture.md) for how these modules are wired together.
