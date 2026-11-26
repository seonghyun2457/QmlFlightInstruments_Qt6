import "../../Misc/Util"

import QtQuick

Item {
    property double radius: 300
    property double rpm: 0

    width: 2 * radius
    height: 2 * radius

    PropellerGaugeStyle {
        width: 2 * parent.radius
        height: 2 * parent.radius
        anchors.centerIn: parent
        scale: 0.775
        minimumValue: 0
        maximumValue: 3500
        stepSize: 1
        value: rpm
    }

    CustomImage {
        anchors.fill: parent
        source: "qrc:/Resources/Images/misc/case.svg"
    }
}
