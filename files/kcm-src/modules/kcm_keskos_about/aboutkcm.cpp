#include "aboutkcm.h"

#include <KPluginFactory>

K_PLUGIN_CLASS_WITH_JSON(AboutKcm, "kcm_keskos_about.json")

AboutKcm::AboutKcm(QObject *parent, const KPluginMetaData &data)
    : KeskModuleBase(parent, data)
    , m_branding(readBranding())
{
}

QString AboutKcm::brandLine() const
{
    return m_branding.brandLine;
}

QString AboutKcm::homeUrl() const
{
    return m_branding.homeUrl;
}

QString AboutKcm::documentationUrl() const
{
    return m_branding.documentationUrl;
}

QString AboutKcm::bugReportUrl() const
{
    return m_branding.bugReportUrl;
}

void AboutKcm::openWebsite()
{
    openExternalUrl(m_branding.homeUrl, QStringLiteral("Could not open browser. Visit the KeskOS website manually."));
}

void AboutKcm::openDocs()
{
    openExternalUrl(m_branding.documentationUrl, QStringLiteral("Could not open browser. Visit the KeskOS docs manually."));
}

void AboutKcm::openGitHub()
{
    openExternalUrl(m_branding.bugReportUrl, QStringLiteral("Could not open browser. Visit the KeskOS support link manually."));
}

#include "aboutkcm.moc"
