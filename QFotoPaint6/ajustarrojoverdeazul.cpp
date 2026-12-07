#include "ajustarrojoverdeazul.h"
#include "ui_ajustarrojoverdeazul.h"

#include "imagenes.h"

AjustarRojoVerdeAzul::AjustarRojoVerdeAzul(int numfoto, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AjustarRojoVerdeAzul)
{
    ui->setupUi(this);
    activar_callback_fotos(false);
    nfoto= numfoto;
    if (parent)
        move(parent->x()+DESP_X_HIJO, parent->y()+DESP_Y_HIJO);
}

AjustarRojoVerdeAzul::~AjustarRojoVerdeAzul()
{
    activar_callback_fotos(true);
    delete ui;
}

void AjustarRojoVerdeAzul::changeEvent(QEvent *e)
{
    QDialog::changeEvent(e);
    switch (e->type()) {
    case QEvent::LanguageChange:
        ui->retranslateUi(this);
        break;
    default:
        break;
    }
}

void AjustarRojoVerdeAzul::actualizar()
{
    if (ui->checkBox->isChecked())
        ver_ajuste_rgb(nfoto, ui->spinMultR->value(), ui->spinSumR->value(),
                       ui->spinMultG->value(), ui->spinSumG->value(),
                       ui->spinMultB->value(), ui->spinSumB->value(), false);
    else
        mostrar(nfoto);
}

void AjustarRojoVerdeAzul::on_AjustarRojoVerdeAzul_accepted()
{
    ver_ajuste_rgb(nfoto, ui->spinMultR->value(), ui->spinSumR->value(),
                   ui->spinMultG->value(), ui->spinSumG->value(),
                   ui->spinMultB->value(), ui->spinSumB->value(), true);
}

void AjustarRojoVerdeAzul::on_AjustarRojoVerdeAzul_rejected()
{
    mostrar(nfoto);
}

void AjustarRojoVerdeAzul::on_checkBox_stateChanged(int arg1)
{
    actualizar();
}

void AjustarRojoVerdeAzul::on_sliderMultR_valueChanged(int value)
{
    ui->spinMultR->setValue(value/100.0);
    actualizar();
}

void AjustarRojoVerdeAzul::on_spinMultR_valueChanged(double value)
{
    ui->sliderMultR->setValue(qRound(value*100));
}

void AjustarRojoVerdeAzul::on_sliderMultG_valueChanged(int value)
{
    ui->spinMultG->setValue(value/100.0);
    actualizar();
}

void AjustarRojoVerdeAzul::on_spinMultG_valueChanged(double value)
{
    ui->sliderMultG->setValue(qRound(value*100));
}

void AjustarRojoVerdeAzul::on_sliderMultB_valueChanged(int value)
{
    ui->spinMultB->setValue(value/100.0);
    actualizar();
}

void AjustarRojoVerdeAzul::on_spinMultB_valueChanged(double value)
{
    ui->sliderMultB->setValue(qRound(value*100));
}

void AjustarRojoVerdeAzul::on_sliderSumR_valueChanged(int value)
{
    ui->spinSumR->setValue(value);
    actualizar();
}

void AjustarRojoVerdeAzul::on_spinSumR_valueChanged(int value)
{
    ui->sliderSumR->setValue(value);
}

void AjustarRojoVerdeAzul::on_sliderSumG_valueChanged(int value)
{
    ui->spinSumG->setValue(value);
    actualizar();
}

void AjustarRojoVerdeAzul::on_spinSumG_valueChanged(int value)
{
    ui->sliderSumG->setValue(value);
}

void AjustarRojoVerdeAzul::on_sliderSumB_valueChanged(int value)
{
    ui->spinSumB->setValue(value);
    actualizar();
}

void AjustarRojoVerdeAzul::on_spinSumB_valueChanged(int value)
{
    ui->sliderSumB->setValue(value);
}
