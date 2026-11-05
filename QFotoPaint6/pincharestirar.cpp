#include "pincharestirar.h"
#include "ui_pincharestirar.h"

int pe_nfoto;
int pe_cx, pe_cy;
int pe_radio;
double pe_grado;

void pe_callback(int evento, int x, int y, int flags, void *pt){

    if(flags == EVENT_FLAG_LBUTTON){
        pe_cx = x;
        pe_cy = y;
        ver_pinchar_estirar(pe_nfoto, pe_cx, pe_cy, pe_radio, pe_grado);
        setMouseCallback("Pinchar/estirar", pe_callback);
    }

}

PincharEstirar::PincharEstirar(int numfoto, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::PincharEstirar)
{
    ui->setupUi(this);
    pe_nfoto = numfoto;
    int w = foto[numfoto].img.cols;
    int h = foto[numfoto].img.rows;
    pe_cx = w / 2;
    pe_cy = h / 2;
    pe_radio = 200;
    ui->horizontalSlider->setMaximum(w+h);
    pe_grado = ui->horizontalSlider_2->value()*pe_radio*pe_radio/1000.0;
    ver_pinchar_estirar(pe_nfoto, pe_cx, pe_cy, pe_radio, pe_grado);
}

PincharEstirar::~PincharEstirar()
{
    delete ui;
}

void PincharEstirar::on_horizontalSlider_valueChanged(int value)
{
    pe_radio = value;
    pe_grado = ui->horizontalSlider_2->value()*pe_radio*pe_radio/1000.0;
    ver_pinchar_estirar(pe_nfoto, pe_cx, pe_cy, pe_radio, pe_grado);
}


void PincharEstirar::on_horizontalSlider_2_valueChanged(int value)
{
    pe_grado = ui->horizontalSlider_2->value()*pe_radio*pe_radio/1000.0;
    ver_pinchar_estirar(pe_nfoto, pe_cx, pe_cy, pe_radio, pe_grado);
}


void PincharEstirar::on_PincharEstirar_accepted()
{
    ver_pinchar_estirar(pe_nfoto, pe_cx, pe_cy, pe_radio, pe_grado, true);
    destroyWindow("Pinchar/estirar");
}


void PincharEstirar::on_PincharEstirar_rejected()
{
    destroyWindow("Pinchar/estirar");
}

