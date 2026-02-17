#include "DapExportLogCommand.h"
#include "Factory/CommandRegistration.h"

DapExportLogCommand::DapExportLogCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

QVariant DapExportLogCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QStringList params = args.toStringList();

    // Validate parameters
    if (params.size() < 2)
    {
        qWarning() << "DapExportLogCommand: Invalid parameters count";
        return false;
    }

    QString sourcePath = params[0];
    QString targetPath = params[1];

    // Check source file existence
    QFileInfo sourceInfo(sourcePath);
    if (!sourceInfo.exists())
    {
        qWarning() << "Source log file does not exist:" << sourcePath;
        return false;  // Preserve target file
    }

    if (!sourceInfo.isFile())
    {
        qWarning() << "Source path is not a file:" << sourcePath;
        return false;
    }

    // Check source file read permissions
    if (!sourceInfo.isReadable())
    {
        qWarning() << "Source file is not readable:" << sourcePath;
        return false;
    }

    // Check target directory permissions
    QFileInfo targetInfo(targetPath);
    QDir targetDir = targetInfo.dir();
    
    if (!targetDir.exists())
    {
        qWarning() << "Target directory does not exist:" << targetDir.path();
        return false;
    }

    // Check if target directory is writable using QFileInfo
    QFileInfo targetDirInfo(targetDir.path());
    if (!targetDirInfo.isWritable())
    {
        qWarning() << "Target directory is not writable:" << targetDir.path();
        return false;
    }

    // If target file exists, check if it's writable
    if (targetInfo.exists() && !targetInfo.isWritable())
    {
        qWarning() << "Target file exists but is not writable:" << targetPath;
        return false;
    }

    // Simple and reliable file copy
    QFile sourceFile(sourcePath);
    QFile targetFile(targetPath);
    
    if (!sourceFile.open(QIODevice::ReadOnly))
    {
        qWarning() << "Cannot open source file for reading:" << sourceFile.errorString();
        return false;
    }
    
    if (!targetFile.open(QIODevice::WriteOnly))
    {
        qWarning() << "Cannot open target file for writing:" << targetFile.errorString();
        sourceFile.close();
        return false;
    }
    
    // Copy data in chunks
    const qint64 bufferSize = 8192;  // 8KB chunks
    char buffer[bufferSize];
    qint64 totalBytes = 0;
    
    while (!sourceFile.atEnd())
    {
        qint64 bytesRead = sourceFile.read(buffer, bufferSize);
        if (bytesRead < 0)
        {
            qWarning() << "Error reading source file:" << sourceFile.errorString();
            sourceFile.close();
            targetFile.close();
            return false;
        }
        
        qint64 bytesWritten = targetFile.write(buffer, bytesRead);
        if (bytesWritten != bytesRead)
        {
            qWarning() << "Error writing target file:" << targetFile.errorString();
            sourceFile.close();
            targetFile.close();
            return false;
        }
        
        totalBytes += bytesWritten;
    }
    
    sourceFile.close();
    targetFile.close();
    
    // Force flush and sync to ensure files are properly closed
    sourceFile.flush();
    targetFile.flush();
    
    // Additional verification
    if (sourceFile.isOpen())
    {
        qWarning() << "Source file is still open after close!";
        sourceFile.close();
    }
    
    if (targetFile.isOpen())
    {
        qWarning() << "Target file is still open after close!";
        targetFile.close();
    }
    
    return true;
}

REGISTER_COMMAND_READ(DapExportLogCommand, "general")
