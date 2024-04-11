#pragma once
#include <QObject>
#include <QDateTime>
#include "../DapAbstractCommand.h"

class DapCommandStackManager : public QObject
{
    Q_OBJECT
public:
    using RespondCallback = std::function<QVariant(const QVariant&)>;
    using InfoCallback = std::function<QString(const QStringList&)>;

    DapCommandStackManager(const DapAbstractCommand* command);

    void setParentCalback(RespondCallback handler) {m_parentCallback = handler;}
    void setCommandCalback(RespondCallback handler) {m_commandCallback = handler;}

    void setWalletNameCalback(InfoCallback handler) {m_walletNameCallback = handler;}
    void setNetworkNameCalback(InfoCallback handler) {m_networkNameCallback = handler;}
 public slots:
     QVariant respondToClient(const QVariant &args = QVariant());
private:
    QString m_nameCommand = "";

    RespondCallback m_parentCallback = nullptr;
    RespondCallback m_commandCallback = nullptr;

    InfoCallback m_walletNameCallback = nullptr;
    InfoCallback m_networkNameCallback = nullptr;
};

