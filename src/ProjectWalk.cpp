#include "ProjectWalk.h"
#include <QDir>
#include <QDirIterator>
#include <QFileInfo>
#include <QStringList>

void walkProjectFiles(const QString &rootPath,
                      const QSet<QString> &ignoredAbsolutePaths,
                      const std::function<void(const QString &, const QString &)> &visit)
{
    const QString root = QDir::cleanPath(rootPath);
    const qsizetype relativeStart = root.endsWith('/') ? root.size() : root.size() + 1;

    QStringList pending{root};
    while (!pending.isEmpty()) {
        const QString dir = pending.takeLast();
        QDirIterator it(dir, QDir::Files | QDir::Dirs | QDir::Hidden | QDir::NoDotAndDotDot);
        while (it.hasNext()) {
            it.next();
            const QString absolute = it.filePath();
            if (ignoredAbsolutePaths.contains(absolute))
                continue;
            const QFileInfo info = it.fileInfo();
            if (info.isDir()) {
                // A symlinked directory is not followed: it may loop or leave the project.
                if (info.isSymLink())
                    continue;
                const QString name = it.fileName();
                if (name == "__pycache__" || (dir == root && name == "build"))
                    continue;
                pending.append(absolute);
            } else {
                visit(absolute, absolute.mid(relativeStart));
            }
        }
    }
}
