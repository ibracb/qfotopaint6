#include "bajorrelieve.h"
#include "ui_bajorrelieve.h"

Bajorrelieve::Bajorrelieve(int numfoto, int numres, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Bajorrelieve)
{
    ui->setupUi(this);
    activar_callback_fotos(false);
    nfoto = numfoto;
    nres = numres;
    ntextura = 3;
    if (parent)
        move(parent->x()+DESP_X_HIJO, parent->y()+DESP_Y_HIJO);
    actualizar();
}

Bajorrelieve::~Bajorrelieve()
{
    activar_callback_fotos(true);
    delete ui;
}

void Bajorrelieve::actualizar(bool guardar)
{
    ver_bajorrelieve(nfoto, nres,
                     ui->horizontalSlider->value()/100.0,
                     ui->dial->value(),
                     ui->spinBox->value(), ntextura, guardar);
}

void Bajorrelieve::on_horizontalSlider_valueChanged(int value)
{
    actualizar();
}

void Bajorrelieve::on_dial_valueChanged(int value)
{
    actualizar();
}

void Bajorrelieve::on_radioButton_clicked()
{
    ntextura = 0;
    actualizar();
}


void Bajorrelieve::on_radioButton_2_clicked()
{
    ntextura = 1;
    actualizar();
}


void Bajorrelieve::on_radioButton_3_clicked()
{
    ntextura = 2;
    actualizar();
}


void Bajorrelieve::on_radioButton_4_clicked()
{
    ntextura = 3;
    actualizar();
}


void Bajorrelieve::on_spinBox_valueChanged(int arg1)
{
    actualizar();
}


void Bajorrelieve::on_Bajorrelieve_accepted()
{
    actualizar(true);
    destroyWindow("Bajorrelieve");
}


void Bajorrelieve::on_Bajorrelieve_rejected()
{
    destroyWindow("Bajorrelieve");
}


