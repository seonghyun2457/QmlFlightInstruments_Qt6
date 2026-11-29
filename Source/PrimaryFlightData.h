#pragma once

#include <QObject>

class PrimaryFlightData : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY_MOVE(PrimaryFlightData)
public:
    explicit PrimaryFlightData(QObject *parent = nullptr);
    virtual ~PrimaryFlightData() override = default;

    /** Flight mode enum. */
    enum class FlightMode {
        Off = 0, ///<
        FD,      ///<
        CMD      ///<
    };

    /** Speed mode enum. */
    enum class SpeedMode {
        Off = 0, ///<
        FMC_SPD  ///<
    };

    /** Lateral navigation mode enum. */
    enum class LNAV {
        Off = 0, ///<
        HDG,     ///<
        NAV,     ///<
        NAV_ARM, ///<
        APR,     ///<
        APR_ARM, ///<
        BC,      ///<
        BC_ARM   ///<
    };

    /** Vertical navigation mode enum. */
    enum class VNAV {
        Off = 0, ///<
        ALT,     ///<
        IAS,     ///<
        VS,      ///<
        ALT_SEL, ///<
        GS,      ///<
        GS_ARM   ///<
    };

    /** Altimeter pressure units. */
    enum class PressureMode {
        STD = 0, ///< standard (displays STD instead of numerical value)
        MB,      ///< milibars
        IN       ///< inches of mercury
    };

    /** Course Deviation Indicator (CDI). */
    enum class CDI {
        Off = 0, ///<
        TO,      ///<
        FROM     ///<
    };

    inline double getAngleOfAttack() const { return mAngleOfAttack; }
    void setAngleOfAttack(double newAngleOfAttack);

    inline double getAngleOfSideSlip() const { return mAngleOfSideSlip; }
    void setAngleOfSideSlip(double newAngleOfSideSlip);

    inline double getRoll() const { return mRoll; }
    void setRoll(double newRoll);

    inline double getPitch() const { return mPitch; }
    void setPitch(double newPitch);

    inline double getHeading() const { return mHeading; }
    void setHeading(double newHeading);

    inline double getSlipSkid() const { return mSlipSkid; }
    void setSlipSkid(double newSlipSkid);

    inline double getTurnRate() const { return mTurnRate; }
    void setTurnRate(double newTurnRate);

    inline double getAirspeed() const { return mAirspeed; }
    void setAirspeed(double newAirspeed);

    inline double getMachNumber() const { return mMachNumber; }
    void setMachNumber(double newMachNumber);

    inline double getAltitude() const { return mAltitude; }
    void setAltitude(double newAltitude);

    inline double getPressure() const { return mPressure; }
    void setPressure(double newPressure);

    inline double getClimbRate() const { return mClimbRate; }
    void setClimbRate(double newClimbRate);

    inline double getIlsLOC() const {return mIlsLOC; }
    void setIlsLOC(double newIlsLOC);

    inline double getIlsGS() const { return mIlsGS; }
    void setIlsGS(double newIlsGS);

    inline double getFdRoll() const { return mFdRoll; }
    void setFdRoll(double newFdRoll);

    inline double getFdPitch() const { return mFdPitch; }
    void setFdPitch(double newFdPitch);

    inline double getAltitudeBug() const { return mAltitudeBug; }
    void setAltitudeBug(double newAltitudeBug);

    inline double getAirspeedBug() const { return mAirspeedBug; }
    void setAirspeedBug(double newAirspeedBug);

    inline double getHeadingBug() const { return mHeadingBug; }
    void setHeadingBug(double newHeadingBug);

    inline double getCourse() const { return mCourse; }
    void setCourse(double newCourse);

    inline double getVorDeviation() const { return mVorDeviation; }
    void setVorDeviation(double newVorDeviation);

    inline double getBearing() const {return mBearing; }
    void setBearing(double newBearing);

    inline double getDmeDistance() const { return mDmeDistance; }
    void setDmeDistance(double newDmeDistance);

    inline int getPressureMode() const { return mPressureMode; }
    void setPressureMode(PrimaryFlightData::PressureMode newPressureMode);

    inline int getFlightMode() const { return mFlightMode; }
    void setFlightMode(PrimaryFlightData::FlightMode newFlightMode);

    inline int getSpeedMode() const { return mSpeedMode; }
    void setSpeedMode(PrimaryFlightData::SpeedMode newSpeedMode);

    inline int getLateralNavigationMode() const { return mLateralNavigationMode; }
    void setLateralNavigationMode(PrimaryFlightData::LNAV newLateralNavigationMode);

    inline int getVerticalNavigationMode() const { return mVerticalNavigationMode; }
    void setVerticalNavigationMode(PrimaryFlightData::VNAV newVerticalNavigationMode);

    inline int getCourseDeviationIndicatorMode() const { return mCourseDeviationIndicatorMode; }
    void setCourseDeviationIndicatorMode(PrimaryFlightData::CDI newCourseDeviationIndicatorMode);

    inline bool getFdVisible() const { return mFdVisible; }
    void setFdVisible(bool newFdVisible);

    inline bool getIlsLOCVisible() const { return mIlsLOCVisible; }
    void setIlsLOCVisible(bool newIlsLOCVisible);

    inline bool getIlsGSVisible() const { return mIlsGSVisible; }
    void setIlsGSVisible(bool newIlsGSVisible);

    inline bool getStall() const { return mStall; }
    void setStall(bool newStall);

    inline double getLeftTankFuel() const { return mLeftTankFuel; }
    void setLeftTankFuel(double newLeftTankFuel);

    inline double getRightTankFuel() const {return mRightTankFuel; }
    void setRightTankFuel(double newRightTankFuel);

    inline double getEgt() const { return mEgt; }
    void setEgt(double newEgt);

    inline double getFuelFlow() const { return mFuelFlow; }
    void setFuelFlow(double newFuelFlow);

    inline double getEngineTemperature() const { return mEngineTemperature; }
    void setEngineTemperature(double newEngineTemperature);

    inline double getEnginePressure() const { return mEnginePressure; }
    void setEnginePressure(double newEnginePressure);

    inline double getVac() const { return mVac; }
    void setVac(double newVac);

    inline double getAmp() const { return mAmp; }
    void setAmp(double newAmp);

    inline double getRpm() const { return mRpm; }
    void setRpm(double newRpm);

signals:
    void angleOfAttackChanged();
    void angleOfSideSlipChanged();
    void rollChanged();
    void pitchChanged();
    void headingChanged();
    void slipSkidChanged();
    void turnRateChanged();
    void airspeedChanged();
    void machNumberChanged();
    void altitudeChanged();
    void pressureChanged();
    void climbRateChanged();

    void ilsLOCChanged();
    void ilsGSChanged();
    void fdRollChanged();
    void fdPitchChanged();
    void altitudeBugChanged();
    void airspeedBugChanged();
    void headingBugChanged();
    void courseChanged();
    void vorDeviationChanged();
    void bearingChanged();
    void dmeDistanceChanged();

    void flightModeChanged();
    void speedModeChanged();
    void lateralNavigationModeChanged();
    void verticalNavigationModeChanged();
    void courseDeviationIndicatorModeChanged();

    void stallChanged();
    void fdVisibleChanged();
    void pressureModeChanged();
    void ilsLOCVisibleChanged();
    void ilsGSVisibleChanged();

    void leftTankFuelChanged();
    void rightTankFuelChanged();
    void egtChanged();
    void fuelFlowChanged();
    void engineTemperatureChanged();
    void enginePressureChanged();
    void vacChanged();
    void ampChanged();
    void rpmChanged();

private:
    double mAngleOfAttack{0.0}; //
    double mAngleOfSideSlip{0.0}; //
    double mRoll{0.0}; //
    double mPitch{0.0}; //
    double mHeading{0.0}; //
    double mSlipSkid{0.0}; //
    double mTurnRate{0.0}; //
    double mAirspeed{0.0}; //
    double mMachNumber{0.0}; //
    double mAltitude{0.0}; //
    double mPressure{0.0}; //
    double mClimbRate{0.0}; //

    double mIlsLOC{0.0}; //
    double mIlsGS{0.0}; //
    double mFdRoll{0.0}; //
    double mFdPitch{0.0}; //
    double mAltitudeBug{0.0}; //
    double mAirspeedBug{0.0}; //
    double mHeadingBug{0.0}; //
    double mCourse{0.0}; //
    double mVorDeviation{0.0}; //
    double mBearing{0.0}; //
    double mDmeDistance{0.0}; //

    int mPressureMode{0};
    int mFlightMode{0};
    int mSpeedMode{0};
    int mLateralNavigationMode{0};
    int mVerticalNavigationMode{0};
    int mCourseDeviationIndicatorMode{0};

    bool mIlsLOCVisible{false}; //
    bool mIlsGSVisible{false}; //
    bool mFdVisible{false}; //
    bool mStall{false}; //

    // Misc
    double mLeftTankFuel{0.0};
    double mRightTankFuel{0.0};
    double mEgt{0.0};
    double mFuelFlow{0.0};
    double mEngineTemperature{0.0};
    double mEnginePressure{0.0};
    double mVac{0.0};
    double mAmp{0.0};
    double mRpm{0.0};

    Q_PROPERTY(double angleOfAttack READ getAngleOfAttack NOTIFY angleOfAttackChanged)
    Q_PROPERTY(double angleOfSideSlip READ getAngleOfSideSlip NOTIFY angleOfSideSlipChanged)
    Q_PROPERTY(double roll READ getRoll NOTIFY rollChanged)
    Q_PROPERTY(double pitch READ getPitch NOTIFY pitchChanged)
    Q_PROPERTY(double heading READ getHeading NOTIFY headingChanged)
    Q_PROPERTY(double slipSkid READ getSlipSkid NOTIFY slipSkidChanged)
    Q_PROPERTY(double turnRate READ getTurnRate NOTIFY turnRateChanged)
    Q_PROPERTY(double airspeed READ getAirspeed NOTIFY airspeedChanged)
    Q_PROPERTY(double machNumber READ getMachNumber NOTIFY machNumberChanged)
    Q_PROPERTY(double altitude READ getAltitude NOTIFY altitudeChanged)
    Q_PROPERTY(double pressure READ getPressure NOTIFY pressureChanged)
    Q_PROPERTY(double climbRate READ getClimbRate NOTIFY climbRateChanged)

    Q_PROPERTY(double ilsLOC READ getIlsLOC NOTIFY ilsLOCChanged)
    Q_PROPERTY(double ilsGS READ getIlsGS NOTIFY ilsGSChanged)
    Q_PROPERTY(double fdRoll READ getFdRoll NOTIFY fdRollChanged)
    Q_PROPERTY(double fdPitch READ getFdPitch NOTIFY fdPitchChanged)
    Q_PROPERTY(double altitudeBug READ getAltitudeBug NOTIFY altitudeBugChanged)
    Q_PROPERTY(double airspeedBug READ getAirspeedBug NOTIFY airspeedBugChanged)
    Q_PROPERTY(double headingBug READ getHeadingBug NOTIFY headingBugChanged)
    Q_PROPERTY(double course READ getCourse NOTIFY courseChanged)
    Q_PROPERTY(double vorDeviation READ getVorDeviation NOTIFY vorDeviationChanged)
    Q_PROPERTY(double bearing READ getBearing NOTIFY bearingChanged)
    Q_PROPERTY(double dmeDistance READ getDmeDistance NOTIFY dmeDistanceChanged)

    Q_PROPERTY(int pressureMode READ getPressureMode NOTIFY pressureModeChanged)
    Q_PROPERTY(int flightMode READ getFlightMode NOTIFY flightModeChanged)
    Q_PROPERTY(int speedMode READ getSpeedMode NOTIFY speedModeChanged)
    Q_PROPERTY(int lateralNavigationMode READ getLateralNavigationMode NOTIFY lateralNavigationModeChanged)
    Q_PROPERTY(int verticalNavigationMode READ getVerticalNavigationMode NOTIFY verticalNavigationModeChanged)
    Q_PROPERTY(int courseDeviationIndicatorMode READ getCourseDeviationIndicatorMode NOTIFY courseDeviationIndicatorModeChanged)

    Q_PROPERTY(bool ilsLOCVisible READ getIlsLOCVisible NOTIFY ilsLOCVisibleChanged)
    Q_PROPERTY(bool ilsGSVisible READ getIlsGSVisible NOTIFY ilsGSVisibleChanged)
    Q_PROPERTY(bool stall READ getStall NOTIFY stallChanged)
    Q_PROPERTY(bool fdVisible READ getFdVisible NOTIFY fdVisibleChanged)

    Q_PROPERTY(double leftTankFuel READ getLeftTankFuel WRITE setLeftTankFuel NOTIFY leftTankFuelChanged)
    Q_PROPERTY(double rightTankFuel READ getRightTankFuel WRITE setRightTankFuel NOTIFY rightTankFuelChanged)
    Q_PROPERTY(double egt READ getEgt WRITE setEgt NOTIFY egtChanged)
    Q_PROPERTY(double fuelFlow READ getFuelFlow WRITE setFuelFlow NOTIFY fuelFlowChanged)
    Q_PROPERTY(double engineTemperature READ getEngineTemperature WRITE setEngineTemperature NOTIFY engineTemperatureChanged)
    Q_PROPERTY(double enginePressure READ getEnginePressure WRITE setEnginePressure NOTIFY enginePressureChanged)
    Q_PROPERTY(double vac READ getVac WRITE setVac NOTIFY vacChanged)
    Q_PROPERTY(double amp READ getAmp WRITE setAmp NOTIFY ampChanged)
    Q_PROPERTY(double rpm READ getRpm WRITE setRpm NOTIFY rpmChanged)
};
