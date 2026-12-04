import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtCore

ScrollView {
    id: page
    required property url preferencesUrl
    required property real uiScale
    required property bool tinted
    signal scaleRequested(real factor)
    signal tintRequested(bool enabled)

    contentWidth: availableWidth
    padding: 16 * uiScale

    Settings {
        id: logging
        location: page.preferencesUrl
        category: "logging"
        property string consoleLevel: "info"
        property string fileLevel: "off"
        property string filePath: "run.log"
    }

    ColumnLayout {
        width: page.availableWidth
        spacing: 8 * page.uiScale

        Label {
            text: qsTr("Interface scale")
        }
        ComboBox {
            model: ["100%", "125%", "150%"]
            currentIndex: page.uiScale === 1.5 ? 2 : page.uiScale === 1.25 ? 1 : 0
            Accessible.name: qsTr("Interface scale")
            onActivated: index => page.scaleRequested([1, 1.25, 1.5][index])
        }
        CheckBox {
            text: qsTr("Use a tinted background")
            checked: page.tinted
            onToggled: page.tintRequested(checked)
        }
        Label {
            Layout.fillWidth: true
            wrapMode: Text.WordWrap
            text: qsTr("Logging preferences take effect at the next launch.")
        }
        Label {
            text: qsTr("Console log level")
        }
        ComboBox {
            model: ["off", "error", "warn", "info", "debug", "trace"]
            currentIndex: Math.max(0, indexOfValue(logging.consoleLevel))
            Accessible.name: qsTr("Console log level")
            onActivated: logging.consoleLevel = currentText
        }
        Label {
            text: qsTr("File log level")
        }
        ComboBox {
            model: ["off", "error", "warn", "info", "debug", "trace"]
            currentIndex: Math.max(0, indexOfValue(logging.fileLevel))
            Accessible.name: qsTr("File log level")
            onActivated: logging.fileLevel = currentText
        }
        TextField {
            Layout.fillWidth: true
            text: logging.filePath
            placeholderText: qsTr("Log file path")
            Accessible.name: qsTr("Log file path")
            onEditingFinished: logging.filePath = text.trim() || "run.log"
        }
    }
}
