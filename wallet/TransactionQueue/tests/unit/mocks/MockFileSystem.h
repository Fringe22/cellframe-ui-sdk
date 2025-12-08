#pragma once

#include <QString>
#include <QMap>
#include <QByteArray>

/**
 * @brief Mock file system for testing save/load operations without real file I/O
 */
class MockFileSystem
{
public:
    static MockFileSystem& instance()
    {
        static MockFileSystem s_instance;
        return s_instance;
    }

    void reset()
    {
        m_files.clear();
        m_writeCount = 0;
        m_readCount = 0;
    }

    void writeFile(const QString& path, const QByteArray& data)
    {
        m_files[path] = data;
        m_writeCount++;
    }

    QByteArray readFile(const QString& path) const
    {
        m_readCount++;
        return m_files.value(path);
    }

    bool fileExists(const QString& path) const
    {
        return m_files.contains(path);
    }

    void removeFile(const QString& path)
    {
        m_files.remove(path);
    }

    int writeCount() const { return m_writeCount; }
    int readCount() const { return m_readCount; }

    const QMap<QString, QByteArray>& allFiles() const { return m_files; }

private:
    MockFileSystem() = default;
    QMap<QString, QByteArray> m_files;
    mutable int m_writeCount = 0;
    mutable int m_readCount = 0;
};

