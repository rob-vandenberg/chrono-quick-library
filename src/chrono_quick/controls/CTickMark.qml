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
// CTickMark.qml 0.0.2

// --- Version history ----------------------------------------------------
// v0.0.2: Initial release

// The box of a tick box or a ticked menu item.
Rectangle {
    id: box
    property int state: Qt.Unchecked
    property bool focused: false
    readonly property CColours colours: CStyle.colours
    readonly property bool isOn: state !== Qt.Unchecked
    implicitWidth: Math.round(14 * CScale.factor)
    implicitHeight: implicitWidth
    radius: Math.max(1, Math.round(2 * CScale.factor))
    color: enabled ? (isOn ? colours.tickOnBackground : colours.tickOffBackground)
                   : isOn ? colours.tickOnDisabledBackground : colours.tickOffDisabledBackground
    border.width: focused && colours.isHighContrast ? 2 : 1
    border.color: focused ? colours.focusRing
                  : enabled ? (isOn ? colours.tickOnBorder : colours.tickOffBorder)
                            : isOn ? colours.tickOnDisabledBorder : colours.tickOffDisabledBorder
    readonly property color mark: enabled ? colours.tickOnMark : colours.tickOnDisabledMark
    Shape {
        anchors.fill: parent
        visible: box.state === Qt.Checked
        preferredRendererType: Shape.CurveRenderer
        ShapePath {
            strokeColor: box.mark
            strokeWidth: Math.max(1.5, 2 * CScale.factor)
            fillColor: "transparent"
            capStyle: ShapePath.RoundCap
            joinStyle: ShapePath.RoundJoin
            startX: box.width * 0.24; startY: box.height * 0.52
            PathLine { x: box.width * 0.43; y: box.height * 0.71 }
            PathLine { x: box.width * 0.77; y: box.height * 0.30 }
        }
    }
    Rectangle {
        anchors.centerIn: parent
        visible: box.state === Qt.PartiallyChecked
        width: Math.round(parent.width * 0.55)
        height: Math.max(2, Math.round(2 * CScale.factor))
        color: box.mark
    }
}
