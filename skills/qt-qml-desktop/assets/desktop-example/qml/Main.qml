import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtCore

ApplicationWindow {
    id: window
    required property url preferencesUrl
    readonly property real uiScale: appearanceSettings.scaleFactor
    readonly property bool compact: appearanceSettings.collapsed || width < 660 * uiScale
    property string route: "home"

    width: 900
    height: 560
    minimumWidth: 320
    minimumHeight: 280
    visible: true
    title: qsTr("Desktop Example")
    font.pointSize: 10 * uiScale
    palette.window: appearanceSettings.tint ? (Qt.styleHints.colorScheme === Qt.Dark ? "#243449" : "#e1edfa") : systemPalette.window

    SystemPalette { id: systemPalette }

    Settings {
        id: appearanceSettings
        location: window.preferencesUrl
        category: "appearance"
        property real scaleFactor: 1
        property bool collapsed: false
        property bool tint: false
    }

    RowLayout {
        anchors.fill: parent
        spacing: 0

        Pane {
            Layout.fillHeight: true
            Layout.preferredWidth: (window.compact ? 60 : 185) * window.uiScale
            padding: 6 * window.uiScale
            background: Rectangle { color: window.palette.window }

            ColumnLayout {
                anchors.fill: parent
                ToolButton {
                    text: "☰"
                    enabled: window.width >= 660 * window.uiScale
                    Accessible.name: window.compact ? qsTr("Expand navigation") : qsTr("Collapse navigation")
                    onClicked: appearanceSettings.collapsed = !appearanceSettings.collapsed
                }
                ListView {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    model: [
                        { route: "home", label: qsTr("Home"), glyph: "⌂" },
                        { route: "settings", label: qsTr("Settings"), glyph: "⚙" }
                    ]
                    delegate: NavigationButton {
                        required property var modelData
                        width: ListView.view.width
                        label: modelData.label
                        glyph: modelData.glyph
                        compact: window.compact
                        uiScale: window.uiScale
                        checked: window.route === modelData.route
                        onClicked: window.route = modelData.route
                    }
                }
            }
        }

        StackLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            currentIndex: window.route === "settings" ? 1 : 0
            Page {
                Label {
                    anchors.centerIn: parent
                    text: qsTr("Home")
                }
            }
            PreferencesPage {
                preferencesUrl: window.preferencesUrl
                uiScale: window.uiScale
                tinted: appearanceSettings.tint
                onScaleRequested: factor => appearanceSettings.scaleFactor = factor
                onTintRequested: enabled => appearanceSettings.tint = enabled
            }
        }
    }
}
