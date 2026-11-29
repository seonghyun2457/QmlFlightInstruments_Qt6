#pragma once

#include <QObject>

#include "ElectronicAttitudeDirectorIndicator.h"
#include "ElectronicHorizontalSituationIndicator.h"

class ElectronicFlightInstrumentSystem : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY_MOVE(ElectronicFlightInstrumentSystem)
public:
    explicit ElectronicFlightInstrumentSystem(QObject *parent = nullptr);
    virtual ~ElectronicFlightInstrumentSystem() override = default;

    inline ElectronicAttitudeDirectorIndicator* getElectronicAttitudeDirectorIndicator() { return &mElectronicAttitudeDirectorIndicator; }
    inline ElectronicHorizontalSituationIndicator* getElectronicHorizontalSituationIndicator() { return &mElectronicHorizontalSituationIndicator; }

signals:

private:
    ElectronicAttitudeDirectorIndicator mElectronicAttitudeDirectorIndicator{this};
    ElectronicHorizontalSituationIndicator mElectronicHorizontalSituationIndicator{this};

private:
    Q_PROPERTY(ElectronicAttitudeDirectorIndicator* electronicAttitudeDirectorIndicator READ getElectronicAttitudeDirectorIndicator CONSTANT)
    Q_PROPERTY(ElectronicHorizontalSituationIndicator* electronicHorizontalSituationIndicator READ getElectronicHorizontalSituationIndicator CONSTANT)
};
