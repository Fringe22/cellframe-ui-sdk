#pragma once

#include "DapAbstractCommand.h"

class DapVoitingDumpCommand : public DapAbstractCommand
{
public:
    explicit DapVoitingDumpCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    const QRegularExpression REGULAR_HASH = QRegularExpression(R"(Dump of voting (.\S+):)");
    const QRegularExpression REGULAR_VOTE = QRegularExpression(R"((\S+)\)  (.+))");
    const QRegularExpression REGULAR_VOTE_PERCENT = QRegularExpression(R"(Votes: (.+) \((.+)\%\))");
    const QRegularExpression REGULAR_VOTE_WEIGHT = QRegularExpression(R"(Weight: (.+) \((.+)\) (.\S+) \((.+)\%\))");

    const QRegularExpression REGULAR_TOTAL_NUMBER = QRegularExpression(R"(Total number of votes: (.+))");
    const QRegularExpression REGULAR_TOTAL_WIDTH = QRegularExpression(R"(Total weight: (.+) \((.+)\) (.+))");
};
