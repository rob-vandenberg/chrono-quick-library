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
#include "chrono_quick/dialog/c_standard_button.h"

#include <QCoreApplication>

// --- Version ------------------------------------------------------------
// c_standard_button.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

namespace {

const char* englishWords(int button)
{
    switch (button) {
    case CStandardButton::Ok: return "OK";
    case CStandardButton::Save: return "Save";
    case CStandardButton::SaveAll: return "Save All";
    case CStandardButton::Open: return "Open";
    case CStandardButton::Yes: return "&Yes";
    case CStandardButton::YesToAll: return "Yes to &All";
    case CStandardButton::No: return "&No";
    case CStandardButton::NoToAll: return "N&o to All";
    case CStandardButton::Abort: return "Abort";
    case CStandardButton::Retry: return "Retry";
    case CStandardButton::Ignore: return "Ignore";
    case CStandardButton::Close: return "Close";
    case CStandardButton::Cancel: return "Cancel";
    case CStandardButton::Discard: return "Discard";
    case CStandardButton::Help: return "Help";
    case CStandardButton::Apply: return "Apply";
    case CStandardButton::Reset: return "Reset";
    case CStandardButton::RestoreDefaults: return "Restore Defaults";
    default: return nullptr;
    }
}

} // namespace

CStandardButton::CStandardButton(QObject* parent) : QObject(parent) {}

QString CStandardButton::words(int button)
{
    // Qt's own words, in Qt's own translations (qtbase_<language>).
    const char* english = englishWords(button);
    return english == nullptr ? QString() : QCoreApplication::translate("QPlatformTheme", english);
}

QString CStandardButton::icon(int button)
{
    switch (button) {
    case Ok:
    case Yes:
    case YesToAll:
    case Apply: return QStringLiteral("ok");
    case Cancel:
    case No:
    case NoToAll:
    case Abort: return QStringLiteral("cancel");
    case Close: return QStringLiteral("close");
    case Discard: return QStringLiteral("delete");
    default: return {};
    }
}

bool CStandardButton::accepts(int button)
{
    switch (button) {
    case Ok:
    case Save:
    case SaveAll:
    case Open:
    case Yes:
    case YesToAll:
    case Retry:
    case Ignore: return true;
    default: return false;
    }
}

bool CStandardButton::rejects(int button)
{
    return button == Cancel || button == Close || button == Abort || button == No || button == NoToAll;
}

} // namespace chrono_quick
