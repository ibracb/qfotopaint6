#ifndef TRANSICIONVIDEO_H
#define TRANSICIONVIDEO_H

#include <QDialog>

namespace Ui {
class TransicionVideo;
}

class TransicionVideo : public QDialog
{
    Q_OBJECT

public:
    explicit TransicionVideo(QWidget *parent = nullptr);
    ~TransicionVideo();
private slots:
    // Responde al botón OK y genera el vídeo
    void generarVideo();
private:
    Ui::TransicionVideo *ui;
};

#endif // TRANSICIONVIDEO_H
