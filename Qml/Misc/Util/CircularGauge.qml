// Qt 6 replacement for CircularGauge + CircularGaugeStyle (QtQuick.Extras /
// QtQuick.Controls.Styles), which were removed in Qt 6.
//
// Same geometry rules as the Qt 5 version:
//  - angles in degrees, 0 = 12 o'clock, positive = clockwise
//  - tickmarks start "tickmarkInset" inside the outer edge and point inwards
//  - labels are centered "labelInset" inside the outer edge
//  - the needle's bottom-center sits on the gauge center
//
// Delegates (tickmark, minorTickmark, tickmarkLabel) read their value from
// "modelData" (this replaces styleData.value).

import QtQuick

Item {
    id: gauge

    property real minimumValue: 0
    property real maximumValue: 100
    property real stepSize: 0
    property real value: 0

    property real minimumValueAngle: -145
    property real maximumValueAngle: 145

    property real tickmarkStepSize: 10
    property real labelStepSize: tickmarkStepSize
    property int minorTickmarkCount: 4

    property real tickmarkInset: 0
    property real minorTickmarkInset: 0
    property real labelInset: 0.15 * outerRadius

    readonly property real outerRadius: Math.min(width, height) / 2

    // Value clamped to the range and rounded to stepSize
    readonly property real displayValue: {
        var v = Math.max(minimumValue, Math.min(maximumValue, value))
        if (stepSize > 0)
            v = minimumValue + Math.round((v - minimumValue) / stepSize) * stepSize
        return Math.max(minimumValue, Math.min(maximumValue, v))
    }

    property Component background: null
    property Component tickmark: null
    property Component minorTickmark: null
    property Component tickmarkLabel: null
    property Component needle: null
    property Component foreground: null

    implicitWidth: 250
    implicitHeight: 250

    function valueToAngle(v) {
        if (maximumValue === minimumValue)
            return minimumValueAngle
        return minimumValueAngle
                + (v - minimumValue) / (maximumValue - minimumValue)
                * (maximumValueAngle - minimumValueAngle)
    }

    function _valuesFor(step) {
        var values = []
        if (step <= 0)
            return values
        var count = Math.floor((maximumValue - minimumValue) / step + 1e-9)
        for (var i = 0; i <= count; ++i)
            values.push(minimumValue + i * step)
        return values
    }

    function _minorValuesFor() {
        var values = []
        if (minorTickmarkCount <= 0 || tickmarkStepSize <= 0)
            return values
        var majors = _valuesFor(tickmarkStepSize)
        var minorStep = tickmarkStepSize / (minorTickmarkCount + 1)
        for (var i = 0; i < majors.length - 1; ++i)
            for (var j = 1; j <= minorTickmarkCount; ++j)
                values.push(majors[i] + j * minorStep)
        return values
    }

    readonly property var _majorValues: _valuesFor(tickmarkStepSize)
    readonly property var _minorValues: _minorValuesFor()
    readonly property var _labelValues: _valuesFor(labelStepSize)

    // Places a tickmark: rotated by its angle, its outer end "inset" from the edge
    function _placeTick(item, v, insetName) {
        item.rotation = Qt.binding(function() { return gauge.valueToAngle(v) })
        item.x = Qt.binding(function() {
            var a = gauge.valueToAngle(v) * Math.PI / 180
            var r = gauge.outerRadius - gauge[insetName] - item.height / 2
            return gauge.outerRadius + r * Math.sin(a) - item.width / 2
        })
        item.y = Qt.binding(function() {
            var a = gauge.valueToAngle(v) * Math.PI / 180
            var r = gauge.outerRadius - gauge[insetName] - item.height / 2
            return gauge.outerRadius - r * Math.cos(a) - item.height / 2
        })
    }

    // Places a label: centered on its angle, not rotated
    function _placeLabel(item, v) {
        item.x = Qt.binding(function() {
            var a = gauge.valueToAngle(v) * Math.PI / 180
            return gauge.outerRadius + (gauge.outerRadius - gauge.labelInset) * Math.sin(a) - item.width / 2
        })
        item.y = Qt.binding(function() {
            var a = gauge.valueToAngle(v) * Math.PI / 180
            return gauge.outerRadius - (gauge.outerRadius - gauge.labelInset) * Math.cos(a) - item.height / 2
        })
    }

    Item {
        id: panel
        width: 2 * gauge.outerRadius
        height: 2 * gauge.outerRadius
        anchors.centerIn: parent

        Loader {
            anchors.fill: parent
            sourceComponent: gauge.background
        }

        Repeater {
            model: gauge.minorTickmark ? gauge._minorValues : []
            delegate: gauge.minorTickmark
            onItemAdded: (index, item) => gauge._placeTick(item, gauge._minorValues[index], "minorTickmarkInset")
        }

        Repeater {
            model: gauge.tickmark ? gauge._majorValues : []
            delegate: gauge.tickmark
            onItemAdded: (index, item) => gauge._placeTick(item, gauge._majorValues[index], "tickmarkInset")
        }

        Repeater {
            model: gauge.tickmarkLabel ? gauge._labelValues : []
            delegate: gauge.tickmarkLabel
            onItemAdded: (index, item) => gauge._placeLabel(item, gauge._labelValues[index])
        }

        // Needle: bottom-center on the gauge center, rotated by the value angle
        Loader {
            id: needleLoader
            sourceComponent: gauge.needle
            readonly property real angle: gauge.valueToAngle(gauge.displayValue)
            rotation: angle
            x: gauge.outerRadius + (height / 2) * Math.sin(angle * Math.PI / 180) - width / 2
            y: gauge.outerRadius - (height / 2) * Math.cos(angle * Math.PI / 180) - height / 2
        }

        Loader {
            anchors.fill: parent
            sourceComponent: gauge.foreground
        }
    }
}
