#pragma once
#include <QDir>
#include <QFileInfo>
#include <QSaveFile>

namespace IntroState {
inline bool eligible(bool automatic, bool live, bool completed) {
    return !automatic || (!live && !completed);
}
inline QString marker(const QString &directory) { return directory + "/amethyst-3015.done"; }
inline bool completed(const QString &directory) { return QFileInfo::exists(marker(directory)); }
inline bool finish(const QString &directory, const QByteArray &reason) {
    if (!QDir().mkpath(directory)) return false;
    QSaveFile file(marker(directory));
    return file.open(QIODevice::WriteOnly) && file.write(reason + '\n') == reason.size() + 1 && file.commit();
}
}
