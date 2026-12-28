/**
 * @file        utils/resources.cpp
 * @brief       Helper functions for resolving resource paths
 * @author      Justin Scott
 * @date        2026-05-10
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#include <utils/resources.hpp>

namespace utils::resources
{
Icon::paths Icon::toPaths (Qt::ColorScheme scheme) const
    {
    Q_ASSERT (Qt::ColorScheme::Unknown != scheme);

    paths   paths;

    QString schemeName  = Qt::ColorScheme::Dark == scheme ? "dark" : "light";
    QString basePath    = makePath (RESOURCE_ICON, schemeName + "/" + m_subPath);
    QString defaultPath = basePath + ".svg";
    QString onPath      = basePath + "-on.svg";
    QString offPath     = basePath + "-off.svg";

    if (not QFile::exists (defaultPath) &&
        not QFile::exists (onPath))
        {
        basePath    = makePath (RESOURCE_ICON, "common/" + m_subPath);
        defaultPath = basePath + ".svg";
        onPath      = basePath + "-on.svg";
        offPath     = basePath + "-off.svg";
        }

    if (QFile::exists (defaultPath))
        {
        paths.def = std::move (defaultPath);
        }

    if (QFile::exists (onPath))
        {
        paths.on = std::move (onPath);
        }

    if (QFile::exists (offPath))
        {
        paths.off = std::move (offPath);
        }

    return paths;
    }

QIcon Icon::toIcon (Qt::ColorScheme scheme) const
    {
    Q_ASSERT (Qt::ColorScheme::Unknown != scheme);

    QIcon icon;
    paths paths = toPaths (scheme);

    if (paths.def.has_value ())
        {
        icon.addFile (paths.def.value ());
        }

    if (paths.on.has_value ())
        {
        icon.addFile (paths.on.value (), QSize{}, QIcon::Normal, QIcon::On);
        }

    if (paths.off.has_value ())
        {
        icon.addFile (paths.off.value (), QSize{}, QIcon::Normal, QIcon::Off);
        }

    return icon;
    }

} // namespace utils::resources
