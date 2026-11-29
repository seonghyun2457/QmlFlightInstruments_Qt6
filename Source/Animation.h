#pragma once

#include "PrimaryFlightData.h"

#include <QObject>
#include <QTimer>

class Animation : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY_MOVE(Animation)
public:
    explicit Animation(QObject *parent = nullptr);
    virtual ~Animation() override = default;

    void setPfd(PrimaryFlightData *newPfd);

public slots:
    void update();
    void init();

private:
    PrimaryFlightData *mPfd;
    QTimer mTimer;
    double mPlayTime;
    quint64 mPreviousTime;
};
