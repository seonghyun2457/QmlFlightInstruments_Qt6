#pragma once

#include <QObject>

class Altimeter : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY_MOVE(Altimeter)
public:
    explicit Altimeter(QObject *parent = nullptr);
    virtual ~Altimeter() override = default;

    double getAltitude() const { return mAltitude; }
    void setAltitude(const double altitude) { mAltitude = altitude; emit altitudeChanged(); }

    inline double getAltitudeBug() const { return mAltitudeBug; }
    inline void setAltitudeBug(const double altitudeBug) { mAltitudeBug = altitudeBug; emit altitudeBugChanged(); }

    double getPressure() const { return mPressure; }
    void setPressure(const double pressure) { mPressure = pressure; emit pressureChanged(); }

signals:
    void altitudeChanged();
    void altitudeBugChanged();
    void pressureChanged();

private:
    double mAltitude{0.0};
    double mAltitudeBug{0.0};
    double mPressure{0.0};

private:
    Q_PROPERTY(double altitude READ getAltitude NOTIFY altitudeChanged)
    Q_PROPERTY(double altitudeBug READ getAltitudeBug NOTIFY altitudeBugChanged)
    Q_PROPERTY(double pressure READ getPressure NOTIFY pressureChanged)
};
