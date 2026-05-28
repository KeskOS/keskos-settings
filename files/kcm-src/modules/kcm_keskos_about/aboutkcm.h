#pragma once

#include "keskmodulebase.h"

class AboutKcm : public KeskModuleBase
{
    Q_OBJECT
    Q_PROPERTY(QString brandLine READ brandLine CONSTANT)
    Q_PROPERTY(QString homeUrl READ homeUrl CONSTANT)
    Q_PROPERTY(QString documentationUrl READ documentationUrl CONSTANT)
    Q_PROPERTY(QString bugReportUrl READ bugReportUrl CONSTANT)

public:
    explicit AboutKcm(QObject *parent, const KPluginMetaData &data);

    QString brandLine() const;
    QString homeUrl() const;
    QString documentationUrl() const;
    QString bugReportUrl() const;

    Q_INVOKABLE void openWebsite();
    Q_INVOKABLE void openDocs();
    Q_INVOKABLE void openGitHub();

private:
    BrandingInfo m_branding;
};
