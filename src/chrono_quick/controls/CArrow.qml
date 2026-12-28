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
import QtQuick.Shapes

// --- Version ------------------------------------------------------------
// CArrow.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// The arrow of dropdowns, number fields, menus and scroll bars; it points down, "rotation" turns it.
Item {
    id: control
    property color color: CStyle.colours.icon
    property real size: 7 * CScale.factor
    implicitWidth: 20 * CScale.factor
    implicitHeight: size
    Shape {
        anchors.centerIn: parent
        width: control.size
        height: control.size * 0.6
        preferredRendererType: Shape.CurveRenderer
        ShapePath {
            strokeWidth: -1
            fillColor: control.color
            startX: 0; startY: 0
            PathLine { x: control.size; y: 0 }
            PathLine { x: control.size / 2; y: control.size * 0.6 }
        }
    }
}
