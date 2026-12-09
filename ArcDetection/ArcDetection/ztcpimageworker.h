#ifndef ZTCPIMAGEWORKER_H
#define ZTCPIMAGEWORKER_H

#include <QObject>
#include <QAbstractSocket>
#include <QTcpSocket>
#include <QImage>
class ZTcpImageWorker : public QObject
{
    Q_OBJECT
public:
    explicit ZTcpImageWorker(QObject *parent = nullptr);
    ~ZTcpImageWorker();

public slots:
    void connToServer(const QString &host, quint16 port);
    void disconnFromServer();

signals:
    void imgReceived(const QImage &img);
    void statusMessage(const QString &msg);
    void errorOccured(const QString &error);
private slots:
    void onConnected();
    void onDisconnected();
    void onError(QAbstractSocket::SocketError socketError);
    void onReadyRead();
private:
    QTcpSocket *m_socket;
    QByteArray m_buffer;

    bool parseImageFromBuffer();
    QImage m_image;
};

#endif // ZTCPIMAGEWORKER_H
