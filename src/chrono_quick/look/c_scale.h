// SPDX-License-Identifier: AGPL-3.0-only
//
// The Chrono Quick library, shared by every Chrono program.
// Copyright (C) 2026 Rob Vandenberg <RobVandenberg64@gmail.com>
//
// This program is free software: you can redistribute it and/or modify it
// under the terms of the GNU Affero General Public License version 3 as
// published by the Free Software Foundation.
//
// This program is distributed in the hope that it will be useful, but
// WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero
// General Public License for more details.
//
// You should have received a copy of the GNU Affero General Public License
// along with this program. If not, see <https://www.gnu.org/licenses/>.
#pragma once

#include <QObject>
#include <QtQml/qqmlregistration.h>

// --- Version ------------------------------------------------------------
// c_scale.h 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

class QJSEngine;
class QQmlEngine;

namespace chrono_quick {

// The UI scaling as the controls see it, one factor for every size (program_scale.h sets it).
class CScale : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(double factor READ factor NOTIFY factorChanged)
    // The one window that has the keyboard: menus and dropdowns close when it is another one than theirs.
    Q_PROPERTY(QObject* focusWindow READ focusWindow NOTIFY focusWindowChanged)

public:
    static CScale* instance();
    static CScale* create(QQmlEngine* engine, QJSEngine* script);

    static double factor();
    static QObject* focusWindow();
    // A size at 100% in whole pixels at the scale now, never below 1.
    Q_INVOKABLE static int px(double size);
    // A size rounded up to what it is in whole pixels at 100%, as Qt's layouts do there, at the scale now: a layout is the one of 100%,
    // enlarged.
    Q_INVOKABLE static double whole(double pixels);

signals:
    void factorChanged();
    void focusWindowChanged();

private:
    CScale();
};

} // namespace chrono_quick
