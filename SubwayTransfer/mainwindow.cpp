#include "ui_mainwindow.h"
#include "mainwindow.h"
#include "managelines.h"
#include "ui_managelines.h"

#include <QGraphicsItem>
#include <QMessageBox>
#include <QColorDialog>
#include <QTimer>
#include <QDateTime>
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    myView = new Graphics_view_zoom(ui->graphicsView);
    myView->set_modifiers(Qt::NoModifier);
    ui->graphicsView->setRenderHint(QPainter::Antialiasing);

    scene=new QGraphicsScene;
    scene->setSceneRect(-LINE_INFO_WIDTH,0,SCENE_WIDTH,SCENE_HEIGHT);
    ui->graphicsView->setScene(scene);
    ui->graphicsView->setDragMode(QGraphicsView::ScrollHandDrag);

    initStatusBar();

    manageLines=new ManageLines(this);
    subwayGraph=new SubwayGraph;
    appHelp=new AppHelp();

    bool flag=subwayGraph->readFileData(":/data/outLine.txt");
    if(!flag){
        QMessageBox box;
        box.setWindowTitle(tr("error information"));
        box.setIcon(QMessageBox::Warning);
        box.setText("读取数据错误!\n将无法展示内置线路！");
        box.addButton(tr("确定"),QMessageBox::AcceptRole);
        if (box.exec() == QMessageBox::Accepted)
        {
            box.close();
        }
    }
    myConnect();

    updateTranserQueryInfo();
    on_actionLineMap_triggered();

}

MainWindow::~MainWindow()
{
    delete ui;
    delete myView;
    delete scene;
    delete subwayGraph;
    delete manageLines;
    delete appHelp;
}


void MainWindow::on_toolEnlarge_triggered()
{
    statusLabel3->setText(tr("已放大"));
    ui->graphicsView->scale(1.5,1.5);
}

void MainWindow::on_toolShrink_triggered()
{
    statusLabel3->setText(tr("已缩小"));
    ui->graphicsView->scale(2.0/3,2.0/3);
}

void MainWindow::on_actionAddAll_triggered()
{
    statusLabel3->setText(tr("添加线路、站点、连接关系"));
    manageLines->setAllVisible();
    manageLines->show();

}

void MainWindow::on_actionAddLine_triggered()
{
    statusLabel3->setText("添加线路");
    manageLines->setAddLineVisible();
    manageLines->show();
}

void MainWindow::on_actionAddStation_triggered()
{
    statusLabel3->setText("添加站点");
    manageLines->setAddStationVisible();
    manageLines->show();
}

void MainWindow::on_actionAddConnect_triggered()
{
    statusLabel3->setText(tr("添加连接关系"));
    manageLines->setAddConnectionVisible();
    manageLines->show();
}

void MainWindow::on_actionAddByText_triggered()
{
    statusLabel3->setText(tr("文本方式简易添加"));
    manageLines->setAddByTextVisible();
    manageLines->show();
}

void MainWindow::on_actionLineMap_triggered()
{
    statusLabel3->setText("上海地图");
    QList<int> stations;
    QList<Edge> edges;
    subwayGraph->getGraph(stations,edges);
    drawStations(stations);
    drawEdges(edges);

}

void MainWindow::on_actionuseHelp_triggered()
{
    appHelp->show();
}

void MainWindow::on_actionstatusBar_triggered(bool checked)
{
    if(checked)
    {
        ui->statusBar->show();
    }
    else
    {
        ui->statusBar->hide();
    }
}

void MainWindow::on_actiontoolBar_triggered(bool checked)
{
    if(checked)
    {
        ui->mainToolBar->show();
    }
    else
    {
        ui->mainToolBar->hide();
    }
}

void MainWindow::on_actionQt_triggered()
{
    QMessageBox::aboutQt(this,tr("关于Qt"));
}

void MainWindow::on_actionClose_triggered()
{
    close();
}

void MainWindow::timerUpdate()
{
    QDateTime time = QDateTime::currentDateTime();
    QString str=time.toString("yyyy-MM-dd hh:mm:ss dddd");
    statusLabel2->setText(str);
}

void MainWindow::tabWidgetCurrentChanged()
{
    QWidget* widget=manageLines->ui->tabWidget->currentWidget();
    if(widget==manageLines->tabWidgetsVector[1])
    {
        manageLines->linesNameList=subwayGraph->getLinesNameList();
        manageLines->updateLinesListWidget();
    }
    else if(widget==manageLines->tabWidgetsVector[2])
    {
        manageLines->linesNameList=subwayGraph->getLinesNameList();
        manageLines->stationsNameList=subwayGraph->getLinesNameList();

        manageLines->ui->comboBoxConnectStation1->setMaxCount(manageLines->stationsNameList.size());
        manageLines->ui->comboBoxConnectStation2->setMaxCount(manageLines->stationsNameList.size());
        manageLines->ui->comboBoxConnectLine->setMaxCount(manageLines->linesNameList.size());
        manageLines->updateComboBox();
    }
}

void MainWindow::addLine()
{
    QMessageBox box;
    box.setWindowTitle(tr("添加线路"));
    box.setWindowIcon(QIcon(":/icon/subway.png"));
    if(manageLines->lineName.isEmpty())
    {
        box.setIcon(QMessageBox::Warning);
        box.setText(tr("请输入线路"));
    }
    else if(subwayGraph->getLineHash(manageLines->lineName)==-1)
    {
        box.setIcon(QMessageBox::Information);
        box.setText(tr("线路：")+manageLines->lineName+tr(" 添加成功！"));
        subwayGraph->addLine(manageLines->lineName,manageLines->lineColor);
        updateTranserQueryInfo();
    }
    else
    {
        box.setIcon(QMessageBox::Critical);
        box.setText(tr("添加失败！\n错误原因：线路名已存在！"));
    }
    if(box.exec()==QMessageBox::Accepted){
        box.close();
    }
    updateTranserQueryInfo();
}

void MainWindow::addStation()
{
    QMessageBox box;
    box.setWindowIcon(QIcon(":/icon/station.png"));
    box.setWindowTitle(tr("添加站点"));
    if(manageLines->stationName.isEmpty())
    {
        box.setIcon(QMessageBox::Warning);
        box.setText(tr("请输入站点"));
    }
    else if(manageLines->linesSelected.isEmpty())
    {
        box.setIcon(QMessageBox::Warning);
        box.setText(tr("请选择路线"));
    }
    else
    {
        if(subwayGraph->getStationHash(manageLines->stationName)!=-1)
        {
            box.setIcon(QMessageBox::Critical);
            box.setText(tr("添加失败！\n错误原因：站点已存在！"));
        }
        else
        {
            Station s(manageLines->stationName, manageLines->longitude, manageLines->latitude,
                      subwayGraph->getLinesHash(manageLines->linesSelected));
            subwayGraph->addStation(s);
            box.setText(tr("站点：")+manageLines->stationName+tr(" 添加成功！"));
            updateTranserQueryInfo();
        }
    }
    if(box.exec()==QMessageBox::Accepted){
        box.close();
    }
    updateTranserQueryInfo();
    on_actionLineMap_triggered();
}

void MainWindow::addConnection()
{
    QString stations1=manageLines->ui->comboBoxConnectStation1->currentText();
    QString stations2=manageLines->ui->comboBoxConnectStation2->currentText();
    int s1=subwayGraph->getStationHash(stations1);
    int s2=subwayGraph->getStationHash(stations2);
    int l=subwayGraph->getLineHash(manageLines->ui->comboBoxConnectLine->currentText());

    QMessageBox box;
    box.setWindowTitle(tr("添加连接"));
    box.setWindowIcon(QIcon(":/icon/icon/connect.png"));
    if(s1==-1||s2==-1||l==-1)
    {
        box.setIcon(QMessageBox::Warning);
        box.setText(tr("请选择已有的站点和线路！"));
    }
    else if(s1==s2)
    {
        box.setIcon(QMessageBox::Warning);
        box.setText(tr("站点不能一致！"));
    }
    else if(!subwayGraph->getStationLinesInfo(s1).contains(l))
    {
        box.setIcon(QMessageBox::Critical);
        box.setText(tr("连接失败！\n错误原因：所属线路不包含站点1"));
    }
    else if(!subwayGraph->getStationLinesInfo(s2).contains(l))
    {
        box.setIcon(QMessageBox::Critical);
        box.setText(tr("连接失败！\n错误原因：所属线路不包含站点2"));
    }
    else
    {
        box.setIcon(QMessageBox::Information);
        box.setText(tr("添加连接成功！"));
        subwayGraph->addConnection(s1,s2,l);
    }
    if(box.exec()==QMessageBox::Accepted)
    {
        box.close();
    }
    updateTranserQueryInfo();
    on_actionLineMap_triggered();
}

void MainWindow::addByText()
{
    QString writeFile="userAdd.txt";
    QFile file(writeFile);
    if(!file.open(QIODevice::WriteOnly|QIODevice::Text)){
        QMessageBox::critical(NULL,"提示","无法创建文件");
        return ;
    }
    QTextStream out(&file);
    out<<manageLines->ui->textEdit->toPlainText();
    file.close();

    QMessageBox box;
    box.setWindowIcon(QIcon(":/icon/add.png"));
    box.setWindowTitle(tr("文本添加"));
    bool flag=subwayGraph->readFileData(writeFile);
    if(flag)
    {
        QMessageBox::information(this, tr("文本添加"), tr("添加成功"));
    }
    else
    {
        QMessageBox::critical(this, tr("文本添加"), tr("添加失败，数据被擦除！"));

    }
    if(box.exec()==QMessageBox::Accepted)
    {
        box.close();
    }
    updateTranserQueryInfo();
    on_actionLineMap_triggered();

}

void MainWindow::updateTranserQueryInfo()
{

    statusLabel3->setText(tr("已更新数据"));
    QComboBox* comboL1=ui->comboBoxStartLine;
    QComboBox* comboL2=ui->comboBoxDstLine;

    comboL1->clear();
    comboL2->clear();
    QList<QString> linesList=subwayGraph->getLinesNameList();
    for(auto &a:linesList)
    {
        comboL1->addItem(a);
        comboL2->addItem(a);
    }
    transferStartLineChanged(comboL1->itemText(0));
    transferDstLineChanged(comboL2->itemText(0));
}

void MainWindow::transferStartLineChanged(QString lineName)
{
    QComboBox* comboS1=ui->comboBoxStartStation;
    comboS1->clear();
    int lineHash=subwayGraph->getLineHash(lineName);
    if(lineHash==-1)
    {
        return ;
    }
    QList<QString> stationsList=subwayGraph->getLineStationsList(lineHash);
    for (auto &a:stationsList) {
        comboS1->addItem(a);
    }
}

void MainWindow::transferDstLineChanged(QString lineName)
{
    QComboBox* comboS2=ui->comboBoxDstStation;
    comboS2->clear();
    int lineHash=subwayGraph->getLineHash(lineName);
    if(lineHash==-1)
    {
        return ;
    }
    QList<QString> list=subwayGraph->getLineStationsList(lineHash);
    for(auto &a:list)
    {
        comboS2->addItem(a);
    }

}

void MainWindow::transferQuery()
{
    int s1=subwayGraph->getStationHash(ui->comboBoxStartStation->currentText());
    int s2=subwayGraph->getStationHash(ui->comboBoxDstStation->currentText());
    int way=ui->radioButtonMinTime->isChecked()?1:2;
    if(s1==-1||s2==-1)
    {
        QMessageBox::warning(this, tr("换乘查询"), tr("请选择有站点的线路"));
    }
    else
    {
        QList<int> stationsList;
        QList<Edge> edgesList;
        bool flag=true;
        if(way==1)
        {
            flag=subwayGraph->queryTransferMinTime(s1,s2,stationsList,edgesList);
        }
        else
        {
            flag=subwayGraph->queryTransferMinTransfer(s1,s2,stationsList,edgesList);
        }
        if(flag)
        {
            statusLabel3->setText(tr("换乘查询成功！"));
            scene->clear();
            drawStations(stationsList);
            drawEdges(edgesList);
            QString text=way==1?("以下线路时间最短，共换乘"+QString::number(stationsList.size()-1)+"个站点\n\n"):
                                ("以下线路换乘最少，共换乘"+QString::number(stationsList.size()-1)+"条线路\n\n");
            for(int i=0; i<stationsList.size(); ++i)
            {
                if(i)
                {
                    text+="\n  ↓\n";
                }
                text+=subwayGraph->getStationName(stationsList[i]);
                QString linesStr=getLinesName(subwayGraph->getStationLinesInfo(stationsList[i]));
                text+=linesStr;
            }
            QTextBrowser* browser=ui->textBrowserRoute;
            browser->clear();
            browser->setText(text);
        }
        else
        {
            QMessageBox::warning(this, tr("换乘查询"), tr("您选择的起始和终止站点暂时无法到达！"));
        }
    }
}

void MainWindow::drawEdges(const QList<Edge> &Edges)
{
    for(int i=0;i<Edges.size();i++)
    {
        int s1=Edges[i].first;
        int s2=Edges[i].second;
        QList<int> lineList=subwayGraph->getCommonLines(s1,s2);
        QColor color=getLinesColor(lineList);
        QString tip="途经： "+subwayGraph->getStationName(s1)+"--"+subwayGraph->getStationName(s2)+"\n线路：";
        tip+=getLinesName(lineList);
        QPointF s1Pos=transferCoord(subwayGraph->getStationCoord(s1));
        QPointF s2Pos=transferCoord(subwayGraph->getStationCoord(s2));
        QGraphicsLineItem* item=new QGraphicsLineItem;
        item->setPen(QPen(color,EDGE_PEN_WIDTH));
        item->setToolTip(tip);
        item->setCursor(Qt::PointingHandCursor);
        item->setPos(s1Pos);
        item->setLine(0, 0, s2Pos.x()-s1Pos.x(), s2Pos.y()-s1Pos.y());
        scene->addItem(item);

    }
}

void MainWindow::drawStations(const QList<int> &stations)
{
    for(int i=0;i<stations.size();i++){
        int s=stations[i];
        QString name=subwayGraph->getStationName(s);
        QList<int> lineList=subwayGraph->getStationLinesInfo(s);
        QColor color=getLinesColor(lineList);
        QPointF longiLati=subwayGraph->getStationCoord(s);
        QPointF coord=transferCoord(longiLati);
        QString tip="站名："+name+"\n"
                +"经度："+QString::number(longiLati.x(), 'f',7)
                +"\n"
                +"纬度："+QString::number(longiLati.y(), 'f',7)
                +"\n"
                +"线路："+getLinesName(lineList);
        QGraphicsEllipseItem* item=new QGraphicsEllipseItem;
        item->setRect(-NODE_HALF_WIDTH, -NODE_HALF_WIDTH, NODE_HALF_WIDTH<<1, NODE_HALF_WIDTH<<1);
        item->setPos(coord);
        item->setPen(color);
        item->setCursor(Qt::OpenHandCursor);
        item->setToolTip(tip);

        if(lineList.size()<=1)
        {
            item->setBrush(QColor(QRgb(0xffffff)));
        }
        scene->addItem(item);

        QGraphicsTextItem* textItem=new QGraphicsTextItem;
        textItem->setPlainText(name);
        textItem->setFont(QFont("consolas",4,1));
        textItem->setPos(coord.x(),coord.y()-NODE_HALF_WIDTH*2);
        scene->addItem(textItem);


    }
}

QString MainWindow::getLinesName(const QList<int> &linesList)
{
    QString str;
    str+="\t";
    for(int i=0;i<linesList.size();i++){
        str+="\n";
        str+=subwayGraph->getLineName(linesList[i]);
    }
    return str;
}

QPointF MainWindow::transferCoord(QPointF coord)
{
    QPointF minCoord=subwayGraph->getMinCoord();
    QPointF maxCoord=subwayGraph->getMaxCoord();
    double x = (coord.x()-minCoord.x())/(maxCoord.x()-minCoord.x())*NET_WIDTH+MARGIN;
    double y = (maxCoord.y()-coord.y())/(maxCoord.y()-minCoord.y())*NET_HEIGHT+MARGIN;
    return QPointF(x,y);
}

QColor MainWindow::getLinesColor(const QList<int> &linesList)
{
    QColor color1=QColor(255,255,255);
    QColor color2;
    for (int i=0; i<linesList.size(); ++i)
    {
        color2=subwayGraph->getLineColor(linesList[i]);
        color1.setRed(color1.red()*color2.red()/255);
        color1.setGreen(color1.green()*color2.green()/255);
        color1.setBlue(color1.blue()*color2.blue()/255);
    }
    return color1;
}

void MainWindow::myConnect()
{
    // 标签页切换
    connect(manageLines->ui->tabWidget, &QTabWidget::currentChanged,
            this, &MainWindow::tabWidgetCurrentChanged);

    // 按钮点击
    connect(manageLines->ui->pushButtonAddLine, &QPushButton::clicked,
            this, &MainWindow::addLine);
    connect(manageLines->ui->pushButtonAddStation, &QPushButton::clicked,
            this, &MainWindow::addStation);
    connect(manageLines->ui->pushButtonConnect, &QPushButton::clicked,
            this, &MainWindow::addConnection);
    connect(manageLines->ui->pushButtonAddByText, &QPushButton::clicked,
            this, &MainWindow::addByText);

    // 下拉框切换
    connect(ui->comboBoxStartLine, QOverload<const QString &>::of(&QComboBox::currentIndexChanged),
                this, &MainWindow::transferStartLineChanged);
        connect(ui->comboBoxDstLine, QOverload<const QString &>::of(&QComboBox::currentIndexChanged),
                this, &MainWindow::transferDstLineChanged);

    // 查询按钮
    connect(ui->pushButtonTransfer, &QPushButton::clicked,
            this, &MainWindow::transferQuery);

    // 定时器（新版写法）
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::timerUpdate);
    timer->start(1000);
}

void MainWindow::initStatusBar()
{
    QStatusBar* bar = ui->statusBar;
    statusLabel1 = new QLabel;
    statusLabel1->setMinimumSize(200,15);
    statusLabel1->setFrameShape(QFrame::Box);
    statusLabel1->setFrameShadow(QFrame::Sunken);

    statusLabel2 = new QLabel;
    statusLabel2->setMinimumSize(200,15);
    statusLabel2->setFrameShape(QFrame::Box);
    statusLabel2->setFrameShadow(QFrame::Sunken);

    statusLabel3 = new QLabel;
    statusLabel3->setMinimumSize(200,15);
    statusLabel3->setFrameShape(QFrame::Box);
    statusLabel3->setFrameShadow(QFrame::Sunken);

    bar->addWidget(statusLabel1);
    bar->addWidget(statusLabel2);
    bar->addWidget(statusLabel3);

    statusLabel1->setText(tr("made by 1234567"));
    statusLabel2->setText(tr("0000-00-00 00:00::00 星期 "));
    statusLabel3->setText(tr("欢迎使用地铁换乘指南,详情帮助"));
}
