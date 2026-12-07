#include "textoconsombra.h"
#include "ui_textoconsombra.h"

// Accedemos a las imágenes abiertas en FotoPaint.
#include "imagenes.h"

// Componentes de Qt que necesitamos.
#include <QColorDialog>
#include <QMessageBox>
#include <QDialogButtonBox>
#include <QPushButton>
#include <QPainter>
#include <QImage>
#include <QFont>
#include <QMouseEvent>
#include <QResizeEvent>
#include <QLabel>

// Procesamiento de imágenes con OpenCV.
#include <opencv2/imgproc.hpp>

// Utilizamos vector para combinar canales de imagen.
#include <vector>


// ------------------------------------------------------------
// CREA UNA IMAGEN CON EL TEXTO Y SU SOMBRA
// ------------------------------------------------------------

// Recibe una imagen y devuelve otra con el efecto aplicado.
// La imagen original no se modifica.
static cv::Mat componerTexto(
    const cv::Mat &original,
    const QString &texto,
    const QFont &fuente,
    const QColor &color,
    const cv::Point &posicion,
    int difuminado)
{
    // Si la imagen está vacía, no podemos procesarla.
    if (original.empty())
        return cv::Mat();

    // Convertimos los píxeles de OpenCV al formato RGB.
    cv::Mat rgb;

    // Imagen normal de tres canales: BGR a RGB.
    if (original.type() == CV_8UC3)
        cv::cvtColor(original, rgb, cv::COLOR_BGR2RGB);

    // Imagen de escala de grises: gris a RGB.
    else if (original.type() == CV_8UC1)
        cv::cvtColor(original, rgb, cv::COLOR_GRAY2RGB);

    // Imagen con transparencia: BGRA a RGB.
    else if (original.type() == CV_8UC4)
        cv::cvtColor(original, rgb, cv::COLOR_BGRA2RGB);

    // Rechazamos otros formatos que no hemos contemplado.
    else
        return cv::Mat();

    // Construimos una QImage con los píxeles RGB.
    QImage imagenQt(
        rgb.data,
        rgb.cols,
        rgb.rows,
        static_cast<qsizetype>(rgb.step),
        QImage::Format_RGB888
        );

    // Convertimos la imagen a un formato que admite transparencia.
    // Esta conversión crea una imagen independiente.
    QImage salida = imagenQt.convertToFormat(
        QImage::Format_ARGB32
        );

    // Si el texto está vacío, devolvemos la imagen sin cambios.
    if (!texto.isEmpty())
    {
        // Creamos una imagen para obtener la máscara del texto.
        QImage mascara(
            salida.size(),
            QImage::Format_ARGB32
            );

        // Inicialmente todos sus píxeles son transparentes.
        mascara.fill(Qt::transparent);

        // Dibujamos las letras en blanco sobre la máscara.
        {
            QPainter pintor(&mascara);

            // Suavizamos los bordes de las letras.
            pintor.setRenderHint(
                QPainter::TextAntialiasing, true
                );

            // Seleccionamos la fuente configurada.
            pintor.setFont(fuente);

            // El texto de la máscara será blanco.
            pintor.setPen(Qt::white);

            // Dibujamos las letras en su posición.
            pintor.drawText(
                posicion.x,
                posicion.y,
                texto
                );
        }

        // Interpretamos los datos de la máscara como cv::Mat.
        cv::Mat mascaraBGRA(
            mascara.height(),
            mascara.width(),
            CV_8UC4,
            mascara.bits(),
            static_cast<size_t>(mascara.bytesPerLine())
            );

        // Extraemos el canal de transparencia.
        cv::Mat mascaraTexto;
        cv::extractChannel(
            mascaraBGRA, mascaraTexto, 3
            );

        // Construimos la matriz de desplazamiento de la sombra.
        // Desplazamos cinco píxeles a la derecha y hacia abajo.
        cv::Mat desplazamiento = (
            cv::Mat_<double>(2, 3)
                << 1, 0, 5,
            0, 1, 5
            );

        // Desplazamos la máscara para colocar la sombra.
        cv::Mat mascaraSombra;

        cv::warpAffine(
            mascaraTexto,
            mascaraSombra,
            desplazamiento,
            mascaraTexto.size(),
            cv::INTER_LINEAR,
            cv::BORDER_CONSTANT,
            cv::Scalar(0)
            );

        // Aplicamos el difuminado si el valor es mayor que cero.
        if (difuminado > 0)
        {
            // GaussianBlur necesita un tamaño de núcleo impar.
            int tam = difuminado * 2 + 1;

            // Difuminamos los bordes de la sombra.
            cv::GaussianBlur(
                mascaraSombra,
                mascaraSombra,
                cv::Size(tam, tam),
                0
                );
        }

        // Limitamos la opacidad de la sombra al 55 %.
        cv::Mat alfaSombra;

        mascaraSombra.convertTo(
            alfaSombra, CV_8U, 0.55
            );

        // Creamos los tres canales negros de la sombra.
        cv::Mat negro = cv::Mat::zeros(
            original.size(),
            CV_8UC1
            );

        // Combinamos los tres canales negros con la transparencia.
        cv::Mat sombraBGRA;

        cv::merge(
            std::vector<cv::Mat>{
                negro, negro, negro, alfaSombra
            },
            sombraBGRA
            );

        // Creamos la imagen Qt que representa la sombra.
        // En Windows, ARGB32 se almacena en memoria como BGRA.
        QImage sombraQt(
            sombraBGRA.data,
            sombraBGRA.cols,
            sombraBGRA.rows,
            static_cast<qsizetype>(sombraBGRA.step),
            QImage::Format_ARGB32
            );

        // Componemos la sombra y las letras sobre la imagen.
        {
            QPainter pintor(&salida);

            // Primero pintamos la sombra semitransparente.
            pintor.drawImage(0, 0, sombraQt);

            // Activamos el suavizado del texto definitivo.
            pintor.setRenderHint(
                QPainter::TextAntialiasing, true
                );

            // Aplicamos la fuente seleccionada.
            pintor.setFont(fuente);

            // Aplicamos el color elegido.
            pintor.setPen(color);

            // Dibujamos las letras por encima de la sombra.
            pintor.drawText(
                posicion.x,
                posicion.y,
                texto
                );
        }
    }

    // Convertimos el resultado al formato RGB de tres canales.
    QImage resultadoRGB = salida.convertToFormat(
        QImage::Format_RGB888
        );

    // Creamos una matriz OpenCV que referencia esos píxeles.
    cv::Mat temporal(
        resultadoRGB.height(),
        resultadoRGB.width(),
        CV_8UC3,
        resultadoRGB.bits(),
        static_cast<size_t>(resultadoRGB.bytesPerLine())
        );

    // Convertimos RGB de Qt a BGR de OpenCV.
    cv::Mat resultado;

    cv::cvtColor(
        temporal,
        resultado,
        cv::COLOR_RGB2BGR
        );

    // Devolvemos el resultado, independiente de la imagen original.
    return resultado;
}


// ------------------------------------------------------------
// CONSTRUCTOR DEL DIÁLOGO
// ------------------------------------------------------------

TextoConSombra::TextoConSombra(
    int numfoto, QWidget *parent)
    : QDialog(parent),
    ui(new Ui::TextoConSombra),
    nfoto(numfoto),
    colorTexto(Qt::white),
    posicion(50, 100)
{
    // Cargamos los controles de Qt Designer.
    ui->setupUi(this);

    // Establecemos el título de la ventana.
    setWindowTitle("Texto con sombra");

    // Configuramos el tamaño permitido para las letras.
    ui->spinTamano->setRange(8, 200);

    // Establecemos el tamaño inicial.
    ui->spinTamano->setValue(48);

    // Evitamos que el número quede cortado.
    ui->spinTamano->setMinimumWidth(80);

    // Centramos el valor dentro del SpinBox.
    ui->spinTamano->setAlignment(Qt::AlignCenter);

    // Colocamos inicialmente el texto en el centro.
    posicion.x = foto[nfoto].img.cols / 2;
    posicion.y = foto[nfoto].img.rows / 2;

    // Configuramos el botón para mostrar el color seleccionado.
    actualizarBotonColor();

    // Centramos la imagen dentro del QLabel.
    ui->labelVistaPrevia->setAlignment(Qt::AlignCenter);

    // Dejamos que el QLabel adapte la imagen sin deformarla.
    ui->labelVistaPrevia->setScaledContents(false);

    // Instalamos un filtro para recibir los clics sobre el QLabel.
    ui->labelVistaPrevia->installEventFilter(this);

    // Asociamos el botón de color con su función.
    connect(
        ui->btnColor,
        &QPushButton::clicked,
        this,
        &TextoConSombra::seleccionarColor
        );

    // Actualizamos la imagen cuando cambia el texto.
    connect(
        ui->editTexto,
        &QLineEdit::textChanged,
        this,
        &TextoConSombra::actualizarVistaPrevia
        );

    // Actualizamos cuando cambia la fuente.
    connect(
        ui->comboFuente,
        &QFontComboBox::currentFontChanged,
        this,
        &TextoConSombra::actualizarVistaPrevia
        );

    // Actualizamos cuando cambia el tamaño.
    connect(
        ui->spinTamano,
        &QSpinBox::valueChanged,
        this,
        &TextoConSombra::actualizarVistaPrevia
        );

    // Actualizamos cuando cambia el difuminado.
    connect(
        ui->sliderSombra,
        &QSlider::valueChanged,
        this,
        &TextoConSombra::actualizarVistaPrevia
        );

    // Actualizamos al activar o desactivar la previsualización.
    connect(
        ui->checkPreviewTexto,
        &QCheckBox::checkStateChanged,
        this,
        &TextoConSombra::actualizarVistaPrevia
        );

    // Evitamos que Qt cierre el diálogo directamente al pulsar OK.
    disconnect(
        ui->buttonBox,
        &QDialogButtonBox::accepted,
        this,
        &QDialog::accept
        );

    // OK ejecutará nuestra función para aplicar el efecto.
    connect(
        ui->buttonBox,
        &QDialogButtonBox::accepted,
        this,
        &TextoConSombra::aplicarTexto
        );

    // Generamos la primera previsualización directamente en Qt.
    actualizarVistaPrevia();
}


// ------------------------------------------------------------
// DESTRUCTOR
// ------------------------------------------------------------

TextoConSombra::~TextoConSombra()
{
    // Liberamos los controles que se crearon mediante setupUi.
    delete ui;
}


// ------------------------------------------------------------
// BOTÓN PARA SELECCIONAR COLOR
// ------------------------------------------------------------

void TextoConSombra::actualizarBotonColor()
{
    // Calculamos aproximadamente el brillo del color.
    int brillo = (
                     colorTexto.red() * 299 +
                     colorTexto.green() * 587 +
                     colorTexto.blue() * 114
                     ) / 1000;

    // Usamos letras blancas sobre fondos oscuros y viceversa.
    QString colorLetra =
        (brillo < 128) ? "white" : "black";

    // Actualizamos la apariencia del botón.
    ui->btnColor->setStyleSheet(
        QString(
            "QPushButton {"
            "background-color: %1;"
            "color: %2;"
            "border: 1px solid gray;"
            "border-radius: 4px;"
            "padding: 4px;"
            "}"
            ).arg(colorTexto.name(), colorLetra)
        );

    // Mantenemos el texto identificativo del botón.
    ui->btnColor->setText("Elegir color...");
}


void TextoConSombra::seleccionarColor()
{
    // Abrimos el selector de colores de Qt.
    QColor nuevo = QColorDialog::getColor(
        colorTexto,
        this,
        "Seleccionar color del texto"
        );

    // Si el usuario cancela, conservamos el color actual.
    if (!nuevo.isValid())
        return;

    // Guardamos el nuevo color.
    colorTexto = nuevo;

    // Actualizamos el botón.
    actualizarBotonColor();

    // Mostramos el nuevo color en la imagen.
    actualizarVistaPrevia();
}


// ------------------------------------------------------------
// PREVISUALIZACIÓN DENTRO DE QT
// ------------------------------------------------------------

void TextoConSombra::actualizarVistaPrevia()
{
    // Si se desactiva la previsualización, mostramos la original.
    bool mostrarEfecto =
        ui->checkPreviewTexto->isChecked();

    // Empezamos con una copia de la imagen original.
    cv::Mat resultado = foto[nfoto].img.clone();

    // Si queremos mostrar el efecto, generamos el texto.
    if (mostrarEfecto)
    {
        // Obtenemos la fuente del formulario.
        QFont fuente = ui->comboFuente->currentFont();

        // Configuramos su tamaño en píxeles.
        fuente.setPixelSize(ui->spinTamano->value());

        // Componemos la imagen con el texto y su sombra.
        resultado = componerTexto(
            foto[nfoto].img,
            ui->editTexto->text(),
            fuente,
            colorTexto,
            posicion,
            ui->sliderSombra->value()
            );
    }

    // Comprobamos que el procesamiento haya funcionado.
    if (resultado.empty())
        return;

    // Convertimos la imagen BGR a RGB para visualizarla en Qt.
    cv::Mat rgb;

    if (resultado.channels() == 3)
        cv::cvtColor(resultado, rgb, cv::COLOR_BGR2RGB);
    else if (resultado.channels() == 1)
        cv::cvtColor(resultado, rgb, cv::COLOR_GRAY2RGB);
    else if (resultado.channels() == 4)
        cv::cvtColor(resultado, rgb, cv::COLOR_BGRA2RGB);
    else
        return;

    // Construimos una QImage a partir de los píxeles.
    QImage imagen(
        rgb.data,
        rgb.cols,
        rgb.rows,
        static_cast<qsizetype>(rgb.step),
        QImage::Format_RGB888
        );

    // QPixmap toma una representación propia de la imagen.
    // Así no depende de la memoria temporal de rgb.
    imagenPrevia = QPixmap::fromImage(imagen.copy());

    // Mostramos la imagen ajustada al espacio disponible.
    mostrarImagenEnLabel();
}


// Escala la imagen sin modificar su relación de aspecto.
void TextoConSombra::mostrarImagenEnLabel()
{
    // No podemos escalar una imagen que todavía no existe.
    if (imagenPrevia.isNull())
        return;

    // Calculamos el área disponible dentro del QLabel.
    QSize espacio = ui->labelVistaPrevia->contentsRect().size();

    // Evitamos escalar cuando el widget no tiene tamaño.
    if (espacio.width() <= 0 || espacio.height() <= 0)
        return;

    // Escalamos manteniendo las proporciones de la fotografía.
    QPixmap ajustada = imagenPrevia.scaled(
        espacio,
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation
        );

    // Mostramos el resultado dentro del QLabel.
    ui->labelVistaPrevia->setPixmap(ajustada);
}


// ------------------------------------------------------------
// POSICIONAR EL TEXTO CON EL RATÓN
// ------------------------------------------------------------

bool TextoConSombra::eventFilter(
    QObject *objeto, QEvent *evento)
{
    // Comprobamos que el evento procede del QLabel de vista previa.
    if (objeto == ui->labelVistaPrevia &&
        evento->type() == QEvent::MouseButtonPress)
    {
        // Convertimos el evento genérico en uno de ratón.
        QMouseEvent *raton =
            static_cast<QMouseEvent *>(evento);

        // Solo respondemos al botón izquierdo.
        if (raton->button() != Qt::LeftButton)
            return false;

        // Recuperamos la imagen que estamos mostrando.
        QPixmap imagenMostrada =
            ui->labelVistaPrevia->pixmap(Qt::ReturnByValue);

        // Si todavía no hay imagen, no hacemos nada.
        if (imagenMostrada.isNull())
            return true;

        // Calculamos los márgenes que deja la imagen al centrarse.
        QRect area = ui->labelVistaPrevia->contentsRect();

        double margenX =
            area.x() +
            (area.width() - imagenMostrada.width()) / 2.0;

        double margenY =
            area.y() +
            (area.height() - imagenMostrada.height()) / 2.0;

        // Convertimos la posición del ratón a coordenadas locales.
        double xLocal = raton->position().x() - margenX;
        double yLocal = raton->position().y() - margenY;

        // Ignoramos clics fuera de la fotografía.
        if (xLocal < 0 || yLocal < 0 ||
            xLocal >= imagenMostrada.width() ||
            yLocal >= imagenMostrada.height())
            return true;

        // Calculamos la relación entre el tamaño real y el mostrado.
        double escalaX =
            double(foto[nfoto].img.cols) / imagenMostrada.width();

        double escalaY =
            double(foto[nfoto].img.rows) / imagenMostrada.height();

        // Convertimos a coordenadas de la imagen original.
        posicion.x = int(xLocal * escalaX);
        posicion.y = int(yLocal * escalaY);

        // Volvemos a dibujar el texto en la nueva posición.
        actualizarVistaPrevia();

        // Indicamos a Qt que ya hemos atendido este evento.
        return true;
    }

    // Dejamos que Qt gestione normalmente los demás eventos.
    return QDialog::eventFilter(objeto, evento);
}


// Actualiza la escala cuando el diálogo cambia de tamaño.
void TextoConSombra::resizeEvent(QResizeEvent *evento)
{
    // Permitimos que QDialog gestione primero el cambio.
    QDialog::resizeEvent(evento);

    // Adaptamos la imagen al nuevo espacio disponible.
    mostrarImagenEnLabel();
}


// ------------------------------------------------------------
// APLICAR EL TEXTO DEFINITIVAMENTE
// ------------------------------------------------------------

void TextoConSombra::aplicarTexto()
{
    // Comprobamos que el campo no esté vacío.
    if (ui->editTexto->text().trimmed().isEmpty())
    {
        QMessageBox::warning(
            this,
            "Texto con sombra",
            "Debes introducir un texto."
            );
        return;
    }

    // Recuperamos la fuente seleccionada.
    QFont fuente = ui->comboFuente->currentFont();

    // Aplicamos el tamaño elegido.
    fuente.setPixelSize(ui->spinTamano->value());

    // Calculamos una nueva imagen con el efecto.
    cv::Mat resultado = componerTexto(
        foto[nfoto].img,
        ui->editTexto->text(),
        fuente,
        colorTexto,
        posicion,
        ui->sliderSombra->value()
        );

    // Si el procesamiento falla, avisamos.
    if (resultado.empty())
    {
        QMessageBox::warning(
            this,
            "Texto con sombra",
            "No se ha podido aplicar el efecto."
            );
        return;
    }

    // Copiamos el resultado a la imagen original de FotoPaint.
    resultado.copyTo(foto[nfoto].img);

    // Indicamos que la imagen tiene modificaciones pendientes.
    foto[nfoto].modificada = true;

    // Actualizamos la ventana de imagen de FotoPaint.
    mostrar(nfoto);

    // Cerramos el diálogo correctamente.
    accept();
}