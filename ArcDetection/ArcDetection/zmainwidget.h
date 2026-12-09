#ifndef ZMAINWIDGET_H
#define ZMAINWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
// #include "zpulsecounterwidget.h"
#include "ztcpimagewidget.h"
class ZMainWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ZMainWidget(QWidget *parent = nullptr);
    ~ZMainWidget();

    bool ZDoInit();
private:
    QVBoxLayout *m_vLayout;
    // ZPulseCounterWidget *m_pulseWidget;
    ZTcpImageWidget *m_tcpWidget;
};
#endif // ZMAINWIDGET_H
