#ifndef AJUSTARROJOVERDEAZUL_H
#define AJUSTARROJOVERDEAZUL_H

#include <QDialog>

namespace Ui {
class AjustarRojoVerdeAzul;
}

class AjustarRojoVerdeAzul : public QDialog
{
    Q_OBJECT

public:
    explicit AjustarRojoVerdeAzul(int numfoto, QWidget *parent = nullptr);
    ~AjustarRojoVerdeAzul();

protected:
    void changeEvent(QEvent *e);

private:
    Ui::AjustarRojoVerdeAzul *ui;
    int nfoto;
    void actualizar();

private slots:
    void on_AjustarRojoVerdeAzul_accepted();
    void on_AjustarRojoVerdeAzul_rejected();
    void on_checkBox_stateChanged(int arg1);
    void on_sliderMultR_valueChanged(int value);
    void on_spinMultR_valueChanged(double value);
    void on_sliderMultG_valueChanged(int value);
    void on_spinMultG_valueChanged(double value);
    void on_sliderMultB_valueChanged(int value);
    void on_spinMultB_valueChanged(double value);
    void on_sliderSumR_valueChanged(int value);
    void on_spinSumR_valueChanged(int value);
    void on_sliderSumG_valueChanged(int value);
    void on_spinSumG_valueChanged(int value);
    void on_sliderSumB_valueChanged(int value);
    void on_spinSumB_valueChanged(int value);
};

#endif // AJUSTARROJOVERDEAZUL_H
