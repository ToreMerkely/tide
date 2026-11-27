#ifndef PROJECTWALK_H
#define PROJECTWALK_H

#include <QSet>
#include <QString>
#include <functional>

// Calls visit(absolutePath, relativePath) for every file under rootPath.
// Ignored directories, the top-level build/ and any __pycache__ are never
// entered, so their size costs nothing.
void walkProjectFiles(const QString &rootPath,
                      const QSet<QString> &ignoredAbsolutePaths,
                      const std::function<void(const QString &, const QString &)> &visit);

#endif
