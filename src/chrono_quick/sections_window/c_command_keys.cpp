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
#include "chrono_quick/sections_window/c_command_keys.h"

#include "chrono_quick/sections_window/c_window_keys.h"

// --- Version ------------------------------------------------------------
// c_command_keys.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

namespace {

const QString group = QStringLiteral("shortcuts/");

QStringList textsOf(const QList<QKeySequence>& keys)
{
    QStringList texts;
    for (const QKeySequence& each : keys)
        texts.append(each.toString(QKeySequence::PortableText));
    return texts;
}

} // namespace

CCommandKeys::CCommandKeys(std::function<QList<Action>()> commands, const QHash<QString, QStringList>& defaults, QSettings* settings)
    : m_commands(std::move(commands)), m_settings(settings)
{
    for (auto each = defaults.begin(); each != defaults.end(); ++each) {
        for (const QString& text : each.value())
            m_defaults[each.key()].append(QKeySequence::fromString(text, QKeySequence::PortableText));
    }
    m_keys = m_settings != nullptr ? keptIn(*m_settings) : m_defaults;
}

CShortcutProgram::Keys CCommandKeys::keptIn(const QSettings& settings) const
{
    Keys keys = m_defaults;
    const QList<Action> commands = m_commands();
    QStringList chosen;
    for (const Action& action : commands) {
        if (!settings.contains(group + action.id))
            continue;
        chosen.append(action.id);
        QList<QKeySequence> own;
        for (const QString& text : settings.value(group + action.id).toStringList()) {
            const QKeySequence key = QKeySequence::fromString(text, QKeySequence::PortableText);
            // What a later version, or a hand, wrote and this one can't use, is left out.
            if (!text.isEmpty() && !key.isEmpty() && key[0].key() != Qt::Key_unknown && !isReserved(action.id, key))
                own.append(key);
        }
        keys.insert(action.id, own);
    }
    // The user's own keys go before a default, such as that of a command a later version added: a key never belongs to two.
    for (const Action& action : commands) {
        if (chosen.contains(action.id))
            continue;
        keys[action.id].removeIf([&](const QKeySequence& key) {
            return std::any_of(chosen.cbegin(), chosen.cend(), [&](const QString& other) {
                const QList<QKeySequence> theirs = keys.value(other);
                return !mayShareKey(other, action.id)
                       && std::any_of(theirs.cbegin(), theirs.cend(), [&](const QKeySequence& each) { return isInTheWay(each, key); });
            });
        });
    }
    return keys;
}

void CCommandKeys::setKeys(const Keys& keys)
{
    m_keys.insert(keys);
}

void CCommandKeys::saveKeys()
{
    if (m_settings == nullptr)
        return;
    for (const Action& action : m_commands()) {
        if (m_keys.value(action.id) == m_defaults.value(action.id))
            m_settings->remove(group + action.id);
        else
            m_settings->setValue(group + action.id, textsOf(m_keys.value(action.id)));
    }
}

bool CCommandKeys::isReserved(const QString&, const QKeySequence& key) const
{
    return CWindowKeys::isReserved(key);
}

void CCommandKeys::write(QSettings& settings) const
{
    for (const Action& action : m_commands())
        settings.setValue(group + action.id, textsOf(m_keys.value(action.id)));
}

void CCommandKeys::load(const QSettings& settings)
{
    m_keys = keptIn(settings);
}

} // namespace chrono_quick
