#ifndef DAPCERTIFICATEMANAGERCOMMNADS_H
#define DAPCERTIFICATEMANAGERCOMMNADS_H


#include <QObject>
#include <QString>
#include "DapAbstractCommand.h"
#include "CertificateManager/DapCertificateCommands.h"
#include "CertificateManager/DapCertificateType.h"
#include "Helpers/CellframeNodeConfig.h"


class DapCertificateManagerCommands : public DapAbstractCommand
{
    Q_OBJECT          //need
public:
    DapCertificateManagerCommands(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

#endif // DapCertificateManagerCommands_H
