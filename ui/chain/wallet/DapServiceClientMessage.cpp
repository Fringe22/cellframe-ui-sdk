#include "DapServiceClientMessage.h"
QString str;
DapServiceClientMessage::DapServiceClientMessage(QObject * parent)
    :DapServiceClient(str, parent)
{

}

void DapServiceClientMessage::messageBox(QString str)
{
    QMessageBox::critical(Q_NULLPTR, BRAND_STRING,str,QMessageBox::Ok);
}
