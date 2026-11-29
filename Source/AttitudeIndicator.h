#pragma once

#include <QObject>

class AttitudeIndicator : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY_MOVE(AttitudeIndicator)
public:
    explicit AttitudeIndicator(QObject *parent = nullptr);
    virtual ~AttitudeIndicator() override = default;

    inline double getRoll() const { return mRoll; }
    inline void setRoll(const double roll) { mRoll = roll; emit rollChanged(); }

    inline double getPitch() const { return mPitch; }
    inline void setPitch(const double pitch) { mPitch = pitch; emit pitchChanged(); }
signals:
    void rollChanged();
    void pitchChanged();

private:
    double mRoll{0.0}; // Bank angle
    double mPitch{0.0}; // Pitch angle

private:
    Q_PROPERTY(double roll READ getRoll NOTIFY rollChanged)
    Q_PROPERTY(double pitch READ getPitch NOTIFY pitchChanged)
};
