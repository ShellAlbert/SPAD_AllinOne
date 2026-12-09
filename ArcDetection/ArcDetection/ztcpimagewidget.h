#ifndef ZTCPIMAGEWIDGET_H
#define ZTCPIMAGEWIDGET_H

#include <QWidget>
#include <QThread>
#include "ztcpimageworker.h"
#include <QHBoxLayout>
#include <QLabel>
class ZTcpImageWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ZTcpImageWidget(QWidget *parent = nullptr);
    ~ZTcpImageWidget();
    bool ZDoInit();
private slots:
    void updateImage(const QImage &image);
    void updateStatus(const QString &msg);
    void errorMessage(const QString &msg);
signals:
private:
    QHBoxLayout *m_hLayout;
    QLabel *m_imageLabel;

    QThread *m_thread;
    ZTcpImageWorker *m_worker;
};

#endif // ZTCPIMAGEWIDGET_H
