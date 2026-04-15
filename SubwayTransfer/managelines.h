#ifndef MANAGELINES_H
#define MANAGELINES_H

#include "mainwindow.h"

#include <QDialog>
#include <QListWidget>
class MainWindow;

namespace Ui {
class ManageLines;
}

class ManageLines : public QDialog
{
    Q_OBJECT

public:
    explicit ManageLines(QWidget *parent = nullptr);
    ~ManageLines();

    //设置所有部件可见
    void setAllVisible();
    //设置添加线路部件可见
    void setAddLineVisible();
    //设置添加站点部件可见
    void setAddStationVisible();
    //设置添加连接部件可见
    void setAddConnectionVisible();
    //设置文本添加部件可见
    void setAddByTextVisible();
    //更新线路列表信息
    void updateLinesListWidget();
    //更新选择部件
    void updateComboBox();




private slots:
    void on_lineEditLineName_textChanged(const QString &arg1);

    void on_pushButtonChooseColor_clicked();

    void on_lineEditStationName_textChanged(const QString &arg1);

    void on_doubleSpinBoxLatitude_valueChanged(double arg1);

    void on_doubleSpinBoxLongitude_valueChanged(double arg1);

    void on_listWidget_itemClicked(QListWidgetItem *item);
protected:
    Ui::ManageLines *ui;

    QVector<QWidget*> tabWidgetsVector;
    QVector<QIcon> tabIconVector;
    QVector<QString> tabTextVector;
    QString lineName;
    QColor lineColor;
    QString stationName;
    double longitude;
    double latitude;
    QList<QString> linesNameList;
    QList<QString> stationsNameList;
    QList<QString> linesSelected;

    friend class MainWindow;
};

#endif // MANAGELINES_H
