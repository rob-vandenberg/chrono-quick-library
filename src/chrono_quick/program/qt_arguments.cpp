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
#include "chrono_quick/program/qt_arguments.h"

// --- Version ------------------------------------------------------------
// qt_arguments.cpp 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

namespace chrono_quick {

QtArguments::QtArguments(int argc, char* argv[]) : m_words(argv, argv + argc)
{
    m_words.insert(m_words.begin() + (m_words.empty() ? 0 : 1), "-nograb");
    for (std::string& word : m_words)
        m_values.push_back(word.data());
    m_count = static_cast<int>(m_values.size());
    m_values.push_back(nullptr);
}

} // namespace chrono_quick
