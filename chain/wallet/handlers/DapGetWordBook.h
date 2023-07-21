#ifndef DAPGETWORDBOOK_H
#define DAPGETWORDBOOK_H

#include "DapAbstractCommand.h"
#include "WordsBookManager/WordsBook.h"
#include <QThread>


class DapGetWordBook : public DapAbstractCommand
{
    Q_OBJECT
public:
    /// Overloaded constructor.
    /// @param asServiceName Service name.
    /// @param parent Parent.
    /// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
    explicit DapGetWordBook(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());
    ~DapGetWordBook();

private:
    WordsBook * s_wordsBook;
    QThread *s_thrBook;
signals:
    void sigInit();
    void sigUpdateValues();

public slots:
    /// Send a response to the client.
    /// @details Performed on the service side.
    /// @param arg1...arg10 Parameters.
    /// @return Reply to client.
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};
#endif // DAPGETWORDBOOK_H
