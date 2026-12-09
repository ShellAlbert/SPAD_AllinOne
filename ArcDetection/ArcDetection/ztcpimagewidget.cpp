#include "ztcpimagewidget.h"


ZTcpImageWidget::ZTcpImageWidget(QWidget *parent)
    : QWidget{parent}
{
    m_hLayout=NULL;
    m_hLayout=NULL;
}
bool ZTcpImageWidget::ZDoInit()
{
    m_hLayout=new QHBoxLayout;
    setLayout(m_hLayout);

    m_imageLabel=new QLabel;
    m_imageLabel->setMinimumSize(800,600);
    m_hLayout->addWidget(m_imageLabel);

    m_thread=new QThread(this);
    m_worker=new ZTcpImageWorker;
    m_worker->moveToThread(m_thread);

    connect(m_worker,&ZTcpImageWorker::imgReceived, this, &ZTcpImageWidget::updateImage);
    connect(m_worker,&ZTcpImageWorker::statusMessage,this,&ZTcpImageWidget::updateStatus);
    connect(m_worker,&ZTcpImageWorker::errorOccured,this,&ZTcpImageWidget::errorMessage);

    m_thread->start();
    QMetaObject::invokeMethod(m_worker,"connToServer",
                              Qt::QueuedConnection,
                              Q_ARG(QString,"192.168.137.124"),
                              Q_ARG(quint16,12345));
    return true;
}

ZTcpImageWidget::~ZTcpImageWidget()
{
    if(m_imageLabel)
    {
        delete this->m_imageLabel;
    }
    if(m_hLayout)
    {
        delete m_hLayout;
    }
    if(m_thread->isRunning())
    {
        m_worker->disconnFromServer();
        m_thread->quit();
        m_thread->wait();
    }
    delete m_worker;
}
void ZTcpImageWidget::updateImage(const QImage &image)
{
    QPixmap pixmap=QPixmap::fromImage(image);
    //m_imageLabel->setPixmap(pixmap.scaled(m_imageLabel->size(),Qt::KeepAspectRatio,Qt::SmoothTransformation));
    m_imageLabel->setPixmap(pixmap);
}
void ZTcpImageWidget::updateStatus(const QString &msg)
{

}
void ZTcpImageWidget::errorMessage(const QString &msg)
{

}