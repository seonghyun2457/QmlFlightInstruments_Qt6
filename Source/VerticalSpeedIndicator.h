#pragma once

#include <QObject>

class VerticalSpeedIndicator : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY_MOVE(VerticalSpeedIndicator)
public:
    explicit VerticalSpeedIndicator(QObject *parent = nullptr);
    virtual ~VerticalSpeedIndicator() override = default;

    double getClimbRate() const { return mClimbRate; }
    void setClimbRate(const double climbRate) { mClimbRate = climbRate; emit climbRateChagned(); }

signals:
    void climbRateChagned();

private:
    double mClimbRate{0.0};

private:
    Q_PROPERTY(double climbRate READ getClimbRate NOTIFY climbRateChagned)
};
