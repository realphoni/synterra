#pragma once
#include <QRegularExpression>
#include <QStringList>

namespace AppSearch {
inline QString normalized(QString text) {
    text = text.normalized(QString::NormalizationForm_KD).toCaseFolded();
    text.remove(QRegularExpression("\\p{M}"));
    return text.simplified();
}
// Lower scores appear first; -1 means one or more words were not found.
inline int rank(const QString &query, const QString &name, const QString &description,
                const QString &id, const QStringList &keywords) {
    const auto needle = normalized(query), title = normalized(name);
    if (needle.isEmpty()) return 100;
    const auto tags = normalized(keywords.join(' '));
    const auto detail = normalized(description), identity = normalized(id);
    int score = 0;
    for (const auto &word : needle.split(' ', Qt::SkipEmptyParts)) {
        if (title.contains(word)) score += 1;
        else if (tags.contains(word)) score += 10;
        else if (detail.contains(word)) score += 20;
        else if (identity.contains(word)) score += 30;
        else return -1;
    }
    if (title == needle) return 0;
    if (title.startsWith(needle)) return 1;
    if (title.contains(needle)) return 2;
    return 10 + score;
}
}
