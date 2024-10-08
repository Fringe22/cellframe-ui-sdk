#ifndef ANDROID_HELPERS_FS_H
#define ANDROID_HELPERS_FS_H

#include <QFile>
#include <QDir>
#include <QtAndroid>

namespace dap_android {
namespace fs {

    QDir getApplicationFilesStorageDir();
}
}

#endif