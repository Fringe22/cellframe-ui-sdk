#ifndef DAPDICTIONARYCOMMAND_H
#define DAPDICTIONARYCOMMAND_H

#include "DapAbstractCommand.h"
#include "../autocomplete/HelpDictionaryServiceController.h"

class DapDictionaryCommand : public DapAbstractCommand
{
    Q_OBJECT
public:
    explicit DapDictionaryCommand(const QString &asServiceName, QObject *parent = nullptr, const QString &asCliPath = QString());

    ~DapDictionaryCommand();
public slots:
    /// Send a response to the client.
    /// @details Performed on the service side.
    /// @param arg1...arg10 Parameters.
    /// @return Reply to client.
    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    HelpDictionaryServiceController* m_dictionary = nullptr;
};

#endif // DAPDICTIONARYCOMMAND_H
