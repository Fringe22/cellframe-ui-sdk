#include "DapGetWordBook.h"

#ifdef Q_OS_WIN
#include "registry.h"
#endif

DapGetWordBook::DapGetWordBook(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
    s_thrBook = new QThread();
    s_wordsBook = new WordsBook(asCliPath);
    s_wordsBook->moveToThread(s_thrBook);
    s_thrBook->start();

    connect(this, &DapGetWordBook::sigInit, s_wordsBook, &WordsBook::initBook,
                                Qt::QueuedConnection);
    connect(this, &DapGetWordBook::sigUpdateValues, s_wordsBook, &WordsBook::updateValues,
                                Qt::QueuedConnection);
}

DapGetWordBook::~DapGetWordBook()
{
    s_thrBook->quit();
    s_thrBook->wait();

    delete s_thrBook, s_wordsBook;
}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1...arg10 Parameters.
/// @return Reply to client.
QVariant DapGetWordBook::respondToClient(const QVariant &args)
{
    QStringList params = args.toStringList();

    qDebug() << "DapGetWordBook::respondToClient";

    QVariantList res;

    if(params[0] == "init")
        emit sigInit();
    else if (params[0] == "updateValues")
        emit sigUpdateValues();
    else
        res = s_wordsBook->getTreeWords(params[0]);

    QByteArray resByte;
    QDataStream streamer(&resByte, QIODevice::WriteOnly);
    streamer << res;

    return resByte.toHex();
}


