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
import QtQuick.Layouts
import QtQuick.Templates as T

// --- Version ------------------------------------------------------------
// CProgressBar.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// How far something is; "indeterminate" while nobody knows.
T.ProgressBar {
    id: control
    implicitWidth: 120 * CScale.factor
    implicitHeight: 12 * CScale.factor
    Layout.preferredWidth: CScale.whole(implicitWidth)
    Layout.preferredHeight: CScale.whole(implicitHeight)
    background: Rectangle {
        radius: 2 * CScale.factor
        color: control.CStyle.colours.sliderGroove
        border.color: control.CStyle.colours.fieldBorder
    }
    contentItem: Item {
        clip: true
        Rectangle {
            id: bar
            property real run: 0
            x: control.indeterminate ? run * (parent.width + width) - width : control.mirrored ? parent.width - width : 0
            width: (control.indeterminate ? 0.3 : control.position) * parent.width
            height: parent.height
            radius: 2 * CScale.factor
            color: control.CStyle.colours.sliderFill
            NumberAnimation on run {
                from: 0; to: 1; duration: 1400
                loops: Animation.Infinite
                running: control.indeterminate && control.visible
            }
        }
    }
}
