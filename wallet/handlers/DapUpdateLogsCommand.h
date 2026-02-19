#ifndef DAPUPDATELOGSCOMMAND_H
#define DAPUPDATELOGSCOMMAND_H

#include <string>
#include <deque>

#include "DapAbstractCommand.h"

#define DEFAULT_BUFFER_SIZE 20

class DapUpdateLogsCommand : public DapAbstractCommand
{
public:
    explicit DapUpdateLogsCommand(const std::string& asServicename,
        const std::string& asLogFile = std::string());

    DapJsonValue executeCommand(const DapJsonObject& params) override;

protected:
    void readLogFile();

private:
    size_t m_seekFile = 0;
    int m_bufferSize = DEFAULT_BUFFER_SIZE;
    std::deque<std::string> m_bufLog;
    std::string m_csLogFile;
};

#endif // DAPUPDATELOGSCOMMAND_H
