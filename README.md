# QFotoPaint6

> A desktop application to create, edit and save images, and to generate and process video.

[![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Qt](https://img.shields.io/badge/Qt-6-41CD52?logo=qt&logoColor=white)](https://www.qt.io/)
[![OpenCV](https://img.shields.io/badge/OpenCV-4.10-5C3EE8?logo=opencv&logoColor=white)](https://opencv.org/)

## Overview

QFotoPaint6 is a desktop application for opening, creating, editing and saving images, and for generating and processing video. It implements brush painting, brightness and colour adjustments, histogram manipulation, smoothing filters, geometric and perspective transformations, frequency analysis, and camera/video operations.

## Project structure

```
qfotopaint6/
├── QFotoPaint6/                   # Qt Creator project (source code)
├── docs/                          # Additional documentation
├── .gitattributes                 # Git attributes configuration
├── .gitignore                     # Files and directories ignored by Git
└── README.md                      # Main documentation
```

## Requirements

- [Qt Creator](https://www.qt.io/development/download) with Qt 6 (developed with **Qt 6.11.2**).
- A C++17 compiler.
- [OpenCV 4.10](https://opencv.org/releases/): the include and library paths are configured in [`QFotoPaint6/QFotoPaint6.pro`](QFotoPaint6/QFotoPaint6.pro) and must point to your own OpenCV installation.

## Installation

Clone the repository:

```shell
git clone https://github.com/ibracb/qfotopaint6.git
cd qfotopaint6
```

## Execution

1. Open **Qt Creator**.

2. Open the project file [`QFotoPaint6/QFotoPaint6.pro`](QFotoPaint6/QFotoPaint6.pro).

3. Select the kit (e.g. **Desktop Qt 6.11.2 MinGW 64-bit**).

4. Build and run the project (Ctrl+R in Windows).

## Usage

The main window contains the menus, a toolbar with the drawing tools, three sliders (**brush radius**, **brush blur** and **rainbow increment**) and a status bar that shows the number of open and modified images.

### File (Archivo)

| Action | Description |
| --- | --- |
| `Nueva imagen...` | Create a new blank image. |
| `Abrir imagen...` | Open an image file (JPG, TIF, PNG, WEBP, GIF, BMP…). |
| `Capturar de cámara...` | Capture a frame from a camera. |
| `Capturar de video...` | Capture frames from a video file. |
| `Nueva desde el portapapeles` | Create an image from the system clipboard. |
| `Guardar` / `Guardar como...` | Save the active image. |
| `Cerrar` / `Salir` | Close the active image / exit the application. |

### Edit (Edición)

| Action | Description |
| --- | --- |
| `Seleccionar todo` | Select the whole image as the region of interest (ROI). |
| `Copiar a nueva` | Copy the current ROI to a new image window. |
| `Ver histograma` | Show the histogram of the active image (grayscale, red, green or blue) in a new image window. |
| `Opciones` | Brush colour and whether to ask before saving a modified image. |
| `Ver información` | Show image data: size, depth, channels, memory, ROI, modified state and mean colour. |

### Tools (Herramientas)

| Action | Description |
| --- | --- |
| `Punto` / `Línea` | Paint points or lines with the current brush colour, radius and blur. |
| `Arcoiris` | Paint with colours cycling through the rainbow (adjustable with the increment slider). |
| `Rectángulo` / `Elipse` | Draw rectangle/ellipse outlines with the brush colour and thickness. |
| `Seleccionar` | Select a rectangular ROI with the mouse. |
| `Suavizado` | Blur the area under the cursor: `Gaussiana` or `Media`. |

### Transform (Transformar)

| Action | Description |
| --- | --- |
| `Brillo/Contraste/Gama...` | Adjust brightness, contrast and gamma. |
| `Ajustar rojo/verde/azul...` | Adjust each colour channel independently (`channel·product + sum`). |
| `Matiz/Saturación/Luminosidad...` | Adjust hue, saturation and lightness. |
| `Ajuste lineal del histograma...` | Histogram stretching with minimum and maximum percentiles. |
| `Invertir` | Invert the colours into a new image window. |
| `Rotar 90º / 180º / 270º` | Exact rotations. |
| `Media ponderada...` | Weighted average of two open images. |
| `Escala de color` / `Espectro` | Colour-scale transformation / centred Fourier magnitude spectrum, each generated in a new image window. |
| `Perspectiva...` | Perspective transformation from four point pairs. |

### Effects (Efectos)

| Action | Description |
| --- | --- |
| `Suavizado` | Gaussian, mean or median smoothing of the whole image. |
| `Bajorrelieve...` | Bas-relief effect with adjustable grade, angle, size and texture. |
| `Pinchar/Estirar...` | Pinch/warp transformation around a centre and radius. |
| `Texto con Sombra...` | Add text with font, size, colour, position and a diffuse shadow. |

### Video (Vídeo)

| Action | Description |
| --- | --- |
| `Imagen a vídeo` | `Rotar imagen...` (rotation video) and `Transición entre imágenes...` (cross-fade or zoom + alpha blend between two images). |
| `Vídeo a imagen` | `Imagen media...`: average image accumulated from the camera. |
| `Vídeo a vídeo` | `Suavizado temporal...`: temporal smoothing of a video file. |

### Typical flow example

1. Run the application from Qt Creator and open an image with `Archivo > Abrir imagen...`.
2. Adjust it with `Transformar > Brillo/Contraste/Gama...`, previewing the result live, and press `OK` to apply it (or `Cancel` to keep the original).
3. Retouch a zone with the `Herramientas > Suavizado` brush, using the toolbar sliders to set the radius and blur.
4. Save the result with `Archivo > Guardar como...`.

## Documentation

- [Architecture](docs/01-architecture.md): module diagram and a class-by-class walkthrough.
- [Design decisions](docs/02-design-decisions.md): the rationale behind the window model, the preview/commit pattern and the tool callbacks.

## Academic context

- **Subject:** Computer Graphics
- **Degree:** BSc in Computer Engineering
- **University:** University of Murcia
- **Year:** 2026-2027

## Acknowledgments

- The baseline software was provided by professor **Ginés García Mateos**.
- The logotype was designed by **Antonio Martínez Marín** and **Adrián Pardo Egea**.

## Authors

- **Ibrahim Cherif Barry** - [ibracb](https://github.com/ibracb)
- **Guillermo Cortés Delgado** - [guillecordel](https://github.com/guillecordel)
