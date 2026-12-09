#ifndef ZPULSECOUNTERWIDGET_H
#define ZPULSECOUNTERWIDGET_H

#include <QWidget>
#include <QHBoxLayout>
#include "qcustomplot/qcustomplot.h"
class ZPulseCounterWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ZPulseCounterWidget(QWidget *parent = nullptr);
    ~ZPulseCounterWidget();
    bool ZDoInit();
signals:

private:
    QCustomPlot *m_customPlot;
    QHBoxLayout *m_hLayout;
};

#endif // ZPULSECOUNTERWIDGET_H
