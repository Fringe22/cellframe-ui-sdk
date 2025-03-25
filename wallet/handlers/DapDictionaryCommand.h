#ifndef DAPDICTIONARYCOMMAND_H
#define DAPDICTIONARYCOMMAND_H

#include "DapAbstractCommand.h"
#include "../autocomplete/HelpDictionaryServiceController.h"

#include "DapPathDefines.h"

class DapDictionaryCommand : public DapAbstractCommand
{
    Q_OBJECT
public:
    explicit DapDictionaryCommand(const QString &asServiceName, QObject *parent = nullptr, const QString &asCliPath = QString());

    ~DapDictionaryCommand();
public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;
protected:
    void initRegularRequestController() override;
private:
    QJsonDocument getData();

    void updateCerts();
    void updateTokens();
    void updateMempoolTokens();
    void updateChains();

    void updateData();
    void updateVersionNode(bool isUpdate = true);
private slots:
    void slotUpdateVersionNode();

private:
    HelpDictionaryServiceController* m_dictionary = nullptr;

    bool m_walletsReceived = false;
    bool m_networksReceived = false;

    QStringList m_pubCertName;
    QStringList m_privCertName;
    // network chains
    QMap<QString, QStringList> m_chains;
    // <wallet, network>, tickers
    QMap<QPair<QString, QString>, QStringList> m_tokensTicker;
    // net, tickers
    QMap<QString, QStringList> m_mempoolTokensTicker;
};

#endif // DAPDICTIONARYCOMMAND_H
