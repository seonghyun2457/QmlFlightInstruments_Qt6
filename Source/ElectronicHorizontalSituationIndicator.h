#pragma once

#include <QObject>

#include "HeadingIndicator.h"

class ElectronicHorizontalSituationIndicator : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY_MOVE(ElectronicHorizontalSituationIndicator)
public:
    explicit ElectronicHorizontalSituationIndicator(QObject *parent = nullptr);
    virtual ~ElectronicHorizontalSituationIndicator() override = default;

    inline double getCourse() const { return mCourse; }
    inline void setCourse(const double course) { mCourse = course; emit courseChanged(); }

    inline double getDeviation() const { return mDeviation; }
    inline void setDeviation(const double deviation) { mDeviation = deviation; emit deviationChanged(); }

    inline double getBearing() const { return mBearing; }
    inline void setBearing(const double bearing) { mBearing = bearing; emit bearingChanged(); }

    inline double getDistance() const { return mDistance; }
    inline void setDistance(const double distance) { mDistance = distance; emit distanceChanged(); }

    inline HeadingIndicator* getHeadingIndicator() { return &mHeadingIndicator; }

signals:
    void courseChanged();
    void deviationChanged();
    void bearingChanged();
    void distanceChanged();

private:
    HeadingIndicator mHeadingIndicator{this};
    double mCourse{0.0};
    double mDeviation{0.0};
    double mBearing{0.0};
    double mDistance{0.0};

private:
    Q_PROPERTY(double course READ getCourse NOTIFY courseChanged)
    Q_PROPERTY(double deviation READ getDeviation NOTIFY deviationChanged)
    Q_PROPERTY(double bearing READ getBearing NOTIFY bearingChanged)
    Q_PROPERTY(double distance READ getDistance NOTIFY distanceChanged)

    Q_PROPERTY(HeadingIndicator* headingIndicator READ getHeadingIndicator CONSTANT)
};
