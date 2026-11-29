#pragma once

#include <QObject>

class TurnCoordinator : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY_MOVE(TurnCoordinator)
public:
    explicit TurnCoordinator(QObject *parent = nullptr);
    virtual ~TurnCoordinator() override = default;

    inline double getSlipSkid() const { return mSlipSkid; }
    inline void setSlipSkid(const double slipSkid) { mSlipSkid = slipSkid; emit slipSkidChanged(); }

    inline double getTurnRate() const { return mTurnRate; }
    inline void setTurnRate(const double turnRate) { mTurnRate = turnRate; emit turnRateChanged(); }

signals:
    void slipSkidChanged();
    void turnRateChanged();

private:
    double mSlipSkid{0.0}; // Slip/skid indicator under the roll scale
    double mTurnRate{0.0}; // Turn-rate marker at the bottom

private:
    Q_PROPERTY(double slipSkid READ getSlipSkid NOTIFY slipSkidChanged)
    Q_PROPERTY(double turnRate READ getTurnRate NOTIFY turnRateChanged)
};
