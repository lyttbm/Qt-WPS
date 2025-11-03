#include "textedit.h"
#include <QFile>
#include <QFileInfo>
#include <QFileDialog>
#include <QTextDocumentWriter>
#include <QMessageBox>
#include <QCloseEvent>

int TextEdit::docNo = 1;//序号从1开始

TextEdit::TextEdit(QWidget* parent):QTextEdit(parent),
    docWindowTitl(""),docFilePath("")
{
    setAttribute(Qt::WA_DeleteOnClose);//设置属性：关闭窗体的时候释放资源
}

TextEdit::~TextEdit()
{

}

void TextEdit::initNewDoc()
{
    docWindowTitl=QString("文档 %1").arg(docNo++);

    //使用windowModified机制，添加[*]占位符
    //当窗口显示的文档有未保存的更改，*号就显示出来
    setWindowTitle(docWindowTitl + "[*]");

    //contentsChanged 当前文档内容发生改变发出该信号
    //document() 返回当前TextEdit内的文档
    connect(document(),&QTextDocument::contentsChanged,this,&TextEdit::setWindowModify);
}

QString TextEdit::getDocFilePath()const
{
    return docFilePath;
}

QString TextEdit::getDocName() const
{
    return QFileInfo(docFilePath).fileName();//获取文档名称
}

QString TextEdit::getDocWindowTitle() const
{
    return docWindowTitl;
}

bool TextEdit::loadDoc(const QString &docName)
{
    if(!docName.isEmpty())//文件名不为空情况下
    {
        QFile file(docName);
        if(!file.exists()) return false;//文件不存在
        if(!file.open(QFile::ReadOnly)) return false;//只读打开失败

        QByteArray text = file.readAll();//读取文件全部内容

        if(Qt::mightBeRichText(text))//判断传入的字符串如果是富文本
        {
            setHtml(text);//富文本显示
        }
        else
        {
            //纯文本：只存储文字内容，不存储文字样式
            setPlainText(text);//纯文本显示
        }
        initOpenDoc(docName);//初始化打开的文档
    }
    return true;
}

bool TextEdit::saveDoc()
{
    if(document()->isModified())//如果文档被修改
    {
        if(!docFilePath.isEmpty())//判断是否为空
        {
            return writeToDoc(docFilePath);//有地址就写入文档
        }
        else
        {
            return saveAsDoc();//为空就让用户写入指定地址
        }
    }
    return false;//如果没有被修改直接返回
}

bool TextEdit::saveAsDoc()
{
    //getSaveFileName返回用户选择的文件名(路径+文件名)，该文件不必存在
    QString docName = QFileDialog::getSaveFileName(this,"另存为","./","HTML文档(*.html);;文本文件(*.txt)");
    if(docName.isEmpty())return false;//如果是空的情况下直接返回false

    return writeToDoc(docName);
}

void TextEdit::closeEvent(QCloseEvent *event)
{
    if(promptSave())
    {
        event->accept();
    }
    else
    {
        event->ignore();
    }
}

void TextEdit::initOpenDoc(const QString& docName)
{
    docFilePath = QFileInfo(docName).canonicalFilePath();//返回文件绝对路径（包含文件名）
    docWindowTitl = getDocName() + " " + QString::number(docNo++);
    setWindowTitle(docWindowTitl + "[*]");

    //contentsChanged 当前文档内容发生改变发出该信号
    //document() 返回当前TextEdit内的文档
    connect(document(),&QTextDocument::contentsChanged,this,&TextEdit::setWindowModify);
}

bool TextEdit::writeToDoc(const QString &docName)
{
    //QTextDocumentWriter用于讲QTextDocument写入其他设备
    QTextDocumentWriter docWriter(docName);

    //使用this->document()获取文档写入docWriter里
    if(docWriter.write(this->document()))//写入成功情况下
    {
        //更新路径
        docFilePath = QFileInfo(docName).canonicalFilePath();//初始化路径
        document()->setModified(false);//设置为文档未修改
        setWindowModified(false);//窗口不显示占位符*号
    }

    return true;
}

bool TextEdit::promptSave()
{
    if(!document()->isModified())
    {
        return true;
    }

    QMessageBox::StandardButton res;
    res=QMessageBox::warning(this,"提示",QString("%1已修改，是否保存？").arg(getDocWindowTitle()),
                             QMessageBox::Yes|QMessageBox::No|QMessageBox::Cancel);

    if(res==QMessageBox::Yes)//yes就是想要保存
    {
        saveDoc();
    }
    else if(res==QMessageBox::No)//不想保存
    {
        return true;
    }
    else if(res==QMessageBox::Cancel)//想忽略
    {
        return false;
    }
}

void TextEdit::setWindowModify()
{
    //isModified()返回文档是否被用户修改
    setWindowModified(document()->isModified());
}
