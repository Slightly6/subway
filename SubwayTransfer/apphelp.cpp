#include "apphelp.h"
#include "ui_apphelp.h"
#include <QFile>
#include <QIcon>
#include <QDesktopWidget>

AppHelp::AppHelp(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::AppHelp)
{
    ui->setupUi(this);

    setWindowTitle(tr("使用帮助"));
    setWindowIcon(QIcon("D:/Subway/SubwayTransfer/icon/help.png"));

    QDesktopWidget *desktop = QApplication::desktop();
    int screenWidth = desktop->width();
    int screenHeight = desktop->height();
    int x = (screenWidth - width()) / 2;
    int y = (screenHeight - height()) / 2;
    move(x, y);

    // 3. 绑定列表点击信号（UI自动生成，这里写了也不冲突）
    connect(ui->listWidget, &QListWidget::itemClicked,
            this, &AppHelp::on_listWidget_itemClicked);

    // 4. 初始化显示第一个页面（网络图）
    on_listWidget_itemClicked(ui->listWidget->item(0));
}

AppHelp::~AppHelp()
{
    delete ui;
}

void AppHelp::on_listWidget_itemClicked(QListWidgetItem *item)
{
    QString htmlPath;

    // 根据点击的项，匹配对应的HTML文件
    if (item->text() == tr("网络图")) {
        htmlPath = ":/html/helpWatch.html";
    } else if (item->text() == tr("换乘指南")) {
        htmlPath = ":/html/helpTransfer.html";
    } else if (item->text() == tr("添加线路")) {
        htmlPath = ":/html/helpAddLine.html";
    } else if (item->text() == tr("添加站点")) {
        htmlPath = ":/html/helpAddStation.html";
    } else if (item->text() == tr("添加连接")) {
        htmlPath = ":/html/helpAddConnection.html";
    } else if (item->text() == tr("文本添加")) {
        htmlPath = ":/html/helpAddByText.html";
    }

    QFile file(htmlPath);
    if (file.open(QIODevice::ReadOnly)) {
        QByteArray htmlContent = file.readAll();
        ui->textBrowser->setHtml(QString::fromUtf8(htmlContent));
        file.close();
    } else {
        ui->textBrowser->setText(tr("加载帮助文件失败：") + file.errorString());
    }
}
