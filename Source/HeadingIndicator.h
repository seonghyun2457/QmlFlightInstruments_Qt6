#pragma once

#include <QObject>

class HeadingIndicator : public QObject
{
    Q_OBJECT
    Q_DISABLE_COPY_MOVE(HeadingIndicator)
public:
    explicit HeadingIndicator(QObject *parent = nullptr);
    virtual ~HeadingIndicator() override = default;

    inline double getHeading() const { return mHeading; }
    inline void setHeading(const double heading) { mHeading = heading; emit headingChanged(); }

    inline double getHeadingBug() const { return mHeadingBug; }
    inline void setHeadingBug(const double headingBug) { mHeadingBug = headingBug; emit headingBugChanged(); }

signals:
    void headingChanged();
    void headingBugChanged();

private:
    double mHeading{0.0};
    double mHeadingBug{0.0};

private:
    Q_PROPERTY(double heading READ getHeading NOTIFY headingChanged)
    Q_PROPERTY(double headingBug READ getHeadingBug NOTIFY headingBugChanged)
};
