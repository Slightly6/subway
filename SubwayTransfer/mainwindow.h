#ifndef MAINWINDOW_H
#define MAINWINDOW_H


#include "apphelp.h"
#include "graphics_view_zoom.h"
#include "managelines.h"
#include "subwaygraph.h"

#include <QMainWindow>
#include <QLabel>
#include <QGraphicsScene>
#include <QGraphicsView>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class ManageLines;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_toolEnlarge_triggered();

    void on_toolShrink_triggered();

    void on_actionAddAll_triggered();

    void on_actionAddLine_triggered();

    void on_actionAddStation_triggered();

    void on_actionAddConnect_triggered();

    void on_actionAddByText_triggered();

    void on_actionLineMap_triggered();

    void on_actionuseHelp_triggered();

    void on_actionstatusBar_triggered(bool checked);

    void on_actiontoolBar_triggered(bool checked);

    void on_actionQt_triggered();

    void on_actionClose_triggered();

    void timerUpdate();

    void tabWidgetCurrentChanged();

    void addLine();

    void addStation();

    void addConnection();
    //文本方式添加功能函数
    void addByText();
    //更新换乘选择信息
    void updateTranserQueryInfo();
    //换乘出发线路改变槽函数
    void transferStartLineChanged(QString lineName);
    //换乘目的线路改变槽函数
    void transferDstLineChanged(QString lineName);
    //换乘查询槽函数
    void transferQuery();


protected:
    Ui::MainWindow *ui;
    Graphics_view_zoom *myView;     //自定义视图，用于鼠标缩放
    QGraphicsScene *scene;          //场景
    SubwayGraph* subwayGraph;       //后端管理类
    ManageLines* manageLines;       //添加功能前端管理类
    AppHelp* appHelp;               //帮助显示类

    void drawEdges(const QList<Edge>& Edges);
    void drawStations(const QList<int>& stations);
    QString getLinesName(const QList<int>& linesList);
    QPointF transferCoord(QPointF coord);
    QColor getLinesColor(const QList<int>& linesList);

private:
    QLabel *statusLabel1,*statusLabel2,*statusLabel3;
    void myConnect();       //连接信号和槽函数
    void initStatusBar();   //初始化状态栏

};
#define LINE_INFO_WIDTH 0   //预留边框用于信息展示
#define MARGIN 30           //视图左边距
#define NET_WIDTH 2000      //网络图最大宽度
#define NET_HEIGHT 2000     //网络图最大高度
#define SCENE_WIDTH (LINE_INFO_WIDTH+MARGIN*2+NET_WIDTH)    //视图宽度
#define SCENE_HEIGHT (MARGIN*2+NET_HEIGHT)                  //视图高度

#define EDGE_PEN_WIDTH 2    //线路边宽
#define NODE_HALF_WIDTH 3   //节点大小

#endif // MAINWINDOW_H
