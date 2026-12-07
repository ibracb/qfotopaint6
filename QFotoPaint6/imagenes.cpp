//---------------------------------------------------------------------------

#include "imagenes.h"
#include "mainwindow.h"
#include <QApplication>
#include <QMessageBox>
#include <QFileDialog>
#include <assert.h>

///////////////////////////////////////////////////////////////////
/////////  VARIABLES GLOBALES                        //////////////
///////////////////////////////////////////////////////////////////

ventana foto[MAX_VENTANAS];

tipo_herramienta herr_actual= HER_PUNTO;

int radio_pincel= 10;

Scalar color_pincel= CV_RGB(255, 255, 255);

int difum_pincel= 10;

bool preguntar_guardar= false;

bool callback_inactivo= false;

int incr_arcoiris = 10;

int tipo_suavizado = 1;

static int numpos= 0; // Número actual en el orden de posición de las ventanas

///////////////////////////////////////////////////////////////////
/////////  FUNCIONES DE MANEJO DE VENTANAS           //////////////
///////////////////////////////////////////////////////////////////

void callback (int event, int x, int y, int flags, void *_nfoto);

//---------------------------------------------------------------------------

void inic_fotos (void)
{
    for (int i= 0; i<MAX_VENTANAS; i++)
        foto[i].usada= false;
}

//---------------------------------------------------------------------------

void fin_fotos (void)
{
    for (int i= 0; i<MAX_VENTANAS; i++) {
        if (foto[i].usada) {
            destroyWindow(foto[i].nombre);
            foto[i].usada= false;
        }
    }
}

//---------------------------------------------------------------------------

int primera_libre (void)
{
    for (int i= 0; i<MAX_VENTANAS; i++)
        if (!foto[i].usada)
            return i;
    return -1;
}

//---------------------------------------------------------------------------

void escribir_barra_estado (void)
{
    int usadas, modificadas;
    num_fotos(usadas, modificadas);
    w->setStatusBarText(QString::number(usadas)+" fotos abiertas, "+
                        QString::number(modificadas)+" modificadas.");
}

//---------------------------------------------------------------------------

void crear_nueva (int nfoto, int ancho, int alto, Scalar color)
{
    assert(nfoto>=0 && nfoto<MAX_VENTANAS && !foto[nfoto].usada);
    foto[nfoto].nombre= "nueva-"+to_string(nfoto)+".png";
    foto[nfoto].nombref= foto[nfoto].nombre;
    foto[nfoto].img.create(alto, ancho, CV_8UC3);
    foto[nfoto].img=  color;
    namedWindow(foto[nfoto].nombre, WINDOW_NO_POPUP+WINDOW_MOVE_RIGHT);
    foto[nfoto].orden= numpos++;
    imshow(foto[nfoto].nombre, foto[nfoto].img);
    foto[nfoto].usada= true;
    foto[nfoto].modificada= true;
    foto[nfoto].roi= Rect(0, 0, ancho, alto);
    setMouseCallback(foto[nfoto].nombre, callback, reinterpret_cast<void*>(nfoto));
    escribir_barra_estado();
}

//---------------------------------------------------------------------------

void crear_nueva (int nfoto, Mat img)
{
    assert(nfoto>=0 && nfoto<MAX_VENTANAS && !foto[nfoto].usada && !img.empty());
    foto[nfoto].nombre= "nueva-"+to_string(nfoto)+".png";
    foto[nfoto].nombref= foto[nfoto].nombre;
    foto[nfoto].img= img;
    namedWindow(foto[nfoto].nombre, WINDOW_NO_POPUP+WINDOW_MOVE_RIGHT);
    foto[nfoto].orden= numpos++;
    imshow(foto[nfoto].nombre, foto[nfoto].img);
    foto[nfoto].usada= true;
    foto[nfoto].modificada= true;
    foto[nfoto].roi= Rect(0, 0, img.cols, img.rows);
    setMouseCallback(foto[nfoto].nombre, callback, reinterpret_cast<void*>(nfoto));
    escribir_barra_estado();
}

//---------------------------------------------------------------------------

void crear_nueva (int nfoto, string nombre)
{
    assert(nfoto>=0 && nfoto<MAX_VENTANAS && !foto[nfoto].usada);
    foto[nfoto].nombre= nombre;
    foto[nfoto].nombref= Lt1(nombre);
    foto[nfoto].img= imread(foto[nfoto].nombref);
    if (foto[nfoto].img.empty())
        return;
    namedWindow(foto[nfoto].nombre, WINDOW_NO_POPUP+WINDOW_MOVE_RIGHT);
    foto[nfoto].orden= numpos++;
    imshow(foto[nfoto].nombre, foto[nfoto].img);
    foto[nfoto].usada= true;
    foto[nfoto].modificada= false;
    foto[nfoto].roi= Rect(0, 0, foto[nfoto].img.cols, foto[nfoto].img.rows);
    setMouseCallback(foto[nfoto].nombre, callback, reinterpret_cast<void*>(nfoto));
    escribir_barra_estado();
}

//---------------------------------------------------------------------------

void guardar_foto (int nfoto, string nombre)
{
    assert(nfoto>=0 && nfoto<MAX_VENTANAS && foto[nfoto].usada);
    foto[nfoto].modificada= false;
    // 1. Guardar la imagen con el mismo nombre que tiene
    if (nombre=="")
        imwrite(foto[nfoto].nombref, foto[nfoto].img);
    // 2. Guardar la imagen con un nombre distinto al actual
    else {
        imwrite(Lt1(nombre), foto[nfoto].img);
        setWindowTitle(foto[nfoto].nombre, nombre);
    }
    escribir_barra_estado();
}

//---------------------------------------------------------------------------

void cerrar_foto (int nfoto, bool destruir_ventana)
{
    assert(nfoto>=0 && nfoto<MAX_VENTANAS && foto[nfoto].usada);
    if (destruir_ventana)
        destroyWindow(foto[nfoto].nombre);
    foto[nfoto].usada= false;
    escribir_barra_estado();
}

//---------------------------------------------------------------------------

void mostrar (int nfoto)
{
    assert(nfoto>=0 && nfoto<MAX_VENTANAS && foto[nfoto].usada);
    imshow(foto[nfoto].nombre, foto[nfoto].img);
    escribir_barra_estado();
}

//---------------------------------------------------------------------------

int nombre_a_numero (string nombre)
{
    for (int i= 0; i<MAX_VENTANAS; i++)
        if (foto[i].usada && foto[i].nombre==nombre)
            return i;
    return -1;
}

//---------------------------------------------------------------------------

int foto_activa (void)
{
    int maxorden= -1, maxpos= -1;
    for (int i= 0; i<MAX_VENTANAS; i++) {
        if (foto[i].usada && foto[i].orden>maxorden) {
            maxorden= foto[i].orden;
            maxpos= i;
        }
    }
    return maxpos;
}

//---------------------------------------------------------------------------

int num_fotos (int &usadas, int &modificadas)
{
    usadas= 0;
    modificadas= 0;
    for (int i= 0; i<MAX_VENTANAS; i++) {
        if (foto[i].usada) {
            usadas++;
            if (foto[i].modificada)
                modificadas++;
        }
    }
    return usadas;
}

//---------------------------------------------------------------------------

void activar_callback_fotos (bool activo)
{
    callback_inactivo= !activo;
}

///////////////////////////////////////////////////////////////////
/////////  FUNCIONES DEL CALLBACK PRINCIPAL          //////////////
///////////////////////////////////////////////////////////////////

static int downx, downy;
// Posición inicial del ratón al pinchar sobre la imagen actual

//---------------------------------------------------------------------------

void ninguna_accion (int factual, int x, int y)
{
    Mat res= foto[factual].img.clone();
    circle(res, Point(x, y), radio_pincel, CV_RGB(255,255,255), 2, LINE_AA);
    imshow(foto[factual].nombre, res);
}

//---------------------------------------------------------------------------

void cb_close (int factual)
{
    if (foto[factual].usada && !foto[factual].img.empty()) {
        if (foto[factual].modificada && preguntar_guardar) {
            QString cadena= "El archivo " + QString::fromStdString(foto[factual].nombre) +
                    " ha sido modificado.\n¿Desea guardarlo?";
            int resp= QMessageBox::question(w, "Archivo modificado", cadena,
                                            QMessageBox::Yes | QMessageBox::No );
            if (resp==QMessageBox::Yes)
                guardar_foto(factual);
        }
        cerrar_foto(factual, false);
    }
}

//---------------------------------------------------------------------------

Scalar color_arcoiris(){

    static Scalar c = CV_RGB(255, 0, 0);
    static int estado = 0;
    const int incr = incr_arcoiris;

    switch(estado){
    case 0:
        c.val[1] += incr;
        if(c.val[1] >= 255){
            estado++;
        }
        break;
    case 1:
        c.val[2] -= incr;
        if(c.val[2] <= 0){
            estado++;
        }
        break;
    case 2:
        c.val[0] += incr;
        if(c.val[0] >= 255){
            estado++;
        }
        break;
    case 3:
        c.val[1] -= incr;
        if(c.val[1] <= 0){
            estado++;
        }
        break;
    case 4:
        c.val[2] += incr;
        if(c.val[2] >= 255){
            estado++;
        }
        break;
    case 5:
        c.val[0] -= incr;
        if(c.val[0] <= 0){
            estado = 0;
        }
        break;
    }
    return c;
}

//---------------------------------------------------------------------------

void cb_punto (int factual, int x, int y, bool arcoiris = false)
{
    Mat im= foto[factual].img;  // Ojo: esto no es una copia, sino a la misma imagen
    Scalar color;
    if(arcoiris){
        color = color_arcoiris();
    }
    else{
        color = color_pincel;
    }
    if (difum_pincel==0){
        circle(im, Point(x, y), radio_pincel, color, -1, LINE_AA);
    }
    else {
        int tam = radio_pincel + difum_pincel;
        Rect roi(x - tam, y - tam, 2 * tam + 1, 2 * tam + 1);
        int posx = tam, posy = tam;
        if(roi.x < 0){
            roi.width += roi.x;
            posx += roi.x;
            roi.x = 0;
        }
        if(roi.y < 0){
            roi.height += roi.y;
            posy += roi.y;
            roi.y = 0;
        }
        if(roi.x + roi.width > im.cols){
            roi.width = im.cols - roi.x;
        }
        if(roi.y + roi.height > im.rows){
            roi.height = im.rows - roi.y;
        }
        Mat trozo = im(roi);
        Mat res(roi.size(), im.type(), color);
        Mat cop(roi.size(), im.type(), CV_RGB(0,0,0));
        circle(cop, Point(posx, posy), radio_pincel, CV_RGB(255,255,255), -1, LINE_AA);
        blur(cop, cop, Size(difum_pincel*2+1, difum_pincel*2+1));
        multiply(res, cop, res, 1.0/255.0);
        bitwise_not(cop, cop);
        multiply(trozo, cop, trozo, 1.0/255.0);
        trozo = res + trozo;
    }
    imshow(foto[factual].nombre, im);
    foto[factual].modificada= true;
}


//---------------------------------------------------------------------------

void cb_linea (int factual, int x, int y)
{
    Mat im= foto[factual].img;  // Ojo: esto no es una copia, sino a la misma imagen
    if (difum_pincel==0)
        line(im, Point(downx, downy), Point(x,y), color_pincel, radio_pincel*2+1);
    else {
        Mat res(im.size(), im.type(), color_pincel);
        Mat cop(im.size(), im.type(), CV_RGB(0,0,0));
        line(cop, Point(downx, downy), Point(x,y), CV_RGB(255,255,255), radio_pincel*2+1);
        blur(cop, cop, Size(difum_pincel*2+1, difum_pincel*2+1));
        multiply(res, cop, res, 1.0/255.0);
        bitwise_not(cop, cop);
        multiply(im, cop, im, 1.0/255.0);
        im= res + im;
    }
    imshow(foto[factual].nombre, im);
    foto[factual].modificada= true;
}

//---------------------------------------------------------------------------

void cb_rectangulo (int factual, int x, int y)
{
    Mat im= foto[factual].img;  // Ojo: esto no es una copia, sino a la misma imagen
    if (difum_pincel==0)
        rectangle(im, Point(downx, downy), Point(x,y), color_pincel, radio_pincel*2-1);
    else {
        Mat res(im.size(), im.type(), color_pincel);
        Mat cop(im.size(), im.type(), CV_RGB(0,0,0));
        rectangle(cop, Point(downx, downy), Point(x,y), CV_RGB(255,255,255), radio_pincel*2-1);
        blur(cop, cop, Size(difum_pincel*2+1, difum_pincel*2+1));
        multiply(res, cop, res, 1.0/255.0);
        bitwise_not(cop, cop);
        multiply(im, cop, im, 1.0/255.0);
        im= res + im;
    }
    imshow(foto[factual].nombre, im);
    foto[factual].modificada= true;
}

//---------------------------------------------------------------------------

void cb_elipse (int factual, int x, int y)
{
    Mat im= foto[factual].img;  // Ojo: esto no es una copia, sino a la misma imagen
    if (difum_pincel==0)
       ellipse(im, Point(downx, downy), Size(abs(x - downx), abs(y - downy)), 0, 0, 360, color_pincel, radio_pincel*2-1);
    else {
        Mat res(im.size(), im.type(), color_pincel);
        Mat cop(im.size(), im.type(), CV_RGB(0,0,0));
        ellipse(cop, Point(downx, downy), Size(abs(x - downx), abs(y - downy)), 0, 0, 360, CV_RGB(255, 255, 255), radio_pincel*2-1);
        blur(cop, cop, Size(difum_pincel*2+1, difum_pincel*2+1));
        multiply(res, cop, res, 1.0/255.0);
        bitwise_not(cop, cop);
        multiply(im, cop, im, 1.0/255.0);
        im= res + im;
    }
    imshow(foto[factual].nombre, im);
    foto[factual].modificada= true;
}

//---------------------------------------------------------------------------

void cb_ver_linea (int factual, int x, int y)
{
    Mat res= foto[factual].img.clone();
    line(res, Point(downx, downy), Point(x,y), color_pincel, radio_pincel*2+1);
    imshow(foto[factual].nombre, res);
}

//---------------------------------------------------------------------------

void cb_ver_rectangulo (int factual, int x, int y)
{
    Mat res= foto[factual].img.clone();
    rectangle(res, Point(downx, downy), Point(x,y), color_pincel, radio_pincel*2-1);
    imshow(foto[factual].nombre, res);
}

//---------------------------------------------------------------------------

void cb_ver_elipse (int factual, int x, int y)
{
    Mat res= foto[factual].img.clone();
    ellipse(res, Point(downx, downy), Size(abs(x - downx), abs(y - downy)), 0, 0, 360, color_pincel, radio_pincel*2-1);
    imshow(foto[factual].nombre, res);
}

//---------------------------------------------------------------------------

void cb_seleccionar (int factual, int x, int y)
{
    Mat im= foto[factual].img;
    Rect nuevo= Rect(min(downx, x), min(downy, y),
                     max(downx, x)-min(downx, x)+1, max(downy, y)-min(downy, y)+1);
    if (nuevo.x<0)
        nuevo.x= 0;
    if (nuevo.y<0)
        nuevo.y= 0;
    if (nuevo.x+nuevo.width>im.size().width)
        nuevo.width= im.size().width-nuevo.x;
    if (nuevo.y+nuevo.height>im.size().height)
        nuevo.height= im.size().height-nuevo.y;
    foto[factual].roi= nuevo;
}

//---------------------------------------------------------------------------

void cb_ver_seleccion (int factual, int x, int y, bool foto_roi)
{
    Mat res= foto[factual].img.clone();
    Point p1, p2;
    if (foto_roi) {
        p1.x= foto[factual].roi.x;
        p1.y= foto[factual].roi.y;
        p2.x= foto[factual].roi.x+foto[factual].roi.width-1;
        p2.y= foto[factual].roi.y+foto[factual].roi.height-1;
    }
    else {
        p1= Point(downx, downy);
        p2= Point(x, y);
    }
    rectangle(res, p1, p2, CV_RGB(255,foto_roi?0:255,0),2);
    imshow(foto[factual].nombre, res);
}

//---------------------------------------------------------------------------

void cb_ver_suavizado (int factual, int x, int y)
{
    Mat res= foto[factual].img.clone();
    circle(res, Point(x, y), radio_pincel, CV_RGB(255,255,255), 1, LINE_AA);
    imshow(foto[factual].nombre, res);
}

//---------------------------------------------------------------------------

void cb_suavizado (int factual, int x, int y)
{
    Mat im= foto[factual].img;  // Ojo: esto no es una copia, sino a la misma imagen
    int difum= difum_pincel;
    int tam= radio_pincel + difum;
    Rect roi(x - tam, y - tam, 2 * tam + 1, 2 * tam + 1);
    int posx = tam, posy = tam;
    if(roi.x < 0){
        roi.width += roi.x;
        posx += roi.x;
        roi.x = 0;
    }
    if(roi.y < 0){
        roi.height += roi.y;
        posy += roi.y;
        roi.y = 0;
    }
    if(roi.x + roi.width > im.cols){
        roi.width = im.cols - roi.x;
    }
    if(roi.y + roi.height > im.rows){
        roi.height = im.rows - roi.y;
    }
    Mat trozo = im(roi);

    // 1. Versión suavizada del trozo (media o gaussiana, con kernel impar)
    int k= (difum>0? difum: 1) * 2 + 1;
    Mat suav;
    if (tipo_suavizado==1)
        GaussianBlur(trozo, suav, Size(k, k), 0);
    else
        blur(trozo, suav, Size(k, k));

    // 2. Máscara circular difuminada (misma técnica que cb_punto)
    Mat cop(roi.size(), im.type(), CV_RGB(0,0,0));
    circle(cop, Point(posx, posy), radio_pincel, CV_RGB(255,255,255), -1, LINE_AA);
    if (difum>0)
        blur(cop, cop, Size(difum*2+1, difum*2+1));

    // 3. Mezcla: suavizado dentro del círculo, imagen original fuera
    Mat res(roi.size(), im.type());
    multiply(suav, cop, res, 1.0/255.0);
    bitwise_not(cop, cop);
    multiply(trozo, cop, trozo, 1.0/255.0);
    trozo = res + trozo;
    imshow(foto[factual].nombre, im);
    foto[factual].modificada= true;
}

//---------------------------------------------------------------------------

void callback (int event, int x, int y, int flags, void *_nfoto)
{
    int factual= (long long) _nfoto;

    // 1. Eventos y casos especiales
    // 1.1. Evento cerrar ventana
    if (event==EVENT_CLOSE) {
        cb_close(factual);
        return;
    }
    // 1.2. Desactivado el callback al estar ejecutando una herramienta
    if (callback_inactivo) {
        return;
    }
    // 1.3. Evento obtiene el foco
    if (event==EVENT_FOCUS) {
        foto[factual].orden= numpos++;
        return;
    }
    // 1.4. El ratón se sale de la ventana
    if (x<0 || x>=foto[factual].img.size().width || y<0 || y>=foto[factual].img.size().height)
        return;
    // 1.5. Se inicia la pulsación del ratón
    if (event==EVENT_LBUTTONDOWN) {
        downx= x;
        downy= y;
    }

    // 2. Según la herramienta actual
    switch (herr_actual) {

    // 2.1. Herramienta PUNTO
    case HER_PUNTO:
        if (flags==EVENT_FLAG_LBUTTON && event!=EVENT_LBUTTONUP)
            cb_punto(factual, x, y);
        else
            ninguna_accion(factual, x, y);
        break;

    // 2.2. Herramienta ARCOIRIS
    case HER_ARCOIRIS:
        if (flags==EVENT_FLAG_LBUTTON && event!=EVENT_LBUTTONUP)
            cb_punto(factual, x, y, true);
        else
            ninguna_accion(factual, x, y);
        break;


    // 2.3. Herramienta LINEA
    case HER_LINEA:
        if (event==EVENT_LBUTTONUP)
            cb_linea(factual, x, y);
        else if (event==EVENT_MOUSEMOVE && flags==EVENT_FLAG_LBUTTON)
            cb_ver_linea(factual, x, y);
        else
            ninguna_accion(factual, x, y);
        break;

    // 2.4. Herramienta RECTÁNGULO
    case HER_RECTANGULO:
        if (event==EVENT_LBUTTONUP)
            cb_rectangulo(factual, x, y);
        else if (event==EVENT_MOUSEMOVE && flags==EVENT_FLAG_LBUTTON)
            cb_ver_rectangulo(factual, x, y);
        else
            ninguna_accion(factual, x, y);
        break;

    // 2.5. Herramienta ELIPSE
    case HER_ELIPSE:
        if (event==EVENT_LBUTTONUP)
            cb_elipse(factual, x, y);
        else if (event==EVENT_MOUSEMOVE && flags==EVENT_FLAG_LBUTTON)
            cb_ver_elipse(factual, x, y);
        else
            ninguna_accion(factual, x, y);
        break;

    // 2.6. Herramienta SELECCION
    case HER_SELECCION:
        if (event==EVENT_LBUTTONUP)
            cb_seleccionar(factual, x, y);
        else if (event==EVENT_MOUSEMOVE)
            cb_ver_seleccion(factual, x, y, flags!=EVENT_FLAG_LBUTTON);
        break;    

    // 2.7. Herramienta SUAVIZADO
    case HER_SUAVIZADO:
        if (flags==EVENT_FLAG_LBUTTON && event!=EVENT_LBUTTONUP)
            cb_suavizado(factual, x, y);
        else
            cb_ver_suavizado(factual, x, y);
        break;

    }
    escribir_barra_estado();
}


///////////////////////////////////////////////////////////////////
/////////  FUNCIONES DE PROCESAMIENTO DE IMAGENES    //////////////
///////////////////////////////////////////////////////////////////

void invertir (int nfoto, int nres)
{
    Mat img(foto[nfoto].img.size(), foto[nfoto].img.type());
    bitwise_not(foto[nfoto].img, img);
    crear_nueva(nres, img);
}

//---------------------------------------------------------------------------

void rotar_angulo (Mat imagen, Mat &imgRes, double angulo, double escala, int modo)
{
    double w= imagen.size().width, h= imagen.size().height;
    Size sres;
    if (modo==0) {     // Reescalar con proporción al original
        sres.width= int(w*escala);
        sres.height= int(h*escala);
    }
    else if (modo==1)  // Reescalar y ampliar para caber entera
        sres.width= sres.height= int(sqrt(w*w + h*h)*escala);
    else               // Reescalar y recortar para no mostrar borde
        sres.width= sres.height= int(min(w, h)*escala/sqrt(2.0));
    imgRes.create(sres, imagen.type());
    double sa= sin(angulo*M_PI/180), ca= cos(angulo*M_PI/180);
    double cx= -w/2*ca-h/2*sa, cy= w/2*sa-h/2*ca;
    Mat M= getRotationMatrix2D(Point2f(0,0), angulo, escala);
    M.at<double>(0,2)= sres.width/2+cx*escala;
    M.at<double>(1,2)= sres.height/2+cy*escala;
    imgRes= color_pincel;
    warpAffine(imagen, imgRes, M, sres, INTER_CUBIC);
}

//---------------------------------------------------------------------------

void rotar_exacto (int nfoto, int nres, int grado)
{
    assert(nfoto>=0 && nfoto<MAX_VENTANAS && foto[nfoto].usada);
    assert(nres>=0 && nres<MAX_VENTANAS && !foto[nres].usada);
    Mat entrada= foto[nfoto].img;
    Mat salida;
    if (grado == 0)
        salida= entrada.clone();
    else if (grado == 1) {
        transpose(entrada, salida);
        flip(salida, salida, 1);
    }
    else if (grado == 2)
        flip(entrada, salida, -1);
    else if (grado == 3) {
        transpose(entrada, salida);
        flip(salida, salida, 0);
    }
    crear_nueva(nres, salida);
}

//---------------------------------------------------------------------------

void ver_brillo_contraste_gama (int nfoto, double suma, double prod, double gama, bool guardar)
{
    assert(nfoto>=0 && nfoto<MAX_VENTANAS && foto[nfoto].usada);
    Mat img;
    foto[nfoto].img.convertTo(img, CV_8UC3, prod, suma);

    Mat img32;
    img.convertTo(img32, CV_32FC3, 1.0 / 255);

    pow(img32, 1 / gama, img32);

    img32.convertTo(img, CV_8UC3, 255);

    imshow(foto[nfoto].nombre, img);
    if (guardar) {
        img.copyTo(foto[nfoto].img);
        foto[nfoto].modificada= true;
    }
}

//---------------------------------------------------------------------------

void ver_ajuste_rgb (int nfoto, double pr, double sr, double pg, double sg,
                     double pb, double sb, bool guardar)
{
    assert(nfoto>=0 && nfoto<MAX_VENTANAS && foto[nfoto].usada);
    Mat res;
    if (foto[nfoto].img.channels()==1) {
        // Imagen en grises: R=G=B, se usa el promedio de los tres canales
        double p= (pr+pg+pb)/3;
        double s= (sr+sg+sb)/3;
        foto[nfoto].img.convertTo(res, -1, p, s);
    }
    else {
        // Se separa en canales: 0=azul, 1=verde, 2=rojo (3=alfa si existe)
        vector<Mat> canales;
        split(foto[nfoto].img, canales);
        canales[0].convertTo(canales[0], -1, pb, sb);
        canales[1].convertTo(canales[1], -1, pg, sg);
        canales[2].convertTo(canales[2], -1, pr, sr);
        merge(canales, res);
    }
    imshow(foto[nfoto].nombre, res);
    if (guardar) {
        res.copyTo(foto[nfoto].img);
        foto[nfoto].modificada= true;
    }
}

//---------------------------------------------------------------------------

void ver_suavizado (int nfoto, int ntipo, int tamx, int tamy, bool guardar)
{
    assert(nfoto>=0 && nfoto<MAX_VENTANAS && foto[nfoto].usada);
    assert(tamx>0 && tamx&1 && tamy>0 && tamy&1);
    Mat img= foto[nfoto].img.clone();
    Mat trozo = img(foto[nfoto].roi);
    if (ntipo == 1)
        GaussianBlur(trozo, trozo, Size(tamx, tamy), 0);
    else if (ntipo == 2)
        blur(trozo, trozo, Size(tamx, tamy));
    else if (ntipo == 3)
        medianBlur(trozo, trozo, tamx);
    imshow(foto[nfoto].nombre, img);
    if (guardar) {
        img.copyTo(foto[nfoto].img);
        foto[nfoto].modificada= true;
    }
}

//---------------------------------------------------------------------------

void media_ponderada (int nf1, int nf2, int nueva, double peso)
{
    assert(nf1>=0 && nf1<MAX_VENTANAS && foto[nf1].usada);
    assert(nf2>=0 && nf2<MAX_VENTANAS && foto[nf2].usada);
    assert(nueva>=0 && nueva<MAX_VENTANAS && !foto[nueva].usada);
    Mat img= foto[nf1].img.clone();
    Mat cop;
    resize(foto[nf2].img, cop, img.size());
    addWeighted(img, peso, cop, 1.0-peso, 0, img);
    crear_nueva(nueva, img);
}

//---------------------------------------------------------------------------

void ver_histograma(int nfoto, int canal, int nres){
    QImage imq= QImage(":/imagenes/histbase.png");
    Mat histograma(imq.height(),imq.width(),CV_8UC4,imq.scanLine(0));
    cvtColor(histograma, histograma, COLOR_RGBA2RGB);

    //namedWindow("Imagen", WINDOW_NORMAL);
    //imshow("Imagen", img);

    Mat gris;
    Mat hist;
    cvtColor(foto[nfoto].img, gris, COLOR_BGR2GRAY); // Conversión a gris
    int canales[1]= {0};
    int bins[1]= {256};
    float rango[2]= {0, 256};
    const float *rangos[]= {rango};
    if(canal == 3){
        calcHist(&gris, 1, canales, noArray(), hist, 1, bins, rangos);
    }
    else{
        calcHist(&foto[nfoto].img, 1, &canal, noArray(), hist, 1, bins, rangos);
    }
    double vmin, vmax;
    minMaxLoc(hist, &vmin, &vmax);
    for (int i= 0; i<256; i++){
        rectangle(histograma,
                  Point(3 + i * 391 / 256, 185),
                  Point(3 + (i + 1) * 391 / 256, 185 - hist.at<float>(i) * 182 / vmax),
                  CV_RGB(
                    canal==2?255:0,
                    canal==1?255:0,
                    canal==0?255:0), -1);
    }
    crear_nueva(nres, histograma);
        // qDebug("Celda %d: %g", i, hist.at<float>(i));
}

//---------------------------------------------------------------------------

void copiar_a_nueva(int nfoto, int nres){
    Mat nueva = foto[nfoto].img(foto[nfoto].roi).clone();
    crear_nueva(nres, nueva);
}

//---------------------------------------------------------------------------

void ver_ajuste_lineal(int nfoto, double pmin, double pmax, bool guardar){
    Mat gris, hist;
    cvtColor(foto[nfoto].img, gris, COLOR_BGR2GRAY);

    int canales[1]= {0};
    int bins[1]= {256};
    float rango[2]= {0, 256};
    const float *rangos[]= {rango};
    calcHist(&gris, 1, canales, noArray(), hist, 1, bins, rangos);

    normalize(hist, hist, 100, 0, NORM_L1);

    int m, M;
    double acum;
    for(m = 0, acum = 0; m < 256 && acum < pmin; m++){
        acum += hist.at<float>(m);
    }
    for(M = 255, acum = 0; M >= 0 && acum < pmax; M--){
        acum += hist.at<float>(M);
    }

    if(M <= m){
        M = m + 1;
    }

    double alfa = 255.0 / (M - m);
    double beta = -m * 255.0 / (M - m);

    Mat res;
    foto[nfoto].img.convertTo(res, CV_8UC3, alfa, beta);

    imshow(foto[nfoto].nombre, res);
    if(guardar){
        res.copyTo(foto[nfoto].img);
        foto[nfoto].modificada = true;
    }
}

//---------------------------------------------------------------------------

void ver_bajorrelieve(int nfoto, int nres, double grado, double angulo, int tam, int textura, bool guardar){

    QString nombres[4] = {":imagenes/arena.jpg",
                          ":imagenes/cielo.jpg",
                          ":imagenes/gris.png",
                          ":imagenes/madera.jpg"};
    QImage imq= QImage(nombres[textura]);
    Mat img(imq.height(),imq.width(),CV_8UC4,imq.scanLine(0));
    cvtColor(img, img, COLOR_RGBA2RGB);
    //imshow("Imagen", img);

    Mat gris;
    cvtColor(foto[nfoto].img, gris, COLOR_BGR2GRAY);

    Mat rotada;
    rotar_angulo(gris, rotada, angulo, 1.0, 1);

    double factor = grado / pow(4, tam - 3);
    Mat sobel;
    Sobel(rotada, sobel, -1, 1, 0, tam, factor, 128, BORDER_REFLECT);

    rotar_angulo(sobel, rotada, -angulo, 1.0, 0);

    Rect roi((rotada.cols - gris.cols)/2, (rotada.rows - gris.rows)/2, gris.cols, gris.rows);
    gris = rotada(roi);

    cvtColor(gris, gris, COLOR_GRAY2BGR);
    resize(img, img, gris.size(), 0, 0, INTER_CUBIC);

    addWeighted(img, 1.0, gris, 1.0, -128, img);

    imshow("Bajorrelieve", img);

    if(guardar){
        crear_nueva(nres, img);
    }

}

//---------------------------------------------------------------------------

void escala_color(int nfoto, int nres){

    Mat gris;
    cvtColor(foto[nfoto].img, gris, COLOR_BGR2GRAY);

    cvtColor(gris, gris, COLOR_GRAY2BGR);
    Mat lut(256, 1, CV_8UC3);

    int vr = color_pincel.val[2];
    int vg = color_pincel.val[1];
    int vb = color_pincel.val[0];

    int vgris = (vr + vg + vb) / 3;

    for(int A=0; A<256; A++){
        if(A<vgris){
            lut.at<Vec3b>(A) = Vec3b(vb*A/vgris, vg*A/vgris, vr*A/vgris);
        }
        else{
            lut.at<Vec3b>(A) = Vec3b(
                vb + (255 - vb) * (A - vgris) / (256 - vgris),
                vg + (255 - vg) * (A - vgris) / (256 - vgris),
                vr + (255 - vr) * (A - vgris) / (256 - vgris)
            );
        }
    }

    Mat res;
    LUT(gris, lut, res);
    crear_nueva(nres, res);
}

//---------------------------------------------------------------------------

void ver_pinchar_estirar(int nfoto, int cx, int cy, double radio, double grado, bool guardar){

    Mat S(foto[nfoto].img.size(), CV_32FC1);
    double r2 = radio * radio;
    for(int y=0; y<S.rows; y++){
        for(int x = 0; x < S.cols; x++){
            S.at<float>(y, x) = exp(-((x-cx)*(x-cx)+(y-cy)*(y-cy))/r2);
        }
    }
    //imshow("S", S);

    Mat Gx, Gy;
    Sobel(S, Gx, -1, 1, 0, 3, grado);
    Sobel(S, Gy, -1, 0, 1, 3, grado);

    //imshow("Gx", Gx);
    //imshow("Gy", Gy);
    multiply(S, Gx, Gx);
    multiply(S, Gy, Gy);

    for(int y=0; y<S.rows; y++){
        for(int x = 0; x < S.cols; x++){
            Gx.at<float>(y, x) += x;
            Gy.at<float>(y, x) += y;
        }
    }

    Mat res;
    remap(foto[nfoto].img, res, Gx, Gy, INTER_CUBIC, BORDER_REFLECT);
    imshow("Pinchar/estirar", res);

    if(guardar){
        res.copyTo(foto[nfoto].img);
        foto[nfoto].modificada = true;
        mostrar(nfoto);
    }

}

//---------------------------------------------------------------------------

void ver_matiz_sat_lum(int nfoto, int matiz, double sat, double lumn, bool guardar){

    Mat hls;
    cvtColor(foto[nfoto].img, hls, COLOR_BGR2HLS_FULL);

    Mat canales[3];
    split(hls, canales);
    //canales[0] += matiz;
    Mat im16;
    canales[0].convertTo(im16, CV_16S, 1, matiz);
    bitwise_and(im16, Scalar(255), im16);
    im16.convertTo(canales[0], CV_8U);

    canales[1] *= lumn;
    canales[2] *= sat;

    merge(canales, 3, hls);

    Mat res;
    cvtColor(hls, res, COLOR_HLS2BGR_FULL);
    imshow(foto[nfoto].nombre, res);
    if(guardar){
        res.copyTo(foto[nfoto].img);
        foto[nfoto].modificada = true;
    }

}

//---------------------------------------------------------------------------

void espectro(int nfoto, int nres){

    //Definimos un array para los canales
    Mat canales[3];

    //Separamos la imagen en canales
    split(foto[nfoto].img, canales);

    //Realizamos el procesamiento para cada canal
    for(int i=0; i<3; i++){
        Mat im32;
        canales[i].convertTo(im32, CV_32F);
        Mat imgdft;
        dft(im32, imgdft, DFT_COMPLEX_OUTPUT+cv::DFT_SCALE);

        Mat can2[2];
        split(imgdft, can2);
        Mat mag;
        magnitude(can2[0], can2[1], mag);
        //imshow("dft", mag);
        //waitKey(0);
        mag.convertTo(canales[i], CV_8U, -255, 255);
    }
    Mat res;
    merge(canales, 3, res);

    Mat res2 = res.clone();
    int H = res.rows;
    int W = res.cols;
    Rect roi1(0, 0, W/2, H/2);
    Rect roi2((W+1)/2, (H+1)/2, W/2, H/2);
    res(roi1).copyTo(res2(roi2));

    roi1 = Rect(W/2, 0, (W+1)/2, H/2);
    roi2 = Rect(0, (H+1)/2, (W+1)/2, H/2);
    res(roi1).copyTo(res2(roi2));

    roi1 = Rect(0, H/2, W/2, (H+1)/2);
    roi2 = Rect((W+1)/2, 0, W/2, (H+1)/2);
    res(roi1).copyTo(res2(roi2));

    roi1 = Rect(W/2, H/2, (W+1)/2, (H+1)/2);
    roi2 = Rect(0, 0, (W+1)/2, (H+1)/2);
    res(roi1).copyTo(res2(roi2));

    crear_nueva(nres, res2);
}

//---------------------------------------------------------------------------

void ver_perspectiva(int norig, int ndest, Point2f ptoring[4], Point2f ptdest[4], bool guardar){

    Mat M = getPerspectiveTransform(ptoring, ptdest);
    Mat res = foto[ndest].img.clone();
    warpPerspective(foto[norig].img, res, M, res.size(), INTER_CUBIC, BORDER_TRANSPARENT);
    if(guardar){
        res.copyTo(foto[ndest].img);
        foto[ndest].modificada = true;
    }

    for(int i=0; i<4; i++){
        line(res, ptdest[i], ptdest[(i+1)%4], CV_RGB(255, 255, 255), 2);
    }
    for(int i=0; i<4; i++){
        circle(res, ptdest[i], 8, CV_RGB(255, 255, 255), -1);
        circle(res, ptdest[i], 6, CV_RGB(0, 255, 0), -1);
    }

    imshow("Perspectiva", res);
}

//---------------------------------------------------------------------------

string informacion_imagen(int nfoto)
{
    assert(nfoto>=0 && nfoto<MAX_VENTANAS && foto[nfoto].usada && !foto[nfoto].img.empty());
    Mat img= foto[nfoto].img;
    string res;

    // 1. Identificación de la imagen
    res= "Nombre de la imagen: " + foto[nfoto].nombre + "\n";

    // 2. Tamaño en píxeles
    res+= "Tamaño: " + to_string(img.cols) + " x " + to_string(img.rows) +
          " píxeles (" + to_string(img.total()) + " en total)\n";

    // 3. Profundidad por canal
    string prof;
    switch (img.depth()) {
        case CV_8U:  prof= "8 bits sin signo (CV_8U)"; break;
        case CV_8S:  prof= "8 bits con signo (CV_8S)"; break;
        case CV_16U: prof= "16 bits sin signo (CV_16U)"; break;
        case CV_16S: prof= "16 bits con signo (CV_16S)"; break;
        case CV_32S: prof= "32 bits enteros (CV_32S)"; break;
        case CV_32F: prof= "32 bits reales (CV_32F)"; break;
        case CV_64F: prof= "64 bits reales (CV_64F)"; break;
        default:     prof= "desconocida"; break;
    }
    res+= "Profundidad: " + to_string(img.elemSize1()*8) + " bits por canal (" + prof + ")\n";

    // 4. Número de canales
    string canales;
    switch (img.channels()) {
        case 1:  canales= "1 (gris)"; break;
        case 3:  canales= "3 (BGR)"; break;
        case 4:  canales= "4 (BGRA)"; break;
        default: canales= to_string(img.channels()); break;
    }
    res+= "Canales: " + canales + "\n";

    // 5. Memoria ocupada por la imagen
    size_t bytes= img.total()*img.elemSize();
    res+= "Memoria: " + to_string(bytes) + " bytes";
    if (bytes>=1024*1024)
        res+= " (" + to_string(bytes/(1024*1024)) + "," +
              to_string((bytes%(1024*1024))*10/(1024*1024)) + " MB)";
    else if (bytes>=1024)
        res+= " (" + to_string(bytes/1024) + "," +
              to_string((bytes%1024)*10/1024) + " KB)";
    res+= "\n";

    // 6. Región de interés seleccionada
    res+= "Región seleccionada: " + to_string(foto[nfoto].roi.x) + "," +
          to_string(foto[nfoto].roi.y) + " - " + to_string(foto[nfoto].roi.width) +
          " x " + to_string(foto[nfoto].roi.height) + "\n";

    // 7. Estado de la imagen
    res+= "Modificada: " + string(foto[nfoto].modificada? "sí": "no") + "\n";

    // 8. Color medio de la imagen (mean devuelve BGR, se muestra en RGB)
    if (img.channels()==1) {
        int g= cvRound(mean(img)[0]);
        res+= "Color medio: R=" + to_string(g) + ", G=" + to_string(g) +
              ", B=" + to_string(g);
    }
    else if (img.channels()==3 || img.channels()==4) {
        Scalar m= mean(img);
        res+= "Color medio: R=" + to_string(cvRound(m[2])) +
              ", G=" + to_string(cvRound(m[1])) +
              ", B=" + to_string(cvRound(m[0]));
    }
    else
        res+= "Color medio: no disponible";

    return res;
}

//---------------------------------------------------------------------------

string Lt1(string cadena)
{
    QString temp= QString::fromUtf8(cadena.c_str());
    return temp.toLatin1().data();
}

//---------------------------------------------------------------------------