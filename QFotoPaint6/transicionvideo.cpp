#include "transicionvideo.h"
#include "ui_transicionvideo.h"
#include "imagenes.h" // acceder a las imágenes abiertas en FotoPaint
#include "video.h"        // genera la transición de vídeo
#include <QFileDialog>     // Ventana para elegir dónde guardar el vídeo
#include <QMessageBox>     // Mensajes de aviso y confirmación
#include <QDialogButtonBox> // Acceso a los botones
#include <QPushButton>     // controlar el botón OK

TransicionVideo::TransicionVideo(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::TransicionVideo)
{
    ui->setupUi(this);
    // Desconectamos el comportamiento automático de aceptación
    // Así podremos validar y generar el vídeo antes de cerrar
    disconnect(ui->buttonBox, &QDialogButtonBox::accepted,
               this, &QDialog::accept);

    // Conectamos el botón OK con nuestra función de generación
    connect(ui->buttonBox, &QDialogButtonBox::accepted,
            this, &TransicionVideo::generarVideo);
    // Recorremos las posiciones donde FotoPaint guarda sus imágenes
    for (int i = 0; i < MAX_VENTANAS; i++)
    {
        // Solo nos interesan las posiciones que contienen una imagen abierta
        if (foto[i].usada)
        {
            // Convertimos el nombre de la imagen de UTF-8 a QString
            QString nombre = QString::fromStdString(foto[i].nombre);

            // Añadimos la imagen al desplegable de imagen inicial
            // Guardamos también su posición real dentro del array foto
            ui->comboImagenInicial->addItem(nombre, i);

            // Añadimos la misma imagen al desplegable de imagen final
            ui->comboImagenFinal->addItem(nombre, i);
        }
    }

    // Si hay al menos dos imágenes, seleccionamos la segunda como destino
    if (ui->comboImagenFinal->count() >= 2)
    {
        ui->comboImagenFinal->setCurrentIndex(1);
    }
}
// Genera el vídeo utilizando las opciones seleccionadas en el diálogo.
void TransicionVideo::generarVideo()
{
    // Recuperamos la posición seleccionada en el desplegable inicial.
    int indiceInicial = ui->comboImagenInicial->currentIndex();

    // Recuperamos la posición seleccionada en el desplegable final.
    int indiceFinal = ui->comboImagenFinal->currentIndex();

    // Comprobamos que hay dos selecciones válidas.
    if (indiceInicial < 0 || indiceFinal < 0)
    {
        QMessageBox::warning(
            this,
            "Transición entre imágenes",
            "Debes seleccionar dos imágenes."
            );
        return;
    }

    // Recuperamos el índice real de cada imagen en el array foto.
    int fotoInicial = ui->comboImagenInicial->currentData().toInt();
    int fotoFinal = ui->comboImagenFinal->currentData().toInt();

    // Impedimos seleccionar la misma imagen como origen y destino.
    if (fotoInicial == fotoFinal)
    {
        QMessageBox::warning(
            this,
            "Transición entre imágenes",
            "Debes seleccionar dos imágenes diferentes."
            );
        return;
    }

    // Abrimos el diálogo de Windows para elegir el archivo de salida.
    QString nombre = QFileDialog::getSaveFileName(
        this,
        "Guardar transición de vídeo",
        "",
        "Vídeo AVI (*.avi)"
        );

    // Si el usuario cancela, mantenemos abierto el diálogo.
    if (nombre.isEmpty())
        return;

    // Añadimos la extensión si el usuario no la ha escrito.
    if (!nombre.endsWith(".avi", Qt::CaseInsensitive))
        nombre += ".avi";

    // Obtenemos el número de fotogramas.
    int frames = ui->spinFrames->value();

    // Obtenemos los fotogramas por segundo.
    double fps = ui->spinFPS->value();

    // Obtenemos el tipo de transición seleccionado.
    int tipo = ui->comboTransicion->currentIndex();

    // Comprobamos si el usuario quiere ver una previsualización.
    bool preview = ui->checkPreview->isChecked();

    // Llamamos a la función de procesamiento de OpenCV.
    bool correcto = generar_transicion_video(
        fotoInicial,
        fotoFinal,
        nombre.toStdString(),
        frames,
        fps,
        tipo,
        preview
        );

    // Si la generación ha fallado, mostramos un aviso.
    if (!correcto)
    {
        QMessageBox::warning(
            this,
            "Error al generar vídeo",
            "No se ha podido generar el archivo de vídeo."
            );
        return;
    }

    // Informamos al usuario de que el vídeo está guardado.
    QMessageBox::information(
        this,
        "Transición completada",
        "El vídeo se ha generado correctamente:\n" + nombre
        );

    // Cerramos el diálogo indicando que la operación terminó bien.
    accept();
}
TransicionVideo::~TransicionVideo()
{
    delete ui;
}
