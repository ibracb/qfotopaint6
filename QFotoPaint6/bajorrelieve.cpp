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
    ver_bajorrelieve(nfoto, nres,
                     ui->horizontalSlider->value()/100.0,
                     ui->dial->value(),
                     ui->spinBox->value(), ntextura);
}

Bajorrelieve::~Bajorrelieve()
{
    activar_callback_fotos(true);
    delete ui;
}

void Bajorrelieve::on_horizontalSlider_valueChanged(int value)
{
    ver_bajorrelieve(nfoto, nres,
                     ui->horizontalSlider->value()/100.0,
                     ui->dial->value(),
                     ui->spinBox->value(), ntextura);
}

void Bajorrelieve::on_dial_valueChanged(int value)
{
    ver_bajorrelieve(nfoto, nres,
                     ui->horizontalSlider->value()/100.0,
                     ui->dial->value(),
                     ui->spinBox->value(), ntextura);
}

void Bajorrelieve::on_radioButton_clicked()
{
    ntextura = 0;
    ver_bajorrelieve(nfoto, nres,
                     ui->horizontalSlider->value()/100.0,
                     ui->dial->value(),
                     ui->spinBox->value(), ntextura);
}


void Bajorrelieve::on_radioButton_2_clicked()
{
    ntextura = 1;
    ver_bajorrelieve(nfoto, nres,
                     ui->horizontalSlider->value()/100.0,
                     ui->dial->value(),
                     ui->spinBox->value(), ntextura);
}


void Bajorrelieve::on_radioButton_3_clicked()
{
    ntextura = 2;
    ver_bajorrelieve(nfoto, nres,
                     ui->horizontalSlider->value()/100.0,
                     ui->dial->value(),
                     ui->spinBox->value(), ntextura);
}


void Bajorrelieve::on_radioButton_4_clicked()
{
    ntextura = 3;
    ver_bajorrelieve(nfoto, nres,
                     ui->horizontalSlider->value()/100.0,
                     ui->dial->value(),
                     ui->spinBox->value(), ntextura);
}


void Bajorrelieve::on_spinBox_valueChanged(int arg1)
{
    ver_bajorrelieve(nfoto, nres,
                     ui->horizontalSlider->value()/100.0,
                     ui->dial->value(),
                     ui->spinBox->value(), ntextura);
}


void Bajorrelieve::on_Bajorrelieve_accepted()
{
    ver_bajorrelieve(nfoto, nres,
                     ui->horizontalSlider->value()/100.0,
                     ui->dial->value(),
                     ui->spinBox->value(), ntextura);
    destroyWindow("Bajorrelieve");
}


void Bajorrelieve::on_Bajorrelieve_rejected()
{
    destroyWindow("Bajorrelieve");
}


