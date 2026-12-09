#include "zpulsecounterwidget.h"


ZPulseCounterWidget::ZPulseCounterWidget(QWidget *parent)
    : QWidget{parent}
{
    m_customPlot=NULL;
    m_hLayout=NULL;
}
ZPulseCounterWidget::~ZPulseCounterWidget()
{
    delete m_customPlot;
    delete m_hLayout;
}
bool ZPulseCounterWidget::ZDoInit()
{
    m_customPlot=new QCustomPlot(this);
    m_customPlot->addGraph();
    QVector<double> x(100),y(100);
    for(int i=0;i<100;i++)
    {
        x[i]=i/10.0;
        y[i]=qSin(x[i]);
    }
    m_customPlot->graph(0)->setData(x,y);
    m_customPlot->xAxis->setLabel(tr("Time"));
    m_customPlot->yAxis->setLabel(tr("Counter"));

    m_hLayout=new QHBoxLayout;
    m_hLayout->addWidget(m_customPlot);
    setLayout(m_hLayout);
}