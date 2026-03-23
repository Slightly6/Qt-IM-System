#ifndef TASK_H
#define TASK_H

#include <QRunnable>
#include <QTcpSocket>
#include "protocol.h"
#include <QObject>


class Task : public QObject, public QRunnable
{
    Q_OBJECT
public:
    Task(QTcpSocket* socket, PDU* pdu);
    ~Task();
    void run() override;

signals:
    void sendData(QTcpSocket* socket, PDU* pdu);

private:
    QTcpSocket* m_socket;
    PDU* m_pdu;
    void handleRegist();
    void handleLogin();
};

#endif
