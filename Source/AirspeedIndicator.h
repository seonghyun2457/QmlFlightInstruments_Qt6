#pragma once

#include <QObject>

class AirspeedIndicator : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY_MOVE(AirspeedIndicator)
public:
    explicit AirspeedIndicator(QObject *parent = nullptr);
    virtual ~AirspeedIndicator() override = default;

    double getAirspeed() const { return mAirspeed; }
    void setAirspeed(const double airspeed) { mAirspeed = airspeed; emit airspeedChanged(); }

    inline double getAirspeedBug() const { return mAirspeedBug; }
    inline void setAirspeedBug(const double airspeedBug) { mAirspeedBug = airspeedBug; emit airspeedBugChanged(); }

    inline double getMachNumber() const { return mMachNumber; }
    inline void setMachNumber(const double machNumber) { mMachNumber = machNumber; emit machNumberChanged(); }

signals:
    void airspeedChanged();
    void airspeedBugChanged();
    void machNumberChanged();

private:
    double mAirspeed{0.0};
    double mAirspeedBug{0.0}; // Magenta speed bug
    double mMachNumber{0.0}; //

private:
    Q_PROPERTY(double airspeed READ getAirspeed NOTIFY airspeedChanged)
    Q_PROPERTY(double airspeedBug READ getAirspeedBug NOTIFY airspeedBugChanged)
    Q_PROPERTY(double machNumber READ getMachNumber NOTIFY machNumberChanged)
};
