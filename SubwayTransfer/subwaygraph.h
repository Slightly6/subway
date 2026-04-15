#ifndef SUBWAYGRAPH_H
#define SUBWAYGRAPH_H

#include "Line.h"
#include "station.h"

#include <QColor>
#include <QPointF>
#include <QString>
#include <qhash.h>
#include <qlist.h>

typedef QPair<int,int> Edge;

class Node{
public:
    int stationID;      //邻接点ID
    double distance;    //两点距离

    //构造函数
    Node(){};
    Node(int s, double dist) :stationID(s), distance(dist)
    {};

    //">"运算重载，用于小顶堆
    bool operator > (const Node& n) const
    {
        return this->distance>n.distance;
    }
};

class SubwayGraph
{
public:
    SubwayGraph();
    bool readFileData(QString fileName);

    QString getStationName(int s);
    QPointF getStationCoord(int s);
    QPointF getMinCoord();
    QPointF getMaxCoord();
    int getStationHash(QString stationName);
    QList<QString> getStationsNameList();
    QList<int> getStationLinesInfo(int s);

    QString getLineName(int l);
    QColor getLineColor(int l);
    int getLineHash(QString lineName);
    QList<int> getLinesHash(QList<QString> linesList);
    QList<QString> getLinesNameList();//获取线路名集合
    //获取线路的所有包含站点
    QList<QString> getLineStationsList(int l);

    bool queryTransferMinTime(int s1, int s2, QList<int>& stationsList, QList<Edge>& edgesList);
    bool queryTransferMinTransfer(int s1, int s2, QList<int>& stationsList, QList<Edge>& edgesList);

    void getGraph(QList<int>&stationsList, QList<Edge>&edgesList);
    QList<int> getCommonLines(int s1,int s2);
    void addLine(QString linename,QColor color);
    void addStation(Station s);
    void addConnection(int s1, int s2, int l);



private:
    QVector<Station> stations;
    QVector<Line> lines;
    QHash<QString,int> stationsHash;
    QHash<QString,int> linesHash;
    QSet<Edge> edges;
    QVector<QVector<Node>> graph;

protected:
    void clearData();
    void updateMinMaxLongiLati();
    void makeGraph();
    bool insertEdge(int n1,int n2);

};

#endif // SUBWAYGRAPH_H
