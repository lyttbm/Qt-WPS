#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <textedit.h>
#include <QMdiSubWindow>
#include <QPrinter>
#include <QCloseEvent>
#include <QActionGroup>
#include <QSignalMapper>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:

    void setActionStatus(bool b);//设置文本相关状态action

    void paintPreview(QPrinter* printer);//获取活动窗口指针

    void addsubWindowAction();//添加子窗体对应action

    void setActiveSubWindow(QWidget* widget);//设置活动窗体

    void on_newAction_triggered();//新建文本

    void on_openAction_triggered();//打开文件

    void on_saveAction_triggered();//保存

    void on_saveAsAction_triggered();//另存为

    void on_printAction_triggered();//打印

    void on_printViewAction_triggered();//打印预览

    void on_undoAction_triggered();//撤销

    void on_redoAction_triggered();//重做

    void on_cutAction_triggered();//剪切

    void on_copyAction_triggered();//复制

    void on_pasteAction_triggered();//粘贴

    void on_closeAction_triggered();//关闭

    void on_closeAllAction_triggered();//关闭所有

    void on_tileAction_triggered();//平铺

    void on_cascadeAction_triggered();//层叠

    void on_nextAction_triggered();//下一个

    void on_previousAction_triggered();//前一个

    void on_colorAction_triggered();//颜色

    void on_blodAction_triggered();//加粗

    void on_italicAction_triggered();//倾斜

    void on_underLineAction_triggered();//下划线

    void on_leftAlignAction_triggered();//左对齐

    void on_centerAction_triggered();//居中对齐

    void on_rightAlignAction_triggered();//右对齐

    void on_justifyAction_triggered();//两端对齐

    void on_comboBox_activated(int index);//符号

    void on_fontComboBox_activated(const QString &arg1);

    void on_SizeComeBox_activated(const QString &arg1);

protected:
    void closeEvent(QCloseEvent *event) override;//关闭事件

private:
    void initMainWindow();//初始化
    void initFontSize();//初始化字号组合框
    void initScrollBar();//初始化滚动条
    void initWindowAction();//初始化窗体相关action
    TextEdit* activateWindow();//返回活动窗体
    void initDocAction();//初始化文本相关的action
    QMdiSubWindow* findSubWindow(const QString& docName);//查找子窗体

private:
    Ui::MainWindow *ui;
    QActionGroup* actionGroup;//子窗体对应action
    QSignalMapper* mapper;//信号映射器
};
#endif // MAINWINDOW_H
