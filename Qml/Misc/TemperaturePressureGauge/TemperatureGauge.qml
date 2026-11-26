import "../../Misc/Util"

import QtQuick

CircularGauge {
    id: root
    minimumValue: 75
    maximumValue: 245
    stepSize: 0.1
    value: 0

    minimumValueAngle: 135
    maximumValueAngle: 45

    property double tickmarkHeight: 0.115 * outerRadius

    tickmarkStepSize: 5
    labelStepSize: 5
    minorTickmarkCount: 0

    labelInset: 0.275 * outerRadius
    tickmarkInset: 0.02 * outerRadius

    tickmark: Rectangle {
        color: modelData === 245 ? "#e30000" :  "#ffffff"
        width: 0.02 * outerRadius
        height: root.tickmarkHeight
        radius: 0.01 * outerRadius
        antialiasing: true
        visible:  modelData === 75 ||
                  modelData === 100 ||
                  modelData === 150 ||
                  modelData === 200 ||
                  modelData === 245
    }

    tickmarkLabel: Text {
        text: modelData
        color: "#ffffff"
        font.family: "Century Gothic"
        font.pixelSize: Math.max(6,  0.1 * outerRadius)
        font.weight: Font.Black
        antialiasing: true
        visible:  modelData === 75 ||
                  modelData === 100 ||
                  modelData === 150 ||
                  modelData === 200 ||
                  modelData === 245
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
                if(context)
                {
                    context.reset()
                    context.lineWidth = 0.075 * outerRadius
                    context.beginPath()
                    context.arc(outerRadius,
                            outerRadius,
                            outerRadius - tickmarkInset - context.lineWidth / 2,
                            (valueToAngle(245) - 90) *  Math.PI / 180.0,
                            (valueToAngle(100) - 90) *  Math.PI / 180.0)
                    context.strokeStyle = "#00c300"
                    context.stroke()
                }
            }
        }
    }
}
