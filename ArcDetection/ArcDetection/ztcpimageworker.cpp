#include "ztcpimageworker.h"
#include <QImage>

ZTcpImageWorker::ZTcpImageWorker(QObject *parent)
    : QObject{parent}
{
    m_socket=new QTcpSocket(this);
    connect(m_socket,&QTcpSocket::connected,this,&ZTcpImageWorker::onConnected);
    connect(m_socket,&QTcpSocket::disconnected,this,&ZTcpImageWorker::onDisconnected);
    connect(m_socket,&QTcpSocket::readyRead,this,&ZTcpImageWorker::onReadyRead);
    connect(m_socket,&QTcpSocket::errorOccurred,this,&ZTcpImageWorker::onError);
}
ZTcpImageWorker::~ZTcpImageWorker()
{
    if(m_socket->state()==QAbstractSocket::ConnectedState)
    {
        m_socket->disconnectFromHost();
    }
}
void ZTcpImageWorker::connToServer(const QString &host, quint16 port)
{
    m_socket->connectToHost(host,port);
    emit statusMessage(tr("Connecting to %1:%2...").arg(host).arg(port));
}
void ZTcpImageWorker::disconnFromServer()
{
    m_socket->disconnectFromHost();
}

void ZTcpImageWorker::onConnected()
{
    emit statusMessage(tr("Connected to server."));
}
void ZTcpImageWorker::onDisconnected()
{
    emit statusMessage(tr("Disconnected from server."));
}
void ZTcpImageWorker::onError(QAbstractSocket::SocketError socketError)
{
    Q_UNUSED(socketError);
    emit errorOccured(m_socket->errorString());
}
void ZTcpImageWorker::onReadyRead()
{
    m_buffer.append(m_socket->readAll());
    parseImageFromBuffer();
}
bool ZTcpImageWorker::parseImageFromBuffer()
{
    //int width; 800
    //int height; 600
    //int channels; 1
    //int color_mode; 1=gray, 2=RGB.
    //int pixel_len; 800*600*1=480000.

    //although in camera side bits_per_pixel=10,
    //but Qt widgets does not support 16-bits display,
    //so 16-bits is converted to 8-bits in camera side.
    //so here each pixel is 8-bits, (1 bytes).
    int bytesPerPixel=1;

    const int header_size=20; //5*sizeof(int)=20.
    if(m_buffer.size()<header_size)
    {
        return false; //more data is needed.
    }

    QDataStream stream(m_buffer);
    stream.setByteOrder(QDataStream::BigEndian);
    quint32 width;
    quint32 height;
    quint32 channels;
    quint32 color_mode;
    quint32 pixel_len;
    stream>>width;
    stream>>height;
    stream>>channels;
    stream>>color_mode;
    stream>>pixel_len;

    //check whether buffer holds all complete frame data.
    if(static_cast<quint32>(m_buffer.size())<(header_size+pixel_len))
    {
        return false;
    }

    qDebug("width:%d,height:%d,channels:%d,color_mode:%d,pixel_len:%d\n",width,height,channels,color_mode,pixel_len);
    qDebug()<<"m_buffer,size="<<m_buffer.size();

    //skip the first 20 bytes header.
    const uchar* rawData=reinterpret_cast<const uchar*>(m_buffer.constData())+header_size;
    int bytesPerLine=width*bytesPerPixel;

    // qDebug("1st, %02x %02x\n",rawData[0],rawData[1]);
    // qDebug("2nd, %02x %02x\n",rawData[2],rawData[3]);
    // qDebug("3rd, %02x %02x\n",rawData[4],rawData[5]);
    // qDebug("4th, %02x %02x\n",rawData[6],rawData[7]);
    // qDebug("5th, %02x %02x\n",rawData[8],rawData[9]);

    //Even if you construct the QImage correctly,
    //Qt widgets (like QLabel or QGraphicsView) cannot directly display Format_Grayscale16.
    //They typically expect 8-bit formats (Format_Grayscale8 or Format_RGB32).
    QImage image(rawData,width,height,bytesPerLine,QImage::Format_Grayscale8);
    emit imgReceived(image);

    m_buffer.clear();
    // qDebug()<<"clear m_buffer,size="<<m_buffer.size();
    return true;
}