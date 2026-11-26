import "../../Misc/Util"

import QtQuick

CircularGauge {
    id: root
    minimumValue: 0
    maximumValue: 30
    stepSize: 0.001
    value: 0

    minimumValueAngle: 135
    maximumValueAngle: 45
    property bool positiveDirectionIsClockwise: false

    property double tickmarkHeight: 0.15 * outerRadius

    tickmarkStepSize: 5
    labelStepSize: 10
    minorTickmarkCount: 0

    labelInset: 0.275 * outerRadius
    tickmarkInset: 0.02 * outerRadius

    tickmark: Rectangle {
        color: modelData === 0 ? "#e30000" : "#ffffff"
        width: 0.02 * outerRadius
        height: root.tickmarkHeight
        radius: 0.01 * outerRadius
        antialiasing: true
    }

    tickmarkLabel: Text {
        text: modelData
        color: "#ffffff"
        font.family: "Century Gothic"
        font.pixelSize: Math.max(6, 0.1 * outerRadius)
        font.weight: Font.Black
        antialiasing: true
    }

    foreground: Item {}

    needle: CustomNeedle {
        width: 0.075 * outerRadius
        height: 0.95 * outerRadius
    }

    background: Item {
        id: background
        width: 2 * outerRadius
        height: 2 * outerRadius

        CustomCanvas {
            anchors.fill: parent
            onPaint: {
                if (context) {
                    context.reset()
                    context.lineWidth = 0.045 * outerRadius
                    context.beginPath()
                    context.arc(outerRadius,
                                outerRadius,
                                outerRadius - tickmarkInset - root.tickmarkHeight / 2,
                                (valueToAngle(root.maximumValue) - 90) * Math.PI / 180.0,
                                (valueToAngle(root.minimumValue) - 90) * Math.PI / 180.0,
                                root.positiveDirectionIsClockwise)
                    context.strokeStyle = "#ffffff"
                    context.stroke()
                }
            }
        }
    }
}
