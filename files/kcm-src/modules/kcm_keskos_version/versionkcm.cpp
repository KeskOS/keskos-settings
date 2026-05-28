#include "versionkcm.h"

#include <KPluginFactory>

#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QVariantMap>

K_PLUGIN_CLASS_WITH_JSON(VersionKcm, "kcm_keskos_version.json")

namespace
{
QString firstLineOf(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return {};
    }

    QTextStream stream(&file);
    return stream.readLine().trimmed();
}

QString firstValue(const QString &text, const QString &prefix)
{
    const QStringList lines = text.split(u'\n', Qt::SkipEmptyParts);
    for (const QString &line : lines) {
        if (line.trimmed().startsWith(prefix)) {
            return line.section(u':', 1).trimmed();
        }
    }
    return {};
}

QString graphicsPlatform()
{
    const QString sessionType = qEnvironmentVariable("XDG_SESSION_TYPE").trimmed();
    if (sessionType.compare(QStringLiteral("wayland"), Qt::CaseInsensitive) == 0) {
        return QStringLiteral("Wayland");
    }
    if (sessionType.compare(QStringLiteral("x11"), Qt::CaseInsensitive) == 0) {
        return QStringLiteral("X11");
    }
    return sessionType.isEmpty() ? QStringLiteral("unavailable") : sessionType;
}
}

VersionKcm::VersionKcm(QObject *parent, const KPluginMetaData &data)
    : KeskModuleBase(parent, data)
{
    refresh();
}

QVariantList VersionKcm::infoEntries() const
{
    return m_infoEntries;
}

void VersionKcm::refresh()
{
    m_branding = readBranding();
    const QMap<QString, QString> osRelease = readKeyValueFile(QStringLiteral("/etc/os-release"));
    const QString versionName = m_branding.brandLine;
    const QString buildLayer = m_branding.layerName.isEmpty() ? (m_branding.layer.isEmpty() ? QStringLiteral("unavailable") : m_branding.layer) : m_branding.layerName;
    const QString updateChannel = m_branding.channel;
    const QString buildId = m_branding.buildId;
    const QString accentColor = m_branding.accentColor;
    const QString isoBuildDate =
        osRelease.value(QStringLiteral("BUILD_DATE"),
        osRelease.value(QStringLiteral("IMAGE_BUILD_DATE"),
        QStringLiteral("unavailable")));

    QString gitCommit = QStringLiteral("unavailable");
    const QStringList sourceRoots = {
        QDir::homePath() + QStringLiteral("/.local/share/keskos/source"),
        QStringLiteral("/usr/local/share/keskos/source"),
        QStringLiteral("/usr/share/keskos/source")
    };
    const QString git = findExecutable({QStringLiteral("git")});
    if (!git.isEmpty()) {
        for (const QString &sourceRoot : sourceRoots) {
            if (!QFile::exists(sourceRoot + QStringLiteral("/.git"))) {
                continue;
            }
            const CommandResult gitResult = runCommand(git, {QStringLiteral("-C"), sourceRoot, QStringLiteral("rev-parse"), QStringLiteral("--short"), QStringLiteral("HEAD")}, 10000);
            if (gitResult.started && gitResult.finished && gitResult.exitCode == 0 && !gitResult.stdOut.isEmpty()) {
                gitCommit = gitResult.stdOut;
                break;
            }
        }
    }

    const QString uname = findExecutable({QStringLiteral("uname")});
    const QString kernel = uname.isEmpty() ? QStringLiteral("unavailable") : runCommand(uname, {QStringLiteral("-r")}, 5000).stdOut;

    const QString plasmashell = findExecutable({QStringLiteral("plasmashell")});
    const QString plasmaVersion = plasmashell.isEmpty() ? QStringLiteral("unavailable") : runCommand(plasmashell, {QStringLiteral("--version")}, 10000).stdOut;

    const QString kfconfig = findExecutable({QStringLiteral("kf6-config")});
    const QString frameworksVersion = kfconfig.isEmpty() ? QStringLiteral("unavailable") : runCommand(kfconfig, {QStringLiteral("--version")}, 10000).stdOut;

    const QString lscpu = findExecutable({QStringLiteral("lscpu")});
    const QString cpuText = lscpu.isEmpty() ? QString() : runCommand(lscpu, {}, 10000).stdOut;
    const QString cpuModel = cpuText.isEmpty() ? QStringLiteral("unavailable") : firstValue(cpuText, QStringLiteral("Model name"));

    const QString freeCmd = findExecutable({QStringLiteral("free")});
    const QString freeText = freeCmd.isEmpty() ? QString() : runCommand(freeCmd, {QStringLiteral("-h")}, 10000).stdOut;
    QString ram = QStringLiteral("unavailable");
    for (const QString &line : freeText.split(u'\n', Qt::SkipEmptyParts)) {
        if (line.trimmed().startsWith(QStringLiteral("Mem:"))) {
            const QStringList parts = line.simplified().split(u' ');
            if (parts.size() >= 2) {
                ram = parts.at(1);
            }
            break;
        }
    }

    const QString df = findExecutable({QStringLiteral("df")});
    const QString dfText = df.isEmpty() ? QString() : runCommand(df, {QStringLiteral("-h"), QStringLiteral("/")}, 10000).stdOut;
    QString disk = QStringLiteral("unavailable");
    const QStringList dfLines = dfText.split(u'\n', Qt::SkipEmptyParts);
    if (dfLines.size() >= 2) {
        const QStringList parts = dfLines.at(1).simplified().split(u' ');
        if (parts.size() >= 5) {
            disk = QStringLiteral("%1 total, %2 used, %3 available").arg(parts.at(1), parts.at(2), parts.at(3));
        }
    }

    const QString lspci = findExecutable({QStringLiteral("lspci")});
    const QString lspciText = lspci.isEmpty() ? QString() : runCommand(lspci, {}, 10000).stdOut;
    QString gpu = QStringLiteral("unavailable");
    for (const QString &line : lspciText.split(u'\n', Qt::SkipEmptyParts)) {
        if (line.contains(QStringLiteral("VGA compatible controller")) ||
            line.contains(QStringLiteral("3D controller")) ||
            line.contains(QStringLiteral("Display controller"))) {
            gpu = line.section(QStringLiteral(": "), 1);
            break;
        }
    }

    QVariantList nextEntries;
    const auto addEntry = [&nextEntries](const QString &label, const QString &value) {
        nextEntries.append(QVariantMap{
            {QStringLiteral("label"), label},
            {QStringLiteral("value"), value.isEmpty() ? QStringLiteral("unavailable") : value}
        });
    };

    addEntry(QStringLiteral("OS"), versionName);
    addEntry(QStringLiteral("Layer"), buildLayer);
    addEntry(QStringLiteral("Channel"), updateChannel);
    addEntry(QStringLiteral("Build"), buildId);
    addEntry(QStringLiteral("Accent"), accentColor);
    addEntry(QStringLiteral("ISO build date"), isoBuildDate);
    addEntry(QStringLiteral("Git commit/build ID"), gitCommit);
    addEntry(QStringLiteral("Base system"), osRelease.value(QStringLiteral("NAME"), QStringLiteral("Arch Linux")));
    addEntry(QStringLiteral("Kernel version"), kernel);
    addEntry(QStringLiteral("KDE Plasma version"), plasmaVersion);
    addEntry(QStringLiteral("KDE Frameworks version"), frameworksVersion);
    addEntry(QStringLiteral("Qt version"), QString::fromLatin1(qVersion()));
    addEntry(QStringLiteral("Graphics platform"), graphicsPlatform());
    addEntry(QStringLiteral("CPU"), cpuModel);
    addEntry(QStringLiteral("GPU"), gpu);
    addEntry(QStringLiteral("RAM"), ram);
    addEntry(QStringLiteral("Disk"), disk);

    m_infoEntries = nextEntries;
    Q_EMIT infoChanged();
}

void VersionKcm::openWebsite()
{
    openExternalUrl(m_branding.homeUrl, QStringLiteral("Could not open browser. Visit the KeskOS website manually."));
}

void VersionKcm::openDocs()
{
    openExternalUrl(m_branding.documentationUrl, QStringLiteral("Could not open browser. Visit the KeskOS docs manually."));
}

void VersionKcm::openGitHub()
{
    openExternalUrl(m_branding.bugReportUrl, QStringLiteral("Could not open browser. Visit the KeskOS support link manually."));
}

#include "versionkcm.moc"
