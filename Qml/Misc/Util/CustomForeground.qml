import QtQuick
import QtQuick.Effects

Rectangle {
    id: root
    width: 2 * radius
    height: 2 * radius
    radius: 10

    gradient: Gradient {
        GradientStop { position: 0.0; color: "#333333" }
        GradientStop { position: 1.0; color: "#101010" }
    }

    layer.enabled: true
    layer.effect: MultiEffect {
        shadowEnabled: true
        shadowColor: "#000000"
        shadowHorizontalOffset: 0.2 * root.radius
        shadowVerticalOffset: 0.2 * root.radius
        shadowBlur: 0.4
    }
}