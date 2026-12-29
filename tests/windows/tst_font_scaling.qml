import QtQuick
import QtQuick.Layouts
import QtTest
import Chrono.Quick

// The font scaling, changed while windows are open: all text follows at once, rows and windows grow with it, and nothing is cut off.
TestCase {
    id: test
    name: "FontScaling"
    when: windowShown
    visible: true
    width: 400
    height: 300
    CImportExport { id: exchange }
    Component {
        id: main
        CWindow {
            firstSize: Qt.size(1000, 700)
            property alias menu: menu
            property alias drop: drop
            property alias tip: tip
            property alias table: table
            property alias tree: tree
            property alias tab: tab
            property alias sign: sign
            ColumnLayout {
                anchors.fill: parent
                CMenuBar { CMenu { id: menu; title: "&File"; CMenuItem { text: "In the menu" } } }
                CTabBar { Layout.leftMargin: 300; CTabButton { id: tab; text: "In the tab" } CTabButton { text: "Another" } }
                RowLayout {
                    Layout.leftMargin: 300
                    CButton { text: "On the button"; CToolTip { id: tip; text: "In the tooltip"; delay: 0 } }
                    CIconButton { id: sign; text: "?" }
                    CTickBox { text: "At the tick box" }
                    CDropDown { id: drop; model: ["In the list", "Second"] }
                }
                CTree { id: tree; Layout.preferredWidth: 300; Layout.fillHeight: true; nodes: [{key: "a", text: "In the tree"}] }
                CTable {
                    id: table
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    columns: [{title: "Name", role: "name"}, {title: "Number", role: "number", width: 80}]
                    model: ListModel { ListElement { name: "In the table"; number: 12345678 } }
                }
            }
        }
    }
    Component { id: preferences; CPreferencesWindow { importExport: exchange; property alias general: general; CGeneralSection { id: general } CRegionalFormatsSection {} } }
    Component { id: without; CPreferencesWindow { CGeneralSection { hasFontScaling: false } } }
    Component { id: shortcuts; CShortcutsWindow { importExport: exchange } }
    Component { id: about; CAboutBox {} }
    Component { id: colour; CColourPicker {} }
    Component { id: keyQuestion; CKeyQuestion {} }
    Component { id: box; CDialogBox { title: "Question"; text: "In the question"; buttons: [CStandardButton.Yes, CStandardButton.No] } }
    function init() {
        CProgram.restoreDefaults()
        CProgram.save()
        CProgram.scale = 100
    }
    function cleanup() { CProgram.revert() }

    // Every text in view that shows less than it says, or is higher than the item it stands in.
    function cutOff(item, found = []) {
        if (!item.visible)
            return found
        if (item.text !== undefined && item.truncated === true)
            found.push(item.text)
        for (const child of item.children)
            cutOff(child, found)
        return found
    }
    // Every text in view that has another size than the program's now.
    function otherSizes(item, found = []) {
        if (!item.visible || item instanceof CIconButton)
            return found
        if (item.text !== undefined && item.text !== "" && item.font !== undefined && item.font.pointSize !== CScale.font.pointSize)
            found.push(item.text + " " + item.font.pointSize)
        for (const child of item.children)
            otherSizes(child, found)
        return found
    }
    function check(window, what) {
        wait(30)
        compare(otherSizes(window.contentItem).join(", "), "", what + " at " + CProgram.fontScaling)
        compare(cutOff(window.contentItem).join(", "), "", what + " cut off at " + CProgram.fontScaling)
    }
    function test_everythingOpenFollowsAtOnce_data() { return [{tag: "100%", scale: 100}, {tag: "150%", scale: 150}] }
    function test_everythingOpenFollowsAtOnce(data) {
        CProgram.scale = data.scale
        const window = createTemporaryObject(main, test)
        window.open()
        tryVerify(() => window.active)
        const given = window.table.widthOf(window.table.columns[1])
        for (const opened of [window.menu, window.drop.popup, window.tip]) {
            opened.open()
            tryVerify(() => opened.opened)
            for (const points of [8, -4, 0]) {
                CProgram.fontScaling = points
                compare(CScale.font.pointSize, 10 + points)
                check(window, "the window")
                compare(otherSizes(opened.contentItem).join(", "), "", "what is open at " + points)
                compare(cutOff(opened.contentItem).join(", "), "")
                verify(opened.visible, "it stays open")
                compare(window.sign.font.pointSize, 10)
                const f = CScale.factor
                fuzzyCompare(window.table.rowHeight, (24 + CScale.moreLine) * f, 0.01)
                fuzzyCompare(window.tree.rowHeight, (22 + CScale.moreLine) * f, 0.01)
                fuzzyCompare(window.tab.height, (28 + CScale.moreLine) * f, 0.01)
                fuzzyCompare(window.table.widthOf(window.table.columns[1]), given * CScale.textGrowth, 1.01)
                verify(points > 0 ? CScale.moreLine > 8 && CScale.textGrowth >= 1.8 : CScale.moreLine === 0 && CScale.textGrowth === 1)
            }
            opened.close()
        }
        CProgram.fontScaling = 8
        window.menu.open()
        compare(otherSizes(window.menu.contentItem).join(", "), "", "opened later")
        window.hide()
    }
    function test_everyWindowOfTheLibrary() {
        for (const [maker, what] of [[preferences, "Preferences"], [shortcuts, "Keyboard shortcuts"], [colour, "the color picker"], [box, "a question"]]) {
            const window = createTemporaryObject(maker, test)
            window.open()
            tryVerify(() => window.visible)
            for (const points of [8, -4, 0, 8]) {
                CProgram.fontScaling = points
                check(window, what)
            }
            CProgram.fontScaling = 0
            window.closeWithoutAsking ? window.closeWithoutAsking() : window.finish(null)
        }
    }
    function test_textsWithASizeOfTheirOwn() {
        const window = createTemporaryObject(about, test)
        window.open()
        tryVerify(() => window.active)
        // The CText itself, not the label in it.
        const name = Outside.itemWith(window, "text", "Chrono Example 1.0.0")
        const rights = Array.from(name.parent.children).find(item => String(item.text).startsWith("Copyright"))
        const link = Array.from(name.parent.children).find(item => String(item.text).startsWith("<a href"))
        for (const points of [8, -4, 0]) {
            CProgram.fontScaling = points
            wait(20)
            compare(name.font.pixelSize, 20 + CScale.morePixels)
            compare(rights.font.pixelSize, 15 + CScale.morePixels)
            compare(link.font.pixelSize, 15 + CScale.morePixels)
            compare(Math.sign(CScale.morePixels), Math.sign(points))
            verify(rights.y >= name.y + name.height - 0.01 && link.y >= rights.y + rights.height - 0.01, "the lines stand below each other")
            verify(link.y + link.height <= link.parent.height + 0.01)
        }
        window.close()
    }
    Component { id: files; CFileDialog {} }
    Component {
        id: byContents
        CDialogWindow {
            property alias extra: extra
            CText { text: "The name of the file that is open" }
            CTextField { text: "In a field"; Layout.fillWidth: true }
            CTickBox { text: "A choice in the window" }
            CText { id: extra; visible: false; text: "More to read" }
        }
    }
    // A window that can be resized keeps its size, whatever the text does, and also what it is at least.
    function test_aResizableWindowKeepsItsSize_data() {
        return [{tag: "main window", maker: main}, {tag: "Preferences", maker: preferences}, {tag: "shortcuts", maker: shortcuts}, {tag: "About", maker: about},
                {tag: "files", maker: files}, {tag: "by its contents", maker: byContents}]
    }
    function test_aResizableWindowKeepsItsSize(data) {
        const window = createTemporaryObject(data.maker, test)
        window.open()
        tryVerify(() => window.active)
        const size = () => [window.width, window.height].join(" ")
        const before = size()
        const least = Qt.size(window.minimumWidth, window.minimumHeight)
        for (const points of [8, -4, 0, 8, 0]) {
            CProgram.fontScaling = points
            compare(size(), before, "at once at " + points)
            wait(150)
            compare(size(), before, "at " + points)
            verify(window.minimumWidth <= least.width && window.minimumHeight <= least.height)
        }
        window.closeWithoutAsking ? window.closeWithoutAsking() : window.finish ? window.finish(null) : window.hide()
    }
    // More in it still makes it larger, and it opens fitted to its text.
    function test_aWindowByItsContents() {
        const window = createTemporaryObject(byContents, test)
        window.open()
        const before = Qt.size(window.width, window.height)
        CProgram.fontScaling = 8
        wait(150)
        // Chosen again while it is open: only to the front.
        window.open()
        wait(150)
        compare(Qt.size(window.width, window.height), before)
        window.extra.visible = true
        tryVerify(() => window.height > before.height)
        compare(window.width, before.width)
        window.extra.visible = false
        window.finish(null)
        window.open()
        verify(window.width > before.width && window.height > before.height)
        check(window, "opened with larger text")
        window.finish(null)
    }
    // The size the user gave a window stays, also when it opens again with larger text, and it can be made smaller once the text is.
    function test_aSizeOfTheUser() {
        const window = createTemporaryObject(byContents, test, {placeKey: "sized-by-the-user"})
        window.open()
        const least = Qt.size(window.minimumWidth, window.minimumHeight)
        window.width += 10
        window.height += 10
        wait(450)
        const own = Qt.size(window.width, window.height)
        window.finish(null)
        CProgram.fontScaling = 8
        window.open()
        compare(Qt.size(window.width, window.height), own)
        window.finish(null)
        const other = createTemporaryObject(byContents, test)
        other.open()
        verify(other.minimumWidth > least.width)
        CProgram.fontScaling = 0
        tryVerify(() => other.minimumWidth === least.width && other.minimumHeight === least.height)
        other.finish(null)
    }
    // A dialog box can't be resized, so it fits its text at every size, also while it is open.
    function test_aDialogBoxFitsItsText() {
        const window = createTemporaryObject(box, test, {text: "A question of some words, so many that they need more than one line in the box that asks it, also with small text."})
        window.open()
        tryVerify(() => window.active)
        const heights = {}
        for (const points of [0, 8, -4, 0]) {
            CProgram.fontScaling = points
            wait(150)
            check(window, "the box")
            compare(window.height, Math.ceil(window.wantedHeight))
            verify(window.width >= window.buttonsWidth + 2 * window.edge)
            if (heights[points] !== undefined)
                compare(window.height, heights[points])
            heights[points] = window.height
        }
        verify(heights[8] > heights[0] && heights[0] > heights[-4])
        window.finish(null)
    }
    // A part of the font that a program sets itself leaves the size following.
    Component { id: bold; CWindow { CLabel { text: "Bold"; font.bold: true } } }
    function test_aBoldLabel() {
        const window = createTemporaryObject(bold, test)
        window.open()
        CProgram.fontScaling = 8
        check(window, "a bold label")
        window.hide()
    }
    // The slider stays under the hand of the user, though everything above it grows.
    function test_theSliderStaysInItsPlace() {
        const window = createTemporaryObject(preferences, test)
        window.open()
        tryVerify(() => window.active)
        const slider = Outside.itemWith(window, "largerTick", "0").slider
        slider.forceActiveFocus()
        wait(100)
        const place = () => slider.mapToItem(window.contentItem, 0, 0).y
        const before = place()
        for (let points = 1; points <= 8; ++points) {
            Outside.press(Qt.Key_Right)
            wait(60)
        }
        compare(CProgram.fontScaling, 8)
        wait(250)
        verify(Math.abs(place() - before) <= 1, place() + " and " + before)
        window.closeWithoutAsking()
    }
    // The longest texts of a box: a tick box doesn't wrap.
    Component {
        id: boxWithChoice
        CDialogBox { boxWidth: 420; isTextVisible: false; buttons: [CStandardButton.Ok, CStandardButton.Cancel]; CTickBox { id: choice; text: "Ota teema käyttöön tuonnin jälkeen" } }
    }
    function test_aBoxWithAChoice() {
        const window = createTemporaryObject(boxWithChoice, test)
        window.open()
        for (const points of [0, 8, 0]) {
            CProgram.fontScaling = points
            wait(100)
            check(window, "the box with a choice")
            verify(window.wantedWidth <= window.width, window.wantedWidth + " in " + window.width)
        }
        compare(window.width, 420)
        window.finish(null)
    }
    // A long link goes on in a next line.
    function test_theLinkOfTheAboutBox() {
        const window = createTemporaryObject(about, test)
        window.open()
        CProgram.fontScaling = 8
        wait(100)
        const link = Outside.itemWith(window, "text", "<a href=\"%1\">%1</a>".arg(CProgram.repositoryUrl))
        verify(link)
        verify(link.mapToItem(window.contentItem, link.width, 0).x <= window.width)
        verify(link.contentWidth <= link.width + 1)
        window.finish(null)
    }
    function test_theSlider() {
        const window = createTemporaryObject(preferences, test)
        window.open()
        tryVerify(() => window.active)
        verify(Outside.itemWith(window, "title", "Font scaling"))
        verify(Outside.itemWith(window, "text", "0 points"))
        const slider = Outside.itemWith(window, "largerTick", "0").slider
        compare(slider.from, -4)
        compare(slider.to, 8)
        slider.forceActiveFocus()
        // Every stop, there and back.
        for (const points of [1, 2, 3, 4, 5, 6, 7, 8, 8]) {
            Outside.press(Qt.Key_Right)
            compare(CProgram.fontScaling, points)
            verify(Outside.itemWith(window, "text", "+" + points + (points === 1 ? " point" : " points")))
        }
        for (const points of [7, 6, 5, 4, 3, 2, 1, 0, -1, -2, -3, -4, -4, -3, -2, -1, 0, 1, 2]) {
            Outside.press(points > CProgram.fontScaling ? Qt.Key_Right : Qt.Key_Left)
            compare(CProgram.fontScaling, points)
        }
        verify(Outside.itemWith(window, "text", "+2 points"))
        mouseClick(window.applyButton)
        compare(Number(Outside.setting("program/fontScaling")), 2)
        CProgram.fontScaling = -4
        verify(Outside.itemWith(window, "text", "\u22124 points"))
        CProgram.revert()
        compare(CProgram.fontScaling, 2)
        CProgram.restoreDefaults()
        compare(CProgram.fontScaling, 0)
        window.closeWithoutAsking()
    }
    function test_aProgramWithoutTheSlider() {
        const window = createTemporaryObject(without, test)
        window.open()
        tryVerify(() => window.active)
        verify(!Outside.itemWith(window, "title", "Font scaling"))
        verify(Outside.itemWith(window, "title", "User-interface scaling"))
        CProgram.fontScaling = 3
        check(window, "without the slider")
        window.closeWithoutAsking()
    }
    function test_theLimits() {
        CProgram.fontScaling = 20
        compare(CProgram.fontScaling, 8)
        CProgram.fontScaling = -20
        compare(CProgram.fontScaling, -4)
    }
    // A column as wide as its head, and the file window that is as wide as its heads.
    function test_theHeadsOfATable() {
        const window = createTemporaryObject(main, test)
        window.open()
        tryVerify(() => window.active)
        window.table.columns = [{title: "Name", role: "name"}, {title: "A long head of a column", role: "number", width: 20}]
        const before = window.table.widthOf(window.table.columns[1])
        for (const points of [8, -4, 0]) {
            CProgram.fontScaling = points
            check(window, "the heads")
            verify(points === 0 ? window.table.widthOf(window.table.columns[1]) === before
                                : (window.table.widthOf(window.table.columns[1]) > before) === points > 0)
        }
        window.hide()
    }
    Component {
        id: withPanel
        CWindow {
            firstSize: Qt.size(1000, 400)
            property alias panel: panel
            CPreviewPanel {
                id: panel
                anchors.fill: parent
                keepsWindowWidth: true
                panelSwitch: CPreviewSwitch { key: "font-scaling-panel"; isOpenAtFirst: true }
                list: CText { text: "The list" }
                panel: CText { text: "The panel" }
            }
        }
    }
    function test_anOpenPreviewPanel() {
        const window = createTemporaryObject(withPanel, test)
        window.open()
        wait(300)
        const before = window.panel.panelWidth
        verify(before > 0)
        CProgram.fontScaling = 8
        tryVerify(() => window.panel.panelWidth > 1.5 * before)
        compare(window.width, 1000)
        CProgram.fontScaling = 0
        tryCompare(window.panel, "panelWidth", before)
        window.hide()
    }
    // What the text added to the panel came from the list, so closing the panel doesn't take it off the window.
    function test_aPanelThatClosesAfterLargerText_data() { return [{tag: "larger", from: 0, to: 8}, {tag: "smaller", from: 8, to: 0}] }
    function test_aPanelThatClosesAfterLargerText(data) {
        CProgram.fontScaling = data.from
        const window = createTemporaryObject(growingPanel, test)
        window.open()
        wait(300)
        window.panel.panelSwitch.isOpen = true
        wait(600)
        const grown = window.width - 700
        verify(grown > 0)
        CProgram.fontScaling = data.to
        wait(200)
        compare(window.width, 700 + grown)
        window.width += 20
        wait(600)
        window.panel.panelSwitch.isOpen = false
        wait(200)
        verify(window.width >= 700 && window.width <= 720, window.width)
        window.hide()
    }
    Component {
        id: growingPanel
        CWindow {
            firstSize: Qt.size(700, 400)
            placeKey: "font-scaling-growing-window"
            property alias panel: panel
            CPreviewPanel {
                id: panel
                anchors.fill: parent
                panelSwitch: CPreviewSwitch { key: "font-scaling-growing-panel"; isOpenAtFirst: false }
                list: CText { text: "The list" }
                panel: CText { text: "The panel" }
            }
        }
    }
    // A width the user gave is kept as it is at 10 points.
    function test_aWidthOfTheUser() {
        const window = createTemporaryObject(main, test)
        window.open()
        tryVerify(() => window.active)
        CProgram.fontScaling = 8
        window.table.widths = {number: 100}
        fuzzyCompare(window.table.widthOf(window.table.columns[1]), 100 * CScale.textGrowth, 1.01)
        CProgram.fontScaling = 0
        fuzzyCompare(window.table.widthOf(window.table.columns[1]), 100, 0.01)
        window.hide()
    }
}
