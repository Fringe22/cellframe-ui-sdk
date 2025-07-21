#ifndef DAPSAVELOGCOMMAND_H
#define DAPSAVELOGCOMMAND_H

#include <QFile>
#include <QFileInfo>
#include <QDir>

#include "DapAbstractCommand.h"

class DapExportLogCommand : public DapAbstractCommand
{

public:

    explicit DapExportLogCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

#endif // DAPSAVELOGCOMMAND_H
