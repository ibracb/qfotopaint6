# Architecture

QFotoPaint6 is organised in layers: a thin main window that only dispatches menu actions, a core module that owns the image windows and every image-processing function, a video module, and one dialog per operation. The module diagram below summarises the flow:

```mermaid
flowchart TD
    M[Main] --> W[MainWindow]
    W --> DL[Dialogs<br/>DialogNueva, brillocontraste, TextoConSombra, TransicionVideo, ...]
    W --> IG[imagenes]
    W --> V[video]
    DL --> IG
    DL --> V
    IG --> OC[OpenCV]
    V --> OC
```

- **`Main`**: the entry point; creates the `QApplication` and the `MainWindow`, runs the event loop and releases both on exit.
- **`MainWindow`** ([`mainwindow.h`](../QFotoPaint6/mainwindow.h) / [`mainwindow.cpp`](../QFotoPaint6/mainwindow.cpp)): menus, toolbar and status bar. It has **one slot per menu action or toolbar button** and is deliberately thin: each slot only checks that there is a free/active image (`comprobar_primera_libre`, `foto_activa`) and then delegates to a dialog or to `imagenes`/`video`. It also owns the clipboard conversion (`Nueva desde el portapapeles`) and the close event, which closes every open image and, when the *Preguntar si guardar* option is on, prompts to save each modified one.
- **`imagenes`** ([`imagenes.h`](../QFotoPaint6/imagenes.h) / [`imagenes.cpp`](../QFotoPaint6/imagenes.cpp)): the core of the application, with three responsibilities:
  - **Window management** over the global array `foto[MAX_VENTANAS]`: each entry is a `struct ventana` with the `Mat`, the file/window names, the selected `Rect` ROI and the modified flag (`inic_fotos`, `primera_libre`, `crear_nueva`, `mostrar`, `guardar_foto`, `cerrar_foto`, `foto_activa`, `informacion_imagen`…).
  - **The mouse callback** with all the drawing tools: the global `tipo_herramienta` (`HER_PUNTO`, `HER_LINEA`, `HER_SELECCION`, `HER_RECTANGULO`, `HER_ELIPSE`, `HER_ARCOIRIS`, `HER_SUAVIZADO`) selects which `cb_*` function runs on each mouse event, using the shared brush state (`radio_pincel`, `color_pincel`, `difum_pincel`, `incr_arcoiris`, `tipo_suavizado`).
  - **Every image-processing function** (`ver_brillo_contraste_gama`, `ver_ajuste_rgb`, `ver_ajuste_lineal`, `ver_matiz_sat_lum`, `ver_bajorrelieve`, `ver_pinchar_estirar`, `espectro`, `ver_perspectiva`, `media_ponderada`, `escala_color`, `ver_histograma`, `rotar_angulo`, `rotar_exacto`, `invertir`…). The ones with a `guardar` flag follow the **preview/commit** contract described in [Design decisions](02-design-decisions.md); the rest (`invertir`, `escala_color`, `espectro`, `ver_histograma`, `rotar_exacto`) always write their result to a new image window.
- **`video`** ([`video.h`](../QFotoPaint6/video.h) / [`video.cpp`](../QFotoPaint6/video.cpp)): camera and video operations: camera initialisation and capture (`inic_camara`, `mostrar_camara`, `capturar_de_camara`), average image from the camera (`acumular_media`, `media_a_nueva`), rotation of an image into a video (`rotar_video`), temporal smoothing (`suavizado_temporal`) and generation of a transition video between two images (`generar_transicion_video`). It builds on `imagenes`, so it reuses the same window array.
- **Dialogs** (one `.h/.cpp/.ui` triple per operation): `DialogNueva`, `brillocontraste`, `AjustarRojoVerdeAzul`, `MatSatLum`, `AjusteLineal`, `suavizados`, `mediaponderada`, `Perspectiva`, `PincharEstirar`, `Bajorrelieve`, `TextoConSombra`, `CapturarDeVideo`, `rotaravideo`, `mediadevideo`, `TransicionVideo` and `acercade`. They hold the controls of a single operation and forward them to `imagenes`/`video`, keeping the OpenCV logic out of the user interface.

## Shared state

The modules communicate through a small set of globals declared in [`imagenes.h`](../QFotoPaint6/imagenes.h):

- **`foto[MAX_VENTANAS]`**: all the open image windows (up to 100).
- **`herr_actual`**: the tool currently selected by the toolbar.
- **`radio_pincel`, `color_pincel`, `difum_pincel`**: brush radius, colour and blur (toolbar sliders).
- **`incr_arcoiris`, `tipo_suavizado`**: rainbow speed and smoothing type of the smoothing tool.
- **`preguntar_guardar`**: whether closing a modified image asks to save it first.
- **`callback_inactivo`**: disables the mouse callback while a dialog is previewing an operation.

## Dialog lifecycle

While a dialog is open, the mouse callbacks on the image windows can be disabled: 11 of the 16 dialogs call `activar_callback_fotos(false)` in their constructor and restore it in their destructor, so the drawing tools cannot modify an image while the dialog is active. The **adjustment dialogs** (`brillocontraste`, `AjustarRojoVerdeAzul`, `MatSatLum`, `AjusteLineal`, `suavizados`) additionally preview the operation without touching the stored image, and only commit (or roll back) when the user accepts or cancels:

```mermaid
sequenceDiagram
    participant W as MainWindow
    participant D as Dialog
    participant I as imagenes

    W->>D: open dialog (nfoto)
    D->>I: activar_callback_fotos(false)
    loop controls change
        D->>I: ver_*(nfoto, ..., guardar=false) → preview
    end
    alt accepted (OK)
        D->>I: ver_*(nfoto, ..., guardar=true) → commit + modificada=true
    else rejected (Cancel)
        D->>I: mostrar(nfoto) → restore the stored image
    end
    D->>I: activar_callback_fotos(true)
```

Not every dialog follows that lifecycle:

- **Adjustment dialogs** (`brillocontraste`, `AjustarRojoVerdeAzul`, `MatSatLum`, `AjusteLineal`, `suavizados`): preview in the image's own window; `OK` commits with `guardar = true`, `Cancel` redisplays the stored image with `mostrar()`.
- **Effects with an auxiliary window**: `PincharEstirar` previews in `"Pinchar/estirar"` and commits into the original image with `copyTo()`; `Perspectiva` previews in `"Imagen de origen"`/`"Perspectiva"` and warps the source into the destination image chosen in the dialog; `Bajorrelieve`, `mediaponderada` and `CapturarDeVideo` preview in their own auxiliary window (`"Bajorrelieve"`, `"Media ponderada"`, `"Frame actual"`) and generate a **new image** with `crear_nueva()` on `OK`.
- **`TextoConSombra`**: previews inside its own dialog widget and commits directly into the image with `copyTo()` + `modificada = true`.
- **Video and camera dialogs**: `TransicionVideo` and `rotaravideo` write video files with `QFileDialog::getSaveFileName`, so there is nothing to roll back on `Cancel`; `mediadevideo` instead accumulates a camera average on a timer and stores it into a new image with `media_a_nueva()`.
- **`DialogNueva` and `acercade`**: no preview at all, and they do not touch the callbacks.

See [Design decisions](02-design-decisions.md) for the rationale behind these choices.
