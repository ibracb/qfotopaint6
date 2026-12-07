//---------------------------------------------------------------------------

#include "video.h"
#include <math.h>
#include "QMessageBox"
#include <cmath>

///////////////////////////////////////////////////////////////////
/////////  VARIABLES GLOBALES PRIVADAS               //////////////
///////////////////////////////////////////////////////////////////

static VideoCapture camara;
// Capturador de cámara usado actualmente

static Mat img_media;
// Imagen media acumulada de la cámara, con profundidad 32F

static int frames_img_media;
// Número de frames que se han acumulado en la media img_media

string FiltroVideo= "Todos los formatos (*.avi *.mpg *.wmv *.mov);;Archivos AVI (*.avi);;Archivos MPG (*.mpg *.mpeg);;Archivos WMV (*.wmv);;Archivos MOV (*.mov);;Otros (*.*)";

///////////////////////////////////////////////////////////////////
/////////  FUNCIONES DE PROCESAMIENTO DE VIDEO       //////////////
///////////////////////////////////////////////////////////////////

void rotar_video (int nfoto, string nombre, int modo, int nframes, int codec, double fps)
{
    assert(nfoto>=0 && nfoto<MAX_VENTANAS && foto[nfoto].usada && !nombre.empty() && nframes>0);
    Mat rotada;
    rotar_angulo(foto[nfoto].img, rotada, 0, 1, modo);
    VideoWriter writer(nombre, codec, fps, rotada.size());
    if (writer.isOpened()) {
        for (int i= 0; i<=nframes; i++) {
            rotar_angulo(foto[nfoto].img, rotada, i*360.0/nframes, 1, modo);
            namedWindow("Imagen a vídeo - Rotación", WINDOW_NORMAL);
            imshow("Imagen a vídeo - Rotación", rotada);
            waitKey(1);
            writer << rotada;
        }
        writer.release();
        destroyWindow("Imagen a vídeo - Rotación");
    }
}

//---------------------------------------------------------------------------

int inic_camara (int numero)
{
    if (camara.isOpened())
        camara.release();
    camara.open(numero);
    if (camara.isOpened()) {
        Mat img;
        namedWindow("Imagen de cámara", WINDOW_NORMAL);
        camara >> img;
        resizeWindow("Imagen de cámara", img.size().width, img.size().height);
        imshow("Imagen de cámara", img);
        return int(1000.0/30);
    }
    else
        return 0;
}

//---------------------------------------------------------------------------

void fin_camara (void)
{
    if (camara.isOpened()) {
        camara.release();
        namedWindow("Imagen de cámara", WINDOW_NORMAL);
        destroyWindow("Imagen de cámara");
    }
    namedWindow("Imagen media", WINDOW_NORMAL);
    destroyWindow("Imagen media");
}

//---------------------------------------------------------------------------

void acumular_media (bool primera)
{
    assert(camara.isOpened());
    Mat frame;
    camara >> frame;
    namedWindow("Imagen de cámara", WINDOW_NORMAL);
    imshow("Imagen de cámara", frame);
    if (primera) {
        frames_img_media= 1;
        frame.convertTo(img_media, CV_32FC3);
    }
    else {
        frames_img_media++;
        Mat frame32F;
        frame.convertTo(frame32F, CV_32FC3);
        img_media= frame32F + img_media;
        img_media.convertTo(frame, CV_8UC3, 1.0/frames_img_media);
    }
    namedWindow("Imagen media", WINDOW_NORMAL);
    imshow("Imagen media", frame);
}

//---------------------------------------------------------------------------

void media_a_nueva (int nfoto)
{
    Mat res(img_media.size(), CV_8UC3);
    img_media.convertTo(res, CV_8UC3, 1.0/frames_img_media);
    crear_nueva (nfoto, res);
}

//---------------------------------------------------------------------------

void mostrar_camara (void)
{
    Mat img;
    camara >> img;
    namedWindow("Imagen de cámara", WINDOW_NORMAL);
    imshow("Imagen de cámara", img);
}

//---------------------------------------------------------------------------

void capturar_de_camara(int nres){
    VideoCapture cap(0);
    if(cap.isOpened()){
        Mat frame;
        int tecla = -1;
        while(cap.read(frame) && ( tecla = waitKey(1)) == -1){
            imshow("Pulse una tecla para capturar (Esc salir)", frame);
        }
        if(!frame.empty() && tecla != 27){
            crear_nueva(nres, frame);
        }
        destroyWindow("Pulse una tecla para capturar (Esc salir)");
    }
    else{
        cerr << "No se ha podido abrir la cámara.";
    }
    cap.release();
}

//---------------------------------------------------------------------------

void callback_suavi(int evento, int x, int y, int flags, void *pt){
    if(evento == EVENT_CLOSE){
        int *pi = (int *) pt;
        *pi = 0;
    }
}

//---------------------------------------------------------------------------

void suavizado_temporal(string nombre){

    VideoCapture cap(0);
    //VideoCapture cap("C:/OpenCV/OpenCV4.10.0G/samples/bin/vtest.avi");

    Mat frame;
    if(!cap.isOpened() || !cap.read(frame)){
        QMessageBox::information(nullptr, "Error al abrir la cámara", "No se ha podido abrir la cámara");
        return;
    }

    Mat media = frame.clone();

    media.convertTo(media, CV_32F);

    //double alfa = 0.99;
    double alfa = 0;

    int alfa_int = 50;
    int seguir = 1;
    int grabando = 0; //controlar estado
    int tecla = -1;
    VideoWriter wri(nombre, VideoWriter::fourcc('M', 'P', 'E', 'G'), 30, frame.size(), true);
    if(!wri.isOpened()){
        QMessageBox::information(nullptr, "Error al crear el vídeo", "No se ha podido crear el archivo de vídeo");
        return;
    }

    namedWindow("Pulse una tecla");
    setMouseCallback("Pulse una tecla", callback_suavi, &seguir);
    createTrackbar("Inercia", "Pulse una tecla", &alfa_int, 100);

    while(cap.read(frame) && seguir){
        tecla = waitKey(1);

        if(tecla == 27){
            break;
        } else if(tecla != -1){
            if(!grabando){
                grabando = 1;
            }
            else{
                break;
            }
        }

        frame.convertTo(frame, CV_32F);
        //media = alfa * media + (1 - alfa) * frame;
        alfa = alfa_int / 100.0;
        addWeighted(media, alfa, frame, 1 - alfa, 0, media);
        Mat res;
        media.convertTo(res, CV_8U);

        if(grabando){
            wri.write(res);
            circle(res, Point(res.cols/2+4, 50+4), 10, CV_RGB(0, 0, 0), -1);
            circle(res, Point(res.cols/2, 50), 10, CV_RGB(255, 0, 0), -1);
        }
        //flip(res, res, 1);
        imshow("Pulse una tecla", res);

    }
    destroyWindow("Pulse una tecla");
    wri.release();
}
bool generar_transicion_video(
    int fotoInicial,
    int fotoFinal,
    const string &nombre,
    int nframes,
    double fps,
    int tipo,
    bool previsualizar)
{
    // Comprobamos que los índices estén dentro del array foto.
    if (fotoInicial < 0 || fotoInicial >= MAX_VENTANAS ||
        fotoFinal < 0 || fotoFinal >= MAX_VENTANAS)
        return false;

    // Comprobamos que ambas imágenes sigan abiertas.
    if (!foto[fotoInicial].usada || !foto[fotoFinal].usada)
        return false;

    // Comprobamos los parámetros básicos del vídeo.
    if (nombre.empty() || nframes < 2 || fps <= 0 ||
        (tipo != 0 && tipo != 1))
        return false;

    // Copiamos las imágenes para no modificar las originales.
    Mat primera = foto[fotoInicial].img.clone();
    Mat segunda = foto[fotoFinal].img.clone();

    // Comprobamos que las imágenes contienen píxeles.
    if (primera.empty() || segunda.empty())
        return false;

    // Convertimos las imágenes en gris a tres canales BGR.
    if (primera.channels() == 1)
        cvtColor(primera, primera, COLOR_GRAY2BGR);

    if (segunda.channels() == 1)
        cvtColor(segunda, segunda, COLOR_GRAY2BGR);

    // Si tienen transparencia, eliminamos el canal alfa.
    if (primera.channels() == 4)
        cvtColor(primera, primera, COLOR_BGRA2BGR);

    if (segunda.channels() == 4)
        cvtColor(segunda, segunda, COLOR_BGRA2BGR);

    // Solo trabajamos con imágenes BGR de 8 bits.
    if (primera.type() != CV_8UC3 ||
        segunda.type() != CV_8UC3)
        return false;

    // Igualamos el tamaño de ambas imágenes.
    // Usamos la primera imagen como referencia.
    resize(segunda, segunda, primera.size());

    // Elegimos el codec MJPG para escribir un archivo AVI.
    int codec = VideoWriter::fourcc('M', 'J', 'P', 'G');

    // Abrimos el archivo de vídeo con los parámetros indicados.
    VideoWriter writer(
        nombre,
        codec,
        fps,
        primera.size(),
        true
        );

    // Si el archivo no puede abrirse, cancelamos la operación.
    if (!writer.isOpened())
        return false;

    // Preparamos una ventana de OpenCV si se solicita.
    if (previsualizar)
        namedWindow("Vista previa - Transicion", WINDOW_NORMAL);

    // Recorremos todos los fotogramas que queremos generar.
    for (int i = 0; i < nframes; i++)
    {
        // Calculamos el progreso entre 0 y 1.
        // El denominador asegura que el último frame tenga t = 1.
        double t = double(i) / (nframes - 1);

        // Almacenamos cuánto debe verse la segunda imagen.
        double alfa = t;

        // Preparamos copias para las transformaciones geométricas.
        Mat imagenA = primera.clone();
        Mat imagenB = segunda.clone();

        // Tipo 0: transición con zoom y mezcla alfa.
        if (tipo == 0)
        {
            // Suavizamos la progresión de la mezcla.
            alfa = t * t * (3.0 - 2.0 * t);

            // La primera imagen aumenta progresivamente.
            double zoomA = 1.0 + 0.18 * t;

            // La segunda empieza ampliada y vuelve a su tamaño.
            double zoomB = 1.0 + 0.18 * (1.0 - t);

            // Calculamos el centro de las imágenes.
            Point2f centro(
                primera.cols / 2.0f,
                primera.rows / 2.0f
                );

            // Obtenemos las matrices de transformación.
            Mat matrizA = getRotationMatrix2D(centro, 0, zoomA);
            Mat matrizB = getRotationMatrix2D(centro, 0, zoomB);

            // Aplicamos el zoom sobre la primera imagen.
            warpAffine(
                primera, imagenA, matrizA, primera.size(),
                INTER_LINEAR, BORDER_REFLECT101
                );

            // Aplicamos el zoom sobre la segunda imagen.
            warpAffine(
                segunda, imagenB, matrizB, segunda.size(),
                INTER_LINEAR, BORDER_REFLECT101
                );
        }

        // Creamos la imagen que contendrá el fotograma.
        Mat resultado;

        // Mezclamos ambas imágenes según el progreso.
        addWeighted(
            imagenA, 1.0 - alfa,
            imagenB, alfa,
            0.0, resultado
            );

        // Escribimos el fotograma en el archivo de vídeo.
        writer.write(resultado);

        // Mostramos el fotograma si está activada la vista previa.
        if (previsualizar)
        {
            imshow("Vista previa - Transicion", resultado);
            waitKey(1);
        }
    }

    // Cerramos el archivo y liberamos el escritor.
    writer.release();

    // Cerramos la ventana de vista previa si fue creada.
    if (previsualizar)
        destroyWindow("Vista previa - Transicion");

    // Indicamos que el procesamiento terminó correctamente.
    return true;
}
//---------------------------------------------------------------------------