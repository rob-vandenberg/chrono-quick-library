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

#include "chrono_quick/sections_window/c_shortcut_program.h"

#include <QObject>

#include <memory>

// --- Version ------------------------------------------------------------
// c_command_keys.h 0.0.8

// --- Version history ----------------------------------------------------
// v0.0.8: Reads the kept keys again when the keyboard layout is known
// v0.0.2: Initial release

namespace chrono_quick {

// The keys of a program with a list of commands, kept in its settings under "shortcuts/<id>"; only what differs from the default is kept.
class CCommandKeys : public CShortcutProgram
{
public:
    // `commands` gives them in the language in use, `defaults` their keys as texts ("Ctrl+N", "Ctrl+K, Ctrl+C").
    CCommandKeys(std::function<QList<Action>()> commands, const QHash<QString, QStringList>& defaults, QSettings* settings);

    QList<Action> actions() const override { return m_commands(); }
    QList<QKeySequence> keys(const QString& id) const override { return m_keys.value(id); }
    QList<QKeySequence> defaultKeys(const QString& id) const override { return m_defaults.value(id); }
    void setKeys(const Keys& keys) override;
    void saveKeys() override;
    bool isReserved(const QString& id, const QKeySequence& key) const override;
    void write(QSettings& settings) const override;
    void load(const QSettings& settings) override;

private:
    Keys keptIn(const QSettings& settings) const;
    void readAgainWithKeyboard();

    std::function<QList<Action>()> m_commands;
    Keys m_defaults;
    Keys m_keys;
    QSettings* m_settings;
    std::unique_ptr<QObject> m_waiting; // for the keyboard, while its layout isn't known
};

} // namespace chrono_quick
