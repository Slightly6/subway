#include "subwaygraph.h"

#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <queue>

SubwayGraph::SubwayGraph()
{

}

bool SubwayGraph::readFileData(QString fileName)
{
    QFile file(fileName);
    if(!file.open(QIODevice::ReadOnly)){
        return false;
    }
    QTextStream in(&file);
    while(!in.atEnd()){
        Line line;
        Station station;
        QString id,name,colour,fromTo,totalStations;
        QString color,froms,tos;
        bool ok;
        int total;
        int lvIndex,svIndex1,svIndex2;

        in>>id>>line.id;
        in>>name>>line.name;
        in>>colour>>color;
        line.color.setRgba(color.remove(0,1).toInt(&ok,16));
        in>>fromTo>>froms>>tos;
        line.fromTo.push_back(froms);
        line.fromTo.push_back(tos);
        in>>totalStations>>total;
        if(linesHash.count(line.name)){
            lvIndex=linesHash[line.name];
            lines[lvIndex].fromTo.push_back(froms);
            lines[lvIndex].fromTo.push_back(tos);
        }else{
            lvIndex=linesHash[line.name]=lines.size();
            lines.push_back(line);
        }
        QString longlat;
        QStringList strList;
        svIndex1=-1;
        for(int i=0;i<total&&!in.atEnd();i++)
        {
            in>>station.id>>station.name>>longlat;
            strList=longlat.split(",");
            station.longitude=strList.first().toDouble();
            station.latitude=strList.last().toDouble();
            if(stationsHash.count(station.name)){
                svIndex1=stationsHash[station.name];

            }else{
                svIndex1=stationsHash[station.name]=stations.size();
                stations.push_back(station);
            }
            stations[svIndex1].linesInfo.insert(lvIndex);
            lines[lvIndex].stationsSet.insert(svIndex1);
            if(i){
                lines[lvIndex].edges.insert(Edge(svIndex1, svIndex2));
                lines[lvIndex].edges.insert(Edge(svIndex2, svIndex1));
                insertEdge(svIndex2, svIndex1);
            }
            svIndex2=svIndex1;
        }

        bool flag = id=="id:" && name=="name:" && colour=="colour:" && fromTo=="fromTo:"
                && totalStations=="totalStations:" && ok && !in.atEnd();
        if(flag==false){
            file.close();
            clearData();
            return false;
        }
        in.readLine();

    }
    file.close();
    updateMinMaxLongiLati();

    return true;
}

QString SubwayGraph::getStationName(int s)
{
    return stations[s].name;

}

QPointF SubwayGraph::getStationCoord(int s)
{
    return QPointF(stations[s].longitude,stations[s].latitude);
}

QPointF SubwayGraph::getMinCoord()
{
    return QPointF(Station::minLongitude, Station::minLatitude);
}

QPointF SubwayGraph::getMaxCoord()
{
    return QPointF(Station::maxLongitude, Station::maxLatitude);
}

QList<int> SubwayGraph::getStationLinesInfo(int s)
{
    return stations[s].linesInfo.values();
}

int SubwayGraph::getStationHash(QString stationName)
{
    if(stationsHash.contains(stationName)){
        return stationsHash[stationName];
    }
    return -1;
}

QList<QString> SubwayGraph::getStationsNameList()
{
    QList<QString> a;
    for(auto &l:stations){
        a.push_back(l.name);
    }
    return a;
}



QString SubwayGraph::getLineName(int l)
{
    return lines[l].name;
}

QColor SubwayGraph::getLineColor(int l)
{
    return lines[l].color;
}

int SubwayGraph::getLineHash(QString lineName)
{
    if(linesHash.contains(lineName)){
        return linesHash[lineName];
    }
    return -1;
}

QList<int> SubwayGraph::getLinesHash(QList<QString> linesList)
{
    QList<int> a;
    for(auto &l:linesList){
        a.push_back(getLineHash(l));
    }
    return a;
}

QList<QString> SubwayGraph::getLinesNameList()
{
    QList<QString> a;
    for(auto &l:lines){
        a.push_back(l.name);
    }
    return a;
}

QList<QString> SubwayGraph::getLineStationsList(int l)
{
    QList<QString> a;
    for(auto &g:lines[l].stationsSet){
        a.push_back(stations[g].name);
    }
    return a;
}

bool SubwayGraph::queryTransferMinTime(int s1, int s2, QList<int>&stationsList, QList<Edge>&edgesList)
{
#define INF 999999999
    stationsList.clear();
    edgesList.clear();

    if(s1==s2)
    {
        stationsList.push_back(s2);
        stationsList.push_back(s1);
        return true;
    }
    makeGraph();

    std::vector<int> path(stations.size(), -1);
    std::vector<double> dist(stations.size(), INF);
    dist[s1]=0;
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> priQ;
    priQ.push(Node(s1, 0));
    while(!priQ.empty())
    {
        Node top=priQ.top();
        priQ.pop();
        if(top.stationID==s2)
        {
            break ;
        }

        for (int i=0; i<graph[top.stationID].size(); ++i)
        {
            Node &adjNode=graph[top.stationID][i];
            if(top.distance+adjNode.distance<dist[adjNode.stationID])
            {
                path[adjNode.stationID]=top.stationID;
                dist[adjNode.stationID]=top.distance+adjNode.distance;
                priQ.push(Node(adjNode.stationID, dist[adjNode.stationID]));
            }
        }
    }

    if(path[s2]==-1)
    {
        return false;
    }
    int p=s2;
    while(path[p]!=-1)
    {
        stationsList.push_front(p);
        edgesList.push_front(Edge(path[p],p));
        p=path[p];
    }
    stationsList.push_front(s1);

//    qDebug()<<"s1="<<s1<<" s2="<<s2<<" size= "<<stationsList.size()<<" "<<edgesList.size()<<"\n";
    return true;
}

//获取最少换乘的线路
bool SubwayGraph::queryTransferMinTransfer(int s1, int s2, QList<int>&stationsList, QList<Edge>&edgesList)
{
    stationsList.clear();
    edgesList.clear();

    if(s1==s2)
    {
        stationsList.push_back(s2);
        stationsList.push_back(s1);
        return true;
    }

    std::vector<bool> linesVisted(lines.size(),false);
    std::vector<int> path(stations.size(),-1);
    path[s1]=-2;
    std::queue<int> que;
    que.push(s1);

    while(!que.empty())
    {
        int top=que.front();
        que.pop();
        for (auto &l: stations[top].linesInfo)
        {
            if(!linesVisted[l])
            {
                linesVisted[l]=true;
                for (auto &s: lines[l].stationsSet)
                {
                    if(path[s]==-1)
                    {
                        path[s]=top;
                        que.push(s);
                    }
                }
            }
        }
    }

    if(path[s2]==-1)
    {
        return false;
    }
    int p=s2;
    while(path[p]!=-2)
    {
        stationsList.push_front(p);
        edgesList.push_front(Edge(path[p],p));
        p=path[p];
    }
    stationsList.push_front(s1);
    return true;
}

void SubwayGraph::getGraph(QList<int> &stationsList, QList<Edge> &edgesList)
{
    stationsList.clear();
    for(int i=0;i<stations.size();i++){
        stationsList.push_back(i);
    }
    edgesList=edges.values();
}

QList<int> SubwayGraph::getCommonLines(int s1, int s2)
{
    QList<int> a;
    for(auto &s:stations[s1].linesInfo){
        if(stations[s2].linesInfo.contains(s)){
           a.push_back(s);
        }
    }
    return a;
}

void SubwayGraph::addLine(QString linename, QColor color)
{
    linesHash[linename]=lines.size();
    lines.push_back(Line(linename,color));
}

void SubwayGraph::addStation(Station s)
{
   int a=stations.size();
   stationsHash[s.name]=a;
   for(auto &l:s.linesInfo){
       lines[l].stationsSet.insert(a);
   }
   updateMinMaxLongiLati();
}

void SubwayGraph::addConnection(int s1, int s2, int l)
{
    insertEdge(s1,s2);
    lines[l].edges.insert(Edge(s1,s2));
}

void SubwayGraph::clearData()
{
    stations.clear();
    lines.clear();
    stationsHash.clear();
    linesHash.clear();
    edges.clear();
    graph.clear();
}

void SubwayGraph::updateMinMaxLongiLati()
{
    double minLongitude=200,minLatitude=200;
    double maxLongitude=0,maxLatitude=0;
    for (auto &s : stations)
    {
        minLongitude = qMin(minLongitude, s.longitude);
        minLatitude = qMin(minLatitude, s.latitude);
        maxLongitude = qMax(maxLongitude, s.longitude);
        maxLatitude = qMax(maxLatitude, s.latitude);
    }
    Station::minLongitude = minLongitude;
    Station::minLatitude = minLatitude;
    Station::maxLongitude = maxLongitude;
    Station::maxLatitude = maxLatitude;
}

void SubwayGraph::makeGraph()
{
    graph.clear();
    graph=QVector<QVector<Node>>(stations.size(), QVector<Node>());
    for (auto &a : edges)
    {
        double dist=stations[a.first].distance(stations[a.second]);
        graph[a.first].push_back(Node(a.second, dist));
        graph[a.second].push_back(Node(a.first, dist));
    }
}


bool SubwayGraph::insertEdge(int n1, int n2)
{
    if(edges.contains(Edge(n1,n2))||edges.contains(Edge(n2,n1))){
        return false;
    }
    edges.insert(Edge(n1,n2));
    return true;
}
