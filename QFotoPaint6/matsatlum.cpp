#include "matsatlum.h"
#include "ui_matsatlum.h"

MatSatLum::MatSatLum(int numfoto, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::MatSatLum)
{
    ui->setupUi(this);
    activar_callback_fotos(false);
    nfoto = numfoto;
    if (parent)
        move(parent->x()+DESP_X_HIJO, parent->y()+DESP_Y_HIJO);
}

MatSatLum::~MatSatLum()
{
    activar_callback_fotos(true);
    delete ui;
}

void MatSatLum::actualizar()
{
    if (ui->checkBox->isChecked())
        ver_matiz_sat_lum(nfoto, ui->dial->value(),
                          ui->horizontalSlider->value()/100.0,
                          ui->horizontalSlider_2->value()/100.0);
    else
        mostrar(nfoto);   // sin previsualización: se ve la imagen original
}

void MatSatLum::on_horizontalSlider_valueChanged(int value)
{
    ui->spinBox->setValue(value);
    actualizar();
}


void MatSatLum::on_horizontalSlider_2_valueChanged(int value)
{
    ui->spinBox_2->setValue(value);
    actualizar();
}


void MatSatLum::on_dial_valueChanged(int value)
{
    ui->spinBox_3->setValue(value);
    actualizar();
}


void MatSatLum::on_MatSatLum_accepted()
{
    ver_matiz_sat_lum(nfoto, ui->dial->value(), ui->horizontalSlider->value()/100.0, ui->horizontalSlider_2->value()/100.0, true);
}


void MatSatLum::on_MatSatLum_rejected()
{
    mostrar(nfoto);
}


void MatSatLum::on_checkBox_stateChanged(int arg1)
{
    actualizar();
}


void MatSatLum::on_spinBox_valueChanged(int arg1)
{
    ui->horizontalSlider->setValue(arg1);
}


void MatSatLum::on_spinBox_2_valueChanged(int arg1)
{
    ui->horizontalSlider_2->setValue(arg1);
}


void MatSatLum::on_spinBox_3_valueChanged(int arg1)
{
    ui->dial->setValue(arg1);
}

