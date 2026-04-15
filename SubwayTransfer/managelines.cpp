#include "managelines.h"
#include "ui_managelines.h"

#include <QColorDialog>
#include <QFile>
#include <QTextStream>

ManageLines::ManageLines(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ManageLines)
{
    ui->setupUi(this);
    tabWidgetsVector.push_back(ui->tabAddLine);
    tabWidgetsVector.push_back(ui->tabAddStation);
    tabWidgetsVector.push_back(ui->tabAddConnection);
    tabWidgetsVector.push_back(ui->tabAddByText);

    tabIconVector.push_back(QIcon(QPixmap(":/icon/subway-entity.png")));
    tabIconVector.push_back(QIcon(QPixmap(":/icon/icon_station.png")));
    tabIconVector.push_back(QIcon(QPixmap(":/icon/rConnect.png")));
    tabIconVector.push_back(QIcon(QPixmap(":/icon/text_.png")));

    tabTextVector.push_back("线路(&L)");
    tabTextVector.push_back("站点(&S)");
    tabTextVector.push_back("连接(&C)");
    tabTextVector.push_back("文本方式(&T)");

    QString demoText = tr("警告：请正确填写信息！\n");
    demoText += tr("填写错误可能导致程序异常！\n");
    demoText += tr("----------------------------------------\n");

    QFile file(":/data/demo.txt");
    if(!file.open(QIODevice::ReadOnly)){
        demoText=file.errorString();
    }
    else
    {
        QTextStream in(&file);
        while(!in.atEnd())
        {
            QString str=in.readLine();
            demoText+="\n";
            demoText+=str;
        }
        file.close();
        ui->textEdit->setPlaceholderText(demoText);
    }
}

ManageLines::~ManageLines()
{
    delete ui;
}

void ManageLines::setAllVisible()
{
    ui->tabWidget->clear();
    ui->tabWidget->addTab(tabWidgetsVector[0],tabIconVector[0],tabTextVector[0]);
    ui->tabWidget->addTab(tabWidgetsVector[1],tabIconVector[1],tabTextVector[1]);
    ui->tabWidget->addTab(tabWidgetsVector[2],tabIconVector[2],tabTextVector[2]);
    ui->tabWidget->addTab(tabWidgetsVector[3],tabIconVector[3],tabTextVector[3]);

}

void ManageLines::setAddLineVisible()
{
    ui->tabWidget->clear();
    ui->tabWidget->addTab(tabWidgetsVector[0],tabIconVector[0],tabTextVector[0]);
}

void ManageLines::setAddStationVisible()
{
    ui->tabWidget->clear();
    ui->tabWidget->addTab(tabWidgetsVector[1],tabIconVector[1],tabTextVector[1]);
}

void ManageLines::setAddConnectionVisible()
{
    ui->tabWidget->clear();
    ui->tabWidget->addTab(tabWidgetsVector[2],tabIconVector[2],tabTextVector[2]);
}

void ManageLines::setAddByTextVisible()
{
    ui->tabWidget->clear();
    ui->tabWidget->addTab(tabWidgetsVector[3],tabIconVector[3],tabTextVector[3]);
}

void ManageLines::updateLinesListWidget()
{
    QListWidget* listwidget=ui->listWidget;
    for(int i=0;i<linesNameList.size();i++){
        QListWidgetItem* item=listwidget->takeItem(i);
        delete item;
    }
    listwidget->clear();
    linesSelected.clear();
    ui->textBrowserLinesSelected->clear();
    for(int i=0;i<linesNameList.size();i++){
        QListWidgetItem* item=new QListWidgetItem(linesNameList[i]);
        item->setFlags(item->flags()|Qt::ItemIsUserCheckable);
        item->setCheckState(Qt::Unchecked);
        listwidget->addItem(item);
    }
}

void ManageLines::updateComboBox()
{
    ui->comboBoxConnectLine->clear();
    ui->comboBoxConnectStation1->clear();
    ui->comboBoxConnectStation2->clear();
    for(auto &a:stationsNameList){
        ui->comboBoxConnectStation1->addItem(a);
        ui->comboBoxConnectStation2->addItem(a);
    }
    for(auto &b:linesNameList){
        ui->comboBoxConnectLine->addItem(b);
    }
}

void ManageLines::on_lineEditLineName_textChanged(const QString &arg1)
{
    lineName=arg1;
    ui->textBrowserAddLine->setText(tr("线路：")
                                    +lineName+"\n"
                                    +tr("颜色：")
                                    +QString::number(lineColor.rgb()-0xff000000,16));
}

void ManageLines::on_pushButtonChooseColor_clicked()
{
    QColorDialog colordialog;
    colordialog.setOption(QColorDialog::ShowAlphaChannel);
    colordialog.exec();
    lineColor=colordialog.currentColor();
    ui->textBrowserAddLine->setText(tr("线路：")
                                    +lineName+"\n"
                                    +tr("颜色：")+"\n"
                                    +QString::number(lineColor.rgb()-0xff000000,16));
}
void ManageLines::on_lineEditStationName_textChanged(const QString &arg1)
{
    stationName=arg1;
    ui->textBrowserAddStaiton->setText(tr("站名：")
                                       +stationName+"\n"
                                       +tr("经度：")+"\n"
                                       +QString::number(longitude,'f',7)
                                       +tr("纬度：")+"\n"
                                       +QString::number(latitude,'f',7));
}

void ManageLines::on_doubleSpinBoxLatitude_valueChanged(double arg1)
{
    latitude=arg1;
    ui->textBrowserAddStaiton->setText(tr("站名：")
                                       +stationName+"\n"
                                       +tr("经度：")+"\n"
                                       +QString::number(longitude,'f',7)
                                       +tr("纬度：")+"\n"
                                       +QString::number(latitude,'f',7));
}


void ManageLines::on_doubleSpinBoxLongitude_valueChanged(double arg1)
{
    longitude=arg1;
    ui->textBrowserAddStaiton->setText(tr("站名：")
                                       +stationName+"\n"
                                       +tr("经度：")+"\n"
                                       +QString::number(longitude,'f',7)
                                       +tr("纬度：")+"\n"
                                       +QString::number(latitude,'f',7));
}

void ManageLines::on_listWidget_itemClicked(QListWidgetItem *item)
{
    QString str;
    linesSelected.clear();
    for(int i=0;i<ui->listWidget->count();i++){
        QListWidgetItem* item=ui->listWidget->item(i);
        if(item->checkState()==Qt::Checked){
            linesSelected.append(item->text());
            str+=item->text();
            str+="\n";
        }
    }
    ui->textBrowserLinesSelected->setText(str);
}

