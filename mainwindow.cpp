#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFontDatabase>
#include <QMdiSubWindow>
#include <QFileDialog>
#include <QFileInfo>
#include <QPrinter>
#include <QPrintDialog>
#include <QPrintPreviewDialog>
#include <QColorDialog>
#include <QTextList>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    initMainWindow();
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::initMainWindow()
{
    //设置标题
    this->setWindowTitle("WPS");

    //设置mdiArea为白色
    ui->mdiArea->setBackground(QBrush(Qt::white));

    //初始化字号组合框
    initFontSize();

    //初始化滚动条
    initScrollBar();

    //初始化窗体相关action
    initWindowAction();
    connect(ui->mdiArea,&QMdiArea::subWindowActivated,this,&MainWindow::initWindowAction);//作用是每次焦点变化都会刷新一次如果有组件就启用没有就关闭

    //初始化文本相关action
    initDocAction();

    actionGroup = new QActionGroup(this);
    actionGroup->setExclusive(true);//设置排他，每次只能选一个
    mapper = new QSignalMapper(this);//信号映射器

    connect(ui->menu_W,&QMenu::aboutToShow,this,&MainWindow::addsubWindowAction);//aboutToShow在菜单显示出来发出的
    connect(mapper,SIGNAL(mapped(QWidget*)),this,SLOT(setActiveSubWindow(QWidget*)));
}

void MainWindow::initFontSize()
{
    ui->SizeComeBox->clear();//先清空

    //QFontDatabase提供系统中可用字体的相关信息
    for(int fontsize : QFontDatabase::standardSizes())//standardSizes()返回标准字体大小的列表
    {
        ui->SizeComeBox->addItem(QString::number(fontsize));//字号插入comboBox
    }

    //初始化字号组合框当前显示项
    QFont appFont =QApplication::font();    //返回的是当前应用程序默认字体
    int fontsize =appFont.pointSize();      //获得字体号
    int sizeIndex =ui->SizeComeBox->findText(QString::number(fontsize));//获取对应字号的索引

    ui->SizeComeBox->setCurrentIndex(sizeIndex);//根据索引设置当前字号

}

void MainWindow::initScrollBar()
{
    //设置水平垂直滚动条显示策略为：按需显示
    ui->mdiArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->mdiArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
}

void MainWindow::initWindowAction()
{
    bool hasActWindows = (activateWindow()!=nullptr);//有窗口就为true，空为false
    //有活动窗口的情况下就启用
    ui->saveAction->setEnabled(hasActWindows);//保存
    ui->saveAsAction->setEnabled(hasActWindows);//另存为
    ui->printAction->setEnabled(hasActWindows);//打印
    ui->printViewAction->setEnabled(hasActWindows);//预览

    ui->undoAction->setEnabled(hasActWindows);//撤销
    ui->redoAction->setEnabled(hasActWindows);//重做
    ui->closeAction->setEnabled(hasActWindows);//关闭
    ui->closeAllAction->setEnabled(hasActWindows);//关闭所有
    ui->tileAction->setEnabled(hasActWindows);//平铺
    ui->cascadeAction->setEnabled(hasActWindows);//重叠
    ui->nextAction->setEnabled(hasActWindows);//下一个
    ui->previousAction->setEnabled(hasActWindows);//前一个

}

TextEdit *MainWindow::activateWindow()
{
    // 获取 MDI 区域中当前激活的子窗口外壳（QMdiSubWindow）。
    QMdiSubWindow* window = ui->mdiArea->activeSubWindow();

    // 如果没有活动的子窗口，则直接返回空指针。
    if (!window)
    {
        return nullptr;
    }

    // widget()返回内嵌的部件，并安全地转换为 TextEdit 类型后返回。
    return qobject_cast<TextEdit*>(window->widget());
}

void MainWindow::initDocAction()
{
    ui->cutAction->setEnabled(false);//剪切
    ui->copyAction->setEnabled(false);//复制
    ui->pasteAction->setEnabled(false);//粘贴
    ui->colorAction->setEnabled(false);//颜色
    ui->blodAction->setEnabled(false);//加粗
    ui->italicAction->setEnabled(false);//斜体
    ui->underLineAction->setEnabled(false);//下划线
    ui->leftAlignAction->setEnabled(false);//左对齐
    ui->centerAction->setEnabled(false);//居中对齐
    ui->rightAlignAction->setEnabled(false);//右对齐
    ui->justifyAction->setEnabled(false);//两端对齐
}

QMdiSubWindow *MainWindow::findSubWindow(const QString &docName)
{
    QString filePath = QFileInfo(docName).canonicalFilePath();//返回文件绝对路径（包含文件名）
    for(QMdiSubWindow* sub:ui->mdiArea->subWindowList())//遍历所有文档组件
    {
        TextEdit* edit=qobject_cast<TextEdit*>(sub->widget());//转换成TextEdit*类型
        if(edit->getDocFilePath()==filePath)//如果其中一个和传入的文件路径相等那就返回当前组件
        {
            return sub;
        }
    }
    return nullptr;//没找到
}


void MainWindow::on_newAction_triggered()
{
    TextEdit* edit = new TextEdit;
    ui->mdiArea->addSubWindow(edit);//edit父对象将是QMdiArea的viewport小部件
    connect(edit,&TextEdit::copyAvailable,this,&MainWindow::setActionStatus);//copyAvailable当文本编辑器中选中或者取消选中文本时，会发出信号
    edit->initNewDoc();
    edit->show();
}

void MainWindow::setActionStatus(bool b)
{
    //当文本编辑框被选中时b会变成true，取消选中会变成flase

    ui->cutAction->setEnabled(b);//剪切
    ui->copyAction->setEnabled(b);//复制
    ui->pasteAction->setEnabled(b);//粘贴
    ui->colorAction->setEnabled(b);//颜色
    ui->blodAction->setEnabled(b);//加粗
    ui->italicAction->setEnabled(b);//斜体
    ui->underLineAction->setEnabled(b);//下划线
    ui->leftAlignAction->setEnabled(b);//左对齐
    ui->centerAction->setEnabled(b);//居中对齐
    ui->rightAlignAction->setEnabled(b);//右对齐
    ui->justifyAction->setEnabled(b);//两端对齐
}

void MainWindow::addsubWindowAction()
{
    QList<QAction*> actionList = actionGroup->actions();//获取列表
    if(!actionList.isEmpty())//如果不为空的话
    {
        for(QAction* action:actionList)//然后就迭代器全部释放组内所有action
        {
            delete action;
        }
    }

    QList<QMdiSubWindow *> subWindowList = ui->mdiArea->subWindowList();//获取子窗体列表
    if(!subWindowList.isEmpty())//列表不为空的情况下
    {
        ui->menu_W->addSeparator();//添加分隔符
    }

    for(int i=0;i<subWindowList.count();i++)
    {
        QMdiSubWindow* subWindow = subWindowList[i];//获取对应子窗体
        TextEdit* edit = qobject_cast<TextEdit*>(subWindow->widget());//获取内嵌部件

        QString action_text = QString("%1 %2").arg(i+1).arg(edit->getDocWindowTitle());
        QAction* action = ui->menu_W->addAction(action_text);
        actionGroup->addAction(action);
        action->setCheckable(true);
        if(edit == activateWindow())action->setChecked(true);//对应活动窗体action设置为选定状态

        connect(action,SIGNAL(triggered(bool)),mapper,SLOT(map()));//将action的triggered信号传递给信号映射器mapper，然后由mapper来进行统一转发
        mapper->setMapping(action,subWindow);//添加映射，设置信号发送的对象与要发送的参数
    }
}

void MainWindow::setActiveSubWindow(QWidget *widget)
{
    if(widget) ui->mdiArea->setActiveSubWindow(qobject_cast<QMdiSubWindow*>(widget));
}

void MainWindow::on_openAction_triggered()
{
    //获取用户选择的现有文件
    QString docName = QFileDialog::getOpenFileName(this,"打开文档","./","所有文件(*.*);;文本文件(*.txt)");

    if(!docName.isEmpty())
    {
        QMdiSubWindow* sub = findSubWindow(docName);//遍历文档组件找到和docName相等路径的文档组件或者空
        if(sub)//不为空的情况下表明有子窗体打开对应的文档
        {
            ui->mdiArea->setActiveSubWindow(sub);//设置活动窗体
            return;
        }

        //没有子窗体就新建
        TextEdit* edit = new TextEdit;
        ui->mdiArea->addSubWindow(edit);
        connect(edit,&TextEdit::copyAvailable,this,&MainWindow::setActionStatus);//copyAvailable当文本编辑器中选中或者取消选中文本时，会发出信号

        if(edit->loadDoc(docName))
        {
            statusBar()->showMessage("文件已打开",3000);//显示3秒
            edit->show();
        }
        else
        {
            edit->close();
        }
    }
}

void MainWindow::on_saveAction_triggered()
{
    TextEdit* edit = activateWindow();//获取活动窗口指针
    if(edit)//如果不为空
    {
        if(edit->saveDoc())
        {
            statusBar()->showMessage("文件已保存",3000);//成功就显示
        }

    }
}

void MainWindow::on_saveAsAction_triggered()
{
    TextEdit* edit = activateWindow();//获取活动窗口指针
    if(edit)//如果不为空
    {
        if(edit->saveAsDoc())
        {
            statusBar()->showMessage("文件已保存",3000);//成功就显示
        }
    }
}

void MainWindow::on_printAction_triggered()
{
    TextEdit* edit = activateWindow();//获取活动窗口指针
    if(!edit)
    {
        return;
    }

    QPrinter printer(QPrinter::HighResolution);//QPrinter::HighResolution 将分辨率设置为正在使用打印机的分辨率

    QPrintDialog dialog(&printer,this);//QPrintDialog提供了一个用于指定打印机配置的对话框
    //dialog.setOption(QAbstractPrintDialog::PrintSelection,true);//启用打印选定内容选项
    //printer.setPrintRange(QPrinter::Selection);//设置打印范围，打印选定文本

    if(dialog.exec()==QPrintDialog::Accepted)
    {
        edit->print(&printer);
    }
}

void MainWindow::on_printViewAction_triggered()
{
    TextEdit* edit = activateWindow();//获取活动窗口指针
    if(!edit)
    {
        return;
    }

    QPrinter printer;
    QPrintPreviewDialog perview(&printer,this);//QPrintPreviewDialog用于预览和配置打印机输出的页面布局

    connect(&perview,&QPrintPreviewDialog::paintRequested,this,&MainWindow::paintPreview);//paintRequested需要生成一组预览页面时，就会发出这个信号

    if(perview.exec() == QPrintPreviewDialog::Accepted)
    {
        edit->print(&printer);
    }
}

void MainWindow::paintPreview(QPrinter *printer)
{
    TextEdit* edit = activateWindow();//获取活动窗口指针
    if(edit)
    {
        edit->print(printer);
    }
}

void MainWindow::on_undoAction_triggered()
{
    TextEdit* edit = activateWindow();//获取活动窗口指针
    if(edit)
    {
        edit->undo();
    }
}

void MainWindow::on_redoAction_triggered()
{
    TextEdit* edit = activateWindow();//获取活动窗口指针
    if(edit)
    {
        edit->redo();
    }
}

void MainWindow::on_cutAction_triggered()
{
    TextEdit* edit = activateWindow();//获取活动窗口指针
    if(edit)
    {
        edit->cut();
    }
}

void MainWindow::on_copyAction_triggered()
{
    TextEdit* edit = activateWindow();//获取活动窗口指针
    if(edit)
    {
        edit->copy();
    }
}

void MainWindow::on_pasteAction_triggered()
{
    TextEdit* edit = activateWindow();//获取活动窗口指针
    if(edit)
    {
        edit->paste();
    }
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    ui->mdiArea->closeAllSubWindows();//尝试关闭所有子窗体

    if(ui->mdiArea->currentSubWindow())//如果所有子窗体仍未关闭
    {
        event->ignore();//忽略关闭事件
    }
    else
    {
        event->accept();//没有子窗体未关闭那就直接关闭
    }
}

void MainWindow::on_closeAction_triggered()
{
    ui->mdiArea->closeActiveSubWindow();
}

void MainWindow::on_closeAllAction_triggered()
{
    ui->mdiArea->closeAllSubWindows();
}

void MainWindow::on_tileAction_triggered()
{
    ui->mdiArea->tileSubWindows();
}

void MainWindow::on_cascadeAction_triggered()
{
    ui->mdiArea->cascadeSubWindows();
}

void MainWindow::on_nextAction_triggered()
{
    ui->mdiArea->activateNextSubWindow();//将下一个子窗口设置为活动窗口
}

void MainWindow::on_previousAction_triggered()
{
    ui->mdiArea->activatePreviousSubWindow();//将前一个子窗口设置为活动窗口
}

void MainWindow::on_colorAction_triggered()
{
    TextEdit* edit = activateWindow();//获取活动窗口指针
    if(edit)
    {
        QColor color = QColorDialog::getColor();
        if(!color.isValid()) return;//颜色不合法

        QTextCharFormat format;//为字符提供各式信息
        format.setForeground(color);//设置前景色

        edit->mergeCurrentCharFormat(format);//对选中文本合并字符属性格式
        edit->setCurrentCharFormat(format);//对选中文本设置字符属性格式

        //设置color图标颜色
        QPixmap pixmap(16,16);
        pixmap.fill(color);
        ui->colorAction->setIcon(pixmap);
    }
}

void MainWindow::on_blodAction_triggered()
{
    TextEdit* edit = activateWindow();//获取活动窗口指针
    if(edit)
    {
        bool isChecked = ui->blodAction->isChecked();//判断是否有选中

        QTextCharFormat format;//为字符提供各式信息
        format.setFontWeight(isChecked?QFont::Bold:QFont::Normal);//设置字体粗细

        edit->mergeCurrentCharFormat(format);//对选中文本合并字符属性格式
    }
}

void MainWindow::on_italicAction_triggered()
{
    TextEdit* edit = activateWindow();//获取活动窗口指针
    if(edit)
    {
        QTextCharFormat format;//为字符提供各式信息
        format.setFontItalic(ui->italicAction->isChecked());//设置斜体

        edit->mergeCurrentCharFormat(format);
    }
}

void MainWindow::on_underLineAction_triggered()
{
    TextEdit* edit = activateWindow();//获取活动窗口指针
    if(edit)
    {
        QTextCharFormat format;//为字符提供各式信息
        format.setFontUnderline(ui->underLineAction->isChecked());//设置下划线

        edit->mergeCurrentCharFormat(format);
    }
}

void MainWindow::on_leftAlignAction_triggered()
{
    TextEdit* edit = activateWindow();//获取活动窗口指针
    if(edit)
    {
        edit->setAlignment(Qt::AlignLeft);
    }
}

void MainWindow::on_centerAction_triggered()
{
    TextEdit* edit = activateWindow();//获取活动窗口指针
    if(edit)
    {
        edit->setAlignment(Qt::AlignCenter);
    }
}

void MainWindow::on_rightAlignAction_triggered()
{
    TextEdit* edit = activateWindow();//获取活动窗口指针
    if(edit)
    {
        edit->setAlignment(Qt::AlignRight);
    }
}

void MainWindow::on_justifyAction_triggered()
{
    TextEdit* edit = activateWindow();//获取活动窗口指针
    if(edit)
    {
        edit->setAlignment(Qt::AlignJustify);
    }
}

void MainWindow::on_comboBox_activated(int index)
{
    TextEdit* edit = activateWindow();//获取活动窗口指针
    if(edit)
    {
        if(index==0)
        {
            QTextCursor cursor = edit->textCursor();//获取当前textedit可见游标的副本

            cursor.beginEditBlock();//编辑开始

            QTextList* list = cursor.currentList();//如果当前游标位置在属于列表的块内，则返回当前列表  (把光标选中的段组成一个列表，然后返回列表)
            if(list)
            {
                list->remove(cursor.block());
                QTextBlockFormat blockFormat = cursor.blockFormat();
                blockFormat.setIndent(0);//重置段落缩进
                cursor.setBlockFormat(blockFormat);//设置游标所在块(或者选择内容包含的所有块)的块格式
            }
            cursor.endEditBlock();//编辑结束
            return;
        }

        QTextListFormat::Style style;//用于描述装饰列表符号的枚举
        switch (index)
        {
        case 1:
            style = QTextListFormat::ListDisc;//实心圆
            break;
        case 2:
            style = QTextListFormat::ListCircle;//空心圆
            break;
        case 3:
            style = QTextListFormat::ListSquare;//实心方块
            break;
        case 4:
            style = QTextListFormat::ListDecimal;//升序排列的十进制值
            break;
        case 5:
            style = QTextListFormat::ListLowerAlpha;//小写字母
            break;
        case 6:
            style = QTextListFormat::ListUpperAlpha;//大写字母
            break;
        case 7:
            style = QTextListFormat::ListLowerRoman;//小写罗马字母
            break;
        case 8:
            style = QTextListFormat::ListUpperRoman;//大写罗马字母
            break;
        default:
            style = QTextListFormat::ListStyleUndefined;
            break;
        }

        QTextCursor cursor = edit->textCursor();//获取当前textedit可见游标的副本

        //指示文档上的编辑操作块的开始，从撤销重做的角度来看,这些操作块应该为单个操作
        cursor.beginEditBlock();

        QTextBlockFormat blockFormat = cursor.blockFormat();//返回游标所在块的块格式
        QTextListFormat listFormat;//为列表提供格式信息

        //QTextList包含一系列文本块
        QTextList* list = cursor.currentList();//如果当前游标位置在属于列表的块内，则返回当前列表  (把光标选中的段组成一个列表，然后返回列表)
        if(list)//检查列表是否已经被管理
        {


            // 如果当前块已经在列表中，我们需要先将其还原为普通文本块，再应用新格式。

            // 保存当前列表的格式（如缩进、编号前缀等），以便创建新列表时可以部分继承。
            listFormat = list->format();

            // 将当前光标所在的文本块从其所属的列表中移除。
            // 移除后，该文本块不再是列表项，但可能还保留着列表的缩进格式。
            list->remove(cursor.block());

            // 手动重置该文本块的缩进为0，使其在视觉上完全变回一个标准的、无缩进的段落。
            blockFormat.setIndent(0);

            // 将这个无缩进的块格式应用到当前光标所在的文本块上。
            cursor.setBlockFormat(blockFormat);
        }

        listFormat.setStyle(style);//设置列表标号风格
        cursor.createList(listFormat);//通过传入的列表格式创建一个新列表

        cursor.endEditBlock();//编辑结束
    }
}

void MainWindow::on_fontComboBox_activated(const QString &arg1)
{
    TextEdit* edit = activateWindow();//获取活动窗口指针
    if(edit)
    {
        QTextCharFormat format;
        format.setFontFamily(arg1);

        edit->mergeCurrentCharFormat(format);//对选中文本合并字符属性格式
    }
}

void MainWindow::on_SizeComeBox_activated(const QString &arg1)
{
    TextEdit* edit = activateWindow();//获取活动窗口指针
    if(edit)
    {
        QTextCharFormat format;
        format.setFontPointSize(arg1.toInt());

        edit->mergeCurrentCharFormat(format);//对选中文本合并字符属性格式
    }
}
