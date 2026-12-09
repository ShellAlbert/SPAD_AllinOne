#include "zmainwidget.h"

ZMainWidget::ZMainWidget(QWidget *parent)
    : QWidget(parent)
{
    // m_pulseWidget=NULL;
    m_tcpWidget=NULL;
}

ZMainWidget::~ZMainWidget()
{
    // delete m_pulseWidget;
    delete m_tcpWidget;
    delete m_vLayout;
}

bool ZMainWidget::ZDoInit()
{
    do{
        m_vLayout=new QVBoxLayout;
        setLayout(m_vLayout);

        // m_pulseWidget=new ZPulseCounterWidget;
        // if(!m_pulseWidget->ZDoInit())
        // {
        //     break;
        // }
        m_tcpWidget=new ZTcpImageWidget;
        if(!m_tcpWidget->ZDoInit())
        {
            break;
        }
        m_vLayout->addWidget(m_tcpWidget);
        return true;
    }while(0);
    return false;
}
