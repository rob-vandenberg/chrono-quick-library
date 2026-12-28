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
import QtQuick

// --- Version ------------------------------------------------------------
// CDialogWindow.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// A window with contents of the program's own that can be resized. "isBlocking" false: beside the main window, with a maximize button;
// it opens where and as large as it was left, under "placeKey". "isBlocking" true: everything behind it waits, and it opens centred in
// its first size every time.
CDialog {
    id: window
    isBlocking: false
    isForgetting: isBlocking
    flags: CWindowTools.dialogFlags(!isBlocking)
    firstSize: Qt.size(wantedWidth / CScale.factor, wantedHeight / CScale.factor)
    // At 100%; without it, never smaller than what shows everything.
    property size smallestSize: Qt.size(0, 0)
    minimumWidth: Math.min(CWindowTools.roomFor(window).width, smallestSize.width > 0 ? smallestSize.width * CScale.factor : Math.ceil(wantedWidth))
    minimumHeight: Math.min(CWindowTools.roomFor(window).height, smallestSize.height > 0 ? smallestSize.height * CScale.factor : Math.ceil(wantedHeight))
}
