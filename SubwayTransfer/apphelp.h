#ifndef APPHELP_H
#define APPHELP_H

#include <QWidget>
#include <QListWidgetItem>

namespace Ui {
class AppHelp;
}

class AppHelp : public QWidget
{
    Q_OBJECT

public:
    explicit AppHelp(QWidget *parent = nullptr);
    ~AppHelp();
private slots:
    // 列表项点击槽函数
    void on_listWidget_itemClicked(QListWidgetItem *item);

private:
    Ui::AppHelp *ui;
};

#endif // APPHELP_H
