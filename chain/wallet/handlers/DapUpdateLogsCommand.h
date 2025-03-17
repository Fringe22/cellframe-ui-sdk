#ifndef DAPUPDATELOGSCOMMAND_H
#define DAPUPDATELOGSCOMMAND_H

#include <QFile>
#include <QFileInfo>
#include <QFileSystemWatcher>
#include <QDateTime>

#include "DapAbstractCommand.h"

#define DEFAULT_BUFFER_SIZE 20

class DapUpdateLogsCommand : public DapAbstractCommand
{
    ///The cursor position from which to start reading the file.
    qint64 m_seekFile {0};
    ///The number of rows that are stored in memory.
    int m_bufferSize {DEFAULT_BUFFER_SIZE};
    ///The container with the lines from the log.
    QStringList m_bufLog;

    const QString m_csLogFile;
    ///Monitors changes in the log file.

    uint64_t m_saveTime;

public:

    explicit DapUpdateLogsCommand(const QString &asServicename, QObject *parent, const QString &asLogFile = QString());

protected slots:
    ///The slot reads logs to the buffer.
    void readLogFile();

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

#endif // DAPUPDATELOGSCOMMAND_H
