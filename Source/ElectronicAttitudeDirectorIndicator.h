#pragma once

#include <QObject>

#include "AttitudeIndicator.h"
#include "AirspeedIndicator.h"
#include "Altimeter.h"
#include "TurnCoordinator.h"
#include "VerticalSpeedIndicator.h"
#include "HeadingIndicator.h"

class ElectronicAttitudeDirectorIndicator : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY_MOVE(ElectronicAttitudeDirectorIndicator)
public:
    explicit ElectronicAttitudeDirectorIndicator(QObject *parent = nullptr);
    virtual ~ElectronicAttitudeDirectorIndicator() override = default;

    inline double getAngleOfAttack() const { return mAngleOfAttack; }
    inline void setAngleOfAttack(const double angleOfAttack) { mAngleOfAttack = angleOfAttack; emit angleOfAttackChanged(); }

    inline double getSideSlipAngle() const { return mSideSlipAngle; }
    inline void setSideSlipAngle(const double sideSlipAngle) { mSideSlipAngle = sideSlipAngle; emit sideSlipAngleChanged(); }

    inline double getFdRoll() const { return mFdRoll; }
    inline void setFdRoll(const double fdRoll) { mFdRoll = fdRoll; emit fdRollChanged(); }

    inline double getFdPitch() const { return mFdPitch; }
    inline void setFdPitch(const double fdPitch) { mFdPitch = fdPitch; emit fdPitchChanged(); }

    inline double getDotH() const { return mDotH; }
    inline void setDotH(const double dotH) { mDotH = dotH; emit dotHChanged(); }

    inline double getDotV() const { return mDotV; }
    inline void setDotV(const double dotV) { mDotV = dotV; emit dotVChanged(); }

    inline bool getFdVisible() const { return mFdVisible; }
    inline void setFdVisible(const bool fdVisible) { mFdVisible = fdVisible; emit fdVisibleChanged(); }

    inline bool getStallVisible() const { return mStallVisible; }
    inline void setStallVisible(const bool stallVisible) { mStallVisible = stallVisible; emit stallVisibleChanged(); }

    inline bool getDotHVisible() const { return mDotHVisible; }
    inline void setDotHVisible(const bool dotHVisible) { mDotHVisible = dotHVisible; emit dotHVisibleChanged(); }

    inline bool getDotVVisible() const { return mDotVVisible; }
    inline void setDotVVisible(const bool dotVVisible) { mDotVVisible = dotVVisible; emit dotVVisibleChanged(); }

    inline AttitudeIndicator* getAttitudeIndicator() { return &mAttitudeIndicator; }
    inline AirspeedIndicator* getAirspeedIndicator() { return &mAirspeedIndicator; }
    inline Altimeter* getAltimeter() { return &mAltimeter; }
    inline TurnCoordinator* getTurnCoordinator() { return &mTurnCoordinator; }
    inline VerticalSpeedIndicator* getVerticalSpeedIndicator() { return &mVerticalSpeedIndicator; }
    inline HeadingIndicator* getHeadingIndicator() { return &mHeadingIndicator; }

signals:
    void angleOfAttackChanged();
    void sideSlipAngleChanged();
    void fdRollChanged();
    void fdPitchChanged();
    void dotHChanged();
    void dotVChanged();

    void fdVisibleChanged();
    void stallVisibleChanged();
    void dotHVisibleChanged();
    void dotVVisibleChanged();

private:
    double mAngleOfAttack{0.0}; // Vertical position
    double mSideSlipAngle{0.0}; // Horizontal position
    double mFdRoll{0.0}; // Roll command
    double mFdPitch{0.0}; // Pitch command
    double mDotH{0.0}; // ILS Localizer deviation
    double mDotV{0.0}; // ILS Glideslope deviation

    bool mFdVisible{false}; //
    bool mStallVisible{false}; //
    bool mDotHVisible{false};
    bool mDotVVisible{false};

    AttitudeIndicator mAttitudeIndicator{this};
    AirspeedIndicator mAirspeedIndicator{this};
    Altimeter mAltimeter{this};
    TurnCoordinator mTurnCoordinator{this};
    VerticalSpeedIndicator mVerticalSpeedIndicator{this};
    HeadingIndicator mHeadingIndicator{this};

private:
    Q_PROPERTY(double angleOfAttack READ getAngleOfAttack NOTIFY angleOfAttackChanged)
    Q_PROPERTY(double sideSlipAngle READ getSideSlipAngle NOTIFY sideSlipAngleChanged)
    Q_PROPERTY(double fdRoll READ getFdRoll NOTIFY fdRollChanged)
    Q_PROPERTY(double fdPitch READ getFdPitch NOTIFY fdPitchChanged)
    Q_PROPERTY(double dotH READ getDotH NOTIFY dotHChanged)
    Q_PROPERTY(double dotV READ getDotV NOTIFY dotVChanged)

    Q_PROPERTY(bool fdVisible READ getFdVisible NOTIFY fdVisibleChanged)
    Q_PROPERTY(bool stallVisible READ getStallVisible NOTIFY stallVisibleChanged)
    Q_PROPERTY(bool dotHVisible READ getDotHVisible NOTIFY dotHVisibleChanged)
    Q_PROPERTY(bool dotVVisible READ getDotVVisible NOTIFY dotVVisibleChanged)

    Q_PROPERTY(AttitudeIndicator* attitudeIndicator READ getAttitudeIndicator CONSTANT)
    Q_PROPERTY(AirspeedIndicator* airspeedIndicator READ getAirspeedIndicator CONSTANT)
    Q_PROPERTY(Altimeter* altimeter READ getAltimeter CONSTANT)
    Q_PROPERTY(TurnCoordinator* turnCoordinator READ getTurnCoordinator CONSTANT)
    Q_PROPERTY(VerticalSpeedIndicator* verticalSpeedIndicator READ getVerticalSpeedIndicator CONSTANT)
    Q_PROPERTY(HeadingIndicator* headingIndicator READ getHeadingIndicator CONSTANT)
};
