#ifndef TEXTOCONSOMBRA_H
#define TEXTOCONSOMBRA_H

// Clase base de las ventanas de diálogo de Qt.
#include <QDialog>

// Representa los colores que elegimos en la interfaz.
#include <QColor>

// Almacena imágenes que se pueden mostrar en widgets Qt.
#include <QPixmap>

// Permite guardar coordenadas de una imagen.
#include <opencv2/core.hpp>

// Declaramos la interfaz generada a partir del archivo .ui.
namespace Ui {
class TextoConSombra;
}

// Nuestro diálogo hereda las características de QDialog.
class TextoConSombra : public QDialog
{
    // Permite utilizar el sistema de señales y slots de Qt.
    Q_OBJECT

public:

    // Crea el diálogo para editar la imagen indicada.
    explicit TextoConSombra(int numfoto, QWidget *parent = nullptr);

    // Destructor de la clase.
    ~TextoConSombra();

protected:

    // Recibe eventos de los widgets que estemos observando.
    bool eventFilter(QObject *objeto, QEvent *evento) override;

    // Permite actualizar el tamaño de la vista previa.
    void resizeEvent(QResizeEvent *evento) override;

private slots:

    // Abre el selector de colores de Qt.
    void seleccionarColor();

    // Actualiza la imagen que aparece en el diálogo.
    void actualizarVistaPrevia();

    // Aplica definitivamente el efecto.
    void aplicarTexto();

private:

    // Controles definidos en textoconsombra.ui.
    Ui::TextoConSombra *ui;

    // Índice de la imagen seleccionada en FotoPaint.
    int nfoto;

    // Color elegido para el texto.
    QColor colorTexto;

    // Posición del texto en coordenadas de la imagen original.
    cv::Point posicion;

    // Imagen que mostramos en el QLabel.
    QPixmap imagenPrevia;

    // Actualiza la apariencia del botón de color.
    void actualizarBotonColor();

    // Ajusta la imagen al espacio disponible en el QLabel.
    void mostrarImagenEnLabel();
};

#endif // TEXTOCONSOMBRA_H