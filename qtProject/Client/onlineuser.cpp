#include "client.h"
#include "onlineuser.h"
#include "ui_onlineuser.h"

#include <QMessageBox>

OnlineUser::OnlineUser(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::OnlineUser)
{
    ui->setupUi(this);
}

OnlineUser::~OnlineUser()
{
    delete ui;
}

void OnlineUser::updateLW(QStringList userList)
{
    ui->listWidget->clear();
    ui->listWidget->addItems(userList);
}

void OnlineUser::on_listWidget_itemDoubleClicked(QListWidgetItem *item)
{
    QString strCurName = Client::getInstance().m_strLoginName;
    QString strTarName = item->text();
    if (strCurName == strTarName) {
            QMessageBox::warning(this, "提示", "不能添加自己为好友");
            return;  // 直接返回，不发送请求
        }
    PDU* pdu = mkPDU();
    pdu->uiType = ENUM_TYPE_ADD_FRIEND_REQUEST;
    memcpy(pdu->caData, strCurName.toStdString().c_str(), 32);
    memcpy(pdu->caData+32, strTarName.toStdString().c_str(), 32);
    Client::getInstance().sendMsg(pdu);
}
