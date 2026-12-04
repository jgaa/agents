import QtQuick
import QtQuick.Controls

ToolButton {
    id: control
    required property string label
    required property string glyph
    required property bool compact
    required property real uiScale

    implicitHeight: Math.max(implicitContentHeight + topPadding + bottomPadding, 40 * uiScale)
    text: compact ? glyph : glyph + "  " + label
    highlighted: checked
    Accessible.name: label
    Accessible.selected: checked
    ToolTip.visible: compact && (hovered || activeFocus)
    ToolTip.text: label
}
