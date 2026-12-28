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
#include "chrono_quick/look/c_scale.h"

#include "chrono_quick/look/program_scale.h"

#include <QGuiApplication>
#include <QQmlEngine>
#include <QWindow>

#include <cmath>

// --- Version ------------------------------------------------------------
// c_scale.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

CScale::CScale()
{
    connect(&ProgramScaleNotifier::instance(), &ProgramScaleNotifier::changed, this, &CScale::factorChanged);
    connect(qGuiApp, &QGuiApplication::focusWindowChanged, this, &CScale::focusWindowChanged);
}

CScale* CScale::instance()
{
    static CScale* const scale = new CScale;
    return scale;
}

CScale* CScale::create(QQmlEngine* engine, QJSEngine* script)
{
    Q_UNUSED(engine);
    Q_UNUSED(script);
    QQmlEngine::setObjectOwnership(instance(), QQmlEngine::CppOwnership);
    return instance();
}

double CScale::factor()
{
    return programScaleFactor();
}

QObject* CScale::focusWindow()
{
    return QGuiApplication::focusWindow();
}

int CScale::px(double size)
{
    return std::max(1, static_cast<int>(std::lround(size * factor())));
}

double CScale::whole(double pixels)
{
    return std::ceil(pixels / factor() - 0.001) * factor();
}

} // namespace chrono_quick
