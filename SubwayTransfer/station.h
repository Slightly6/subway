#ifndef STATION_H
#define STATION_H

#include <QSet>
#include <QString>

class SubwayGraph;
class QTextStream;

class Station
{
protected:
    int id;
    QString name;
    double longitude,latitude;
    QSet<int> linesInfo;
    static double minLongitude, minLatitude, maxLongitude, maxLatitude;

    int distance(const Station &other);

    friend class SubwayGraph;
    friend class QTextStream;


public:
    Station(){};
    Station(QString nameStr, double longi, double lati, QList<int> linesList);

    friend class SubwayGraph;
    friend class QTextStream;

};

#endif // STATION_H
