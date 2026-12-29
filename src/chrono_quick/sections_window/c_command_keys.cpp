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

#include "chrono_quick/sections_window/c_keyboard_layout.h"
#include "chrono_quick/sections_window/c_shortcuts.h"
#include "chrono_quick/sections_window/c_window_keys.h"

#include <QGuiApplication>

// --- Version ------------------------------------------------------------
// c_command_keys.cpp 0.0.9

// --- Version history ----------------------------------------------------
// v0.0.9: A kept key with a digit is never dropped on a French keyboard
// v0.0.8: Kept keys with Shift and a sign are corrected when they are read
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

// Whether nothing but digits got another name, as on a French keyboard, where they need Shift: Ctrl+Shift+1 becomes Ctrl+Shift+&.
bool isOnlyOfDigits(const QKeySequence& kept, const QKeySequence& corrected)
{
    for (int place = 0; place < kept.count(); ++place) {
        const QKeyCombination key = kept[static_cast<uint>(place)];
        if (key != corrected[static_cast<uint>(place)] && (key.key() < Qt::Key_0 || key.key() > Qt::Key_9))
            return false;
    }
    return true;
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
    auto* const program = qobject_cast<QGuiApplication*>(QCoreApplication::instance());
    if (m_settings == nullptr || program == nullptr || CKeyboardLayout::inUse().isKnown())
        return;
    m_waiting = std::make_unique<QObject>();
    QObject::connect(program, &QGuiApplication::focusWindowChanged, m_waiting.get(), [this] { readAgainWithKeyboard(); });
}

void CCommandKeys::readAgainWithKeyboard()
{
    if (!CKeyboardLayout::inUse().isKnown())
        return;
    m_waiting.release()->deleteLater(); // it is what calls this
    const Keys before = m_keys;
    m_keys = keptIn(*m_settings);
    if (m_keys != before && CShortcuts::instance()->program() == this)
        CShortcuts::instance()->tellChanged(true);
}

CShortcutProgram::Keys CCommandKeys::keptIn(const QSettings& settings) const
{
    Keys keys = m_defaults;
    const QList<Action> commands = m_commands();
    QStringList chosen;
    struct Changed
    {
        QString id;
        QKeySequence kept; // by an earlier version with Shift and a sign, which never ran
        QKeySequence key;
    };
    QList<Changed> changed;
    for (const Action& action : commands) {
        if (!settings.contains(group + action.id))
            continue;
        chosen.append(action.id);
        QList<QKeySequence> own;
        for (const QString& text : settings.value(group + action.id).toStringList()) {
            const QKeySequence kept = QKeySequence::fromString(text, QKeySequence::PortableText);
            const QKeySequence key = CWindowKeys::corrected(kept);
            // What a later version, or a hand, wrote and this one can't use, is left out.
            if (!text.isEmpty() && !key.isEmpty() && key[0].key() != Qt::Key_unknown && !isReserved(action.id, key)
                && std::none_of(own.cbegin(), own.cend(), [&](const QKeySequence& each) { return isSameKey(each, key); })) {
                own.append(key);
                if (key != kept)
                    changed.append({action.id, kept, key});
            } else if (key != kept && isOnlyOfDigits(kept, key) && !isReserved(action.id, kept) && !own.contains(kept)) {
                own.append(kept);
            }
        }
        keys.insert(action.id, own);
    }
    // Such a key goes when it turns out to be one that works for another command, a default too. One with a digit stays as it was kept:
    // Ctrl+1 and Ctrl+Shift+1 are two keys on most keyboards.
    for (const Changed& each : changed) {
        const bool isTaken = std::any_of(commands.cbegin(), commands.cend(), [&](const Action& other) {
            const QList<QKeySequence> theirs = keys.value(other.id);
            return other.id != each.id && !mayShareKey(other.id, each.id)
                   && std::any_of(theirs.cbegin(), theirs.cend(), [&](const QKeySequence& their) { return isInTheWay(their, each.key); });
        });
        if (!isTaken)
            continue;
        QList<QKeySequence>& own = keys[each.id];
        if (isOnlyOfDigits(each.kept, each.key))
            own.replace(own.indexOf(each.key), each.kept);
        else
            own.removeOne(each.key);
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
    m_waiting.reset(); // what is chosen now isn't read over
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
    if (&settings != m_settings) // a program with an isReserved() of its own loads its settings once more when it is made
        m_waiting.reset();
    m_keys = keptIn(settings);
}

} // namespace chrono_quick
