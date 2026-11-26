import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ComboBox {
    id: control

    popup: Popup {
        y: control.height
        width: control.width
        implicitHeight: contentItem.implicitHeight + 2
        padding: 1

        contentItem: ListView {
            clip: true
            implicitHeight: contentHeight
            model: control.popup.visible ? control.delegateModel : null
            currentIndex: control.highlightedIndex
        }

        background: Rectangle {
            border.color: "#cdcdcd"
            border.width: 1
        }
    }
}
