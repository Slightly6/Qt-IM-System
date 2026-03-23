#include "Task.h"
#include "OperateDB.h"   // 改成大写 O
#include <QDebug>
#include <QMutex>
#include <QThread>

static QMutex dbMutex;

Task::Task(QTcpSocket* socket, PDU* pdu)
{
    m_socket = socket;
    m_pdu = pdu;
    setAutoDelete(true);
}

Task::~Task()
{
    if (m_pdu) {
        free(m_pdu);
        m_pdu = nullptr;
    }
}

void Task::run()
{
    switch (m_pdu->uiType) {
    case ENUM_TYPE_REGIST_REQUEST:
        handleRegist();
        break;
    case ENUM_TYPE_LOGIN_REQUEST:
        handleLogin();
        break;
    default:
        free(m_pdu);
        break;
    }
}

void Task::handleRegist()
{
    char strName[32] = {'\0'};
    char strPwd[32] = {'\0'};
    memcpy(strName, m_pdu->caData, 32);
    memcpy(strPwd, m_pdu->caData + 32, 32);

    dbMutex.lock();
    bool ret = OperateDB::getInstance().handleRegist(strName, strPwd);
    dbMutex.unlock();

    PDU* respdu = mkPDU(0);
    memcpy(respdu->caData, &ret, sizeof(bool));
    respdu->uiType = ENUM_TYPE_REGIST_RESPOND;

    emit sendData(m_socket, respdu);

    qDebug() << "线程" << QThread::currentThreadId() << "处理注册请求:" << strName << "结果:" << ret;

    free(m_pdu);
    m_pdu = nullptr;
}

void Task::handleLogin()
{
    char strName[32] = {'\0'};
    char strPwd[32] = {'\0'};
    memcpy(strName, m_pdu->caData, 32);
    memcpy(strPwd, m_pdu->caData + 32, 32);

    dbMutex.lock();
    bool ret = OperateDB::getInstance().handleLogin(strName, strPwd);
    dbMutex.unlock();

    PDU* respdu = mkPDU(0);
    memcpy(respdu->caData, &ret, sizeof(bool));
    respdu->uiType = ENUM_TYPE_LOGIN_RESPOND;

    emit sendData(m_socket, respdu);

    qDebug() << "线程" << QThread::currentThreadId() << "处理登录请求:" << strName << "结果:" << ret;

    free(m_pdu);
    m_pdu = nullptr;
}
