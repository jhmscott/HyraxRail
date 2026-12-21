/**
 * @file        testutils/common.hpp
 * @brief       Common unit test defintions and types
 * @author      Justin Scott
 * @date        2026-12-20
 *
 * @copyright   Copyright (c) 2026 Justin Scott
 */

#pragma once

#include <QtResource>

/// Add to a unit test suite that uses the icon resources
#define ICON_TEST_SUITE                     \
     void initTestCase() { initIcons (); }  \
     void cleanupTestCase() { cleanupIcons (); }

/// Add to a unit test suit that uses fonts
#define FONT_TEST_SUITE                                                                     \
    void initTestCase () { Q_INIT_RESOURCE (HyraxRail); Q_INIT_RESOURCE (HyraxRail_fonts); }\
    void cleanupTestCase () { Q_CLEANUP_RESOURCE (HyraxRail); Q_INIT_RESOURCE (HyraxRail_fonts); }

///////////////////////////////////////////////////////////////////////////////
/// Add to a unit test suite that uses the base app resources:
/// * The main app icon
/// * Localization files
/// * Splash screen
///
///////////////////////////////////////////////////////////////////////////////
#define BASE_RESOURCE_TEST_SUITE                            \
    void initTestCase () { Q_INIT_RESOURCE (HyraxRail); }   \
    void cleanupTestCase () { Q_CLEANUP_RESOURCE (HyraxRail); }


///////////////////////////////////////////////////////////////////////////////
/// Init the icon resources
///
///////////////////////////////////////////////////////////////////////////////
inline void initIcons ()
    {
    Q_INIT_RESOURCE (HyraxRail);
    Q_INIT_RESOURCE (HyraxRail_icons);
    Q_INIT_RESOURCE (HyraxRail_icons_dark);
    Q_INIT_RESOURCE (HyraxRail_icons_light);
    }

///////////////////////////////////////////////////////////////////////////////
/// Cleanup the icon resources
////
///////////////////////////////////////////////////////////////////////////////
inline void cleanupIcons ()
    {
    Q_CLEANUP_RESOURCE (HyraxRail);
    Q_CLEANUP_RESOURCE (HyraxRail_icons);
    Q_CLEANUP_RESOURCE (HyraxRail_icons_dark);
    Q_CLEANUP_RESOURCE (HyraxRail_icons_light);
    }
