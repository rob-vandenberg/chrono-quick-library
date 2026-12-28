import QtQuick
import QtQuick.Layouts
import QtTest
import Chrono.Quick

// Preferences: Apply, OK, Cancel with its question, Restore Defaults, the search, and what is kept.
TestCase {
    id: test
    name: "Settings"
    when: windowShown
    visible: true
    width: 400
    height: 300
    property CPreferencesWindow window: null
    Component {
        id: maker
        CPreferencesWindow {
            CGeneralSection { CGroupBox { title: "Of the program"; Layout.fillWidth: true; CText { text: "Own" } } }
            CRegionalFormatsSection {}
        }
    }
    function init() {
        CProgram.restoreDefaults()
        CProgram.save()
        window = createTemporaryObject(maker, test)
        window.open()
        tryVerify(() => window.active)
    }
    function cleanup() {
        window.closeWithoutAsking()
        CProgram.revert()
    }
    function questionButton(name) {
        tryVerify(() => Outside.front() !== null && Outside.front() !== window)
        const button = Outside.itemWith(Outside.front(), "text", name)
        verify(button, "the question has the button " + name)
        return button
    }
    function test_applyWaitsForAChange() {
        verify(!window.applyButton.enabled)
        CProgram.scale = 130
        verify(window.applyButton.enabled)
        CProgram.scale = 100
        verify(!window.applyButton.enabled, "set back is no change")
        CProgram.scale = 120
        mouseClick(window.applyButton)
        verify(!window.applyButton.enabled)
        compare(Number(Outside.setting("program/scale")), 120)
        verify(window.visible)
    }
    function test_okKeepsAndCloses() {
        CProgram.theme = CProgram.Dark
        mouseClick(window.okButton)
        tryVerify(() => !window.visible)
        verify(!CProgram.hasChanges)
        compare(CProgram.theme, CProgram.Dark)
    }
    function test_cancelAsksOnlyWithChanges() {
        Outside.press(Qt.Key_Escape)
        tryVerify(() => !window.visible)
        window.open()
        CProgram.theme = CProgram.Dark
        Outside.press(Qt.Key_Escape)
        mouseClick(questionButton("Cancel"))
        verify(window.visible)
        compare(CProgram.theme, CProgram.Dark)
        tryVerify(() => window.active)
        mouseClick(window.cancelButton)
        mouseClick(questionButton("Discard"))
        tryVerify(() => !window.visible)
        compare(CProgram.theme, CProgram.System)
    }
    function test_everyChangeIsInUseAtOnce() {
        const before = String(window.color)
        CProgram.theme = CProgram.HighContrastDark
        verify(!Qt.colorEqual(window.color, before))
        CProgram.language = "nl"
        compare(window.okButton.Window.window.sections[0].title, "Algemeen")
        CProgram.language = "en_US"
        compare(window.sections[0].title, "General")
        const width = window.width
        CProgram.scale = 150
        tryVerify(() => window.width > width * 1.3)
    }
    function test_theSearchLeavesOnlyThePagesWithTheWords() {
        Outside.type("scaling")
        tryVerify(() => window.rows.length === 1)
        compare(window.sections[window.rows[0].index].title, "General")
        Outside.press(Qt.Key_Escape)
    }
    function test_theArrowKeysReachEveryTheme() {
        const system = Outside.itemWith(window, "text", "Follow the system")
        const dark = Outside.itemWith(window, "text", "Dark")
        system.click()
        system.forceActiveFocus(Qt.TabFocusReason)
        const before = CProgram.theme
        window.requestActivate()
        tryVerify(() => Outside.front() === window && system.activeFocus)
        Outside.press(Qt.Key_Up)
        verify(dark.checked)
        verify(CProgram.theme !== before, "the theme follows the arrow key")
        Outside.press(Qt.Key_Right)
        verify(Outside.itemWith(window, "text", "High-contrast dark").checked)
        system.click()
    }
    function test_theProgramAddsAGroupToGeneral() {
        const own = Outside.itemWith(window, "title", "Of the program")
        verify(own)
        verify(own.visible && own.width > 200 && own.height > 20)
    }
    function test_theSearchFindsWhatStandsOnAnotherPage() {
        const search = window.searchField
        Outside.type("kelvin")
        tryVerify(() => window.shownSection && window.shownSection.title === "Regional Formats")
        Outside.press(Qt.Key_Escape)
        for (const section of window.sections) {
            window.open_(section)
            tryVerify(() => section.pageItem.visible, 1000, section.title)
        }
    }
    function test_pageDownGoesToTheNextPage() {
        compare(window.shownSection.title, "General")
        Outside.press(Qt.Key_PageDown)
        tryVerify(() => window.shownSection.title === "Regional Formats")
        Outside.press(Qt.Key_PageUp)
        tryVerify(() => window.shownSection.title === "General")
    }
    function test_theSizeIsRemembered() {
        window.width = 900
        window.height = 640
        window.closeWithoutAsking()
        const again = createTemporaryObject(maker, test)
        again.open()
        tryCompare(again, "width", 900)
        compare(again.height, 640)
        again.closeWithoutAsking()
        window.width = 760
        window.height = 600
    }
}
