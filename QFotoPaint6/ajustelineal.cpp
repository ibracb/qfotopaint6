#include "ajustelineal.h"
#include "ui_ajustelineal.h"
#include "imagenes.h"

AjusteLineal::AjusteLineal(int numfoto, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AjusteLineal)
{
    ui->setupUi(this);
    activar_callback_fotos(false);
    nfoto = numfoto;
    actualizar_limites();
    if (parent)
        move(parent->x()+DESP_X_HIJO, parent->y()+DESP_Y_HIJO);
    ver_ajuste_lineal(nfoto, 5, 5);
}

AjusteLineal::~AjusteLineal()
{
    activar_callback_fotos(true);
    delete ui;
}

// Restricción pmin + pmax <= 100: cada percentil puede llegar como mucho
// hasta lo que deja libre el otro.
void AjusteLineal::actualizar_limites()
{
    const int maxMin = 100 - ui->spinBox_2->value();
    const int maxMax = 100 - ui->spinBox->value();
    ui->spinBox->setMaximum(maxMin);
    ui->horizontalSlider->setMaximum(maxMin);
    ui->spinBox_2->setMaximum(maxMax);
    ui->horizontalSlider_2->setMaximum(maxMax);
}

void AjusteLineal::on_horizontalSlider_valueChanged(int value)
{
    ui->spinBox->setValue(value);
    actualizar_limites();
    if(ui->checkBox->isChecked()){
        ver_ajuste_lineal(nfoto, ui->spinBox->value(), ui->spinBox_2->value());
    }
}


void AjusteLineal::on_spinBox_valueChanged(int arg1)
{
    ui->horizontalSlider->setValue(arg1);
    actualizar_limites();
}


void AjusteLineal::on_horizontalSlider_2_valueChanged(int value)
{
    ui->spinBox_2->setValue(value);
    actualizar_limites();
    if(ui->checkBox->isChecked()){
        ver_ajuste_lineal(nfoto, ui->spinBox->value(), ui->spinBox_2->value());
    }
}


void AjusteLineal::on_spinBox_2_valueChanged(int arg1)
{
    ui->horizontalSlider_2->setValue(arg1);
    actualizar_limites();
}


void AjusteLineal::on_checkBox_stateChanged(int arg1)
{
    if(arg1){
        ver_ajuste_lineal(nfoto, ui->spinBox->value(), ui->spinBox_2->value());
    }
    else{
        mostrar(nfoto);
    }
}


void AjusteLineal::on_AjusteLineal_accepted()
{
    ver_ajuste_lineal(nfoto, ui->spinBox->value(), ui->spinBox_2->value(), true);
}


void AjusteLineal::on_AjusteLineal_rejected()
{
    mostrar(nfoto);
}

