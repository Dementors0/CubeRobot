/********************************************************************************
** Form generated from reading UI file 'widget.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WIDGET_H
#define UI_WIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Widget
{
public:
    QLabel *label;
    QStackedWidget *stackedWidget;
    QWidget *page;
    QLabel *label_show;
    QLineEdit *lineEdit_output;
    QLabel *label_5;
    QPushButton *pushButton_2;
    QWidget *page_3;
    QWidget *widget_3;
    QVBoxLayout *verticalLayout;
    QLabel *label_2;
    QWidget *widget;
    QGridLayout *gridLayout;
    QSpacerItem *horizontalSpacer;
    QSpacerItem *horizontalSpacer_2;
    QSpacerItem *horizontalSpacer_3;
    QLineEdit *lineEdit_port;
    QLabel *label_3;
    QLabel *label_4;
    QLineEdit *lineEdit_ip;
    QWidget *widget_2;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer_4;
    QPushButton *btn_ip_connect;
    QSpacerItem *horizontalSpacer_6;
    QPushButton *btn_ip_cancel;
    QSpacerItem *horizontalSpacer_5;
    QWidget *page_2;
    QTextEdit *textEdit_quiz;
    QTextEdit *textEdit_reply;
    QPushButton *pushButton_chat;
    QPushButton *pushButton_recording;
    QPushButton *pushButton;
    QPushButton *pushButton_audio;
    QPushButton *pushButton_run;
    QPushButton *pushButton_settings;
    QFrame *line;

    void setupUi(QWidget *Widget)
    {
        if (Widget->objectName().isEmpty())
            Widget->setObjectName("Widget");
        Widget->resize(928, 404);
        QFont font;
        font.setPointSize(19);
        font.setBold(true);
        font.setItalic(true);
        Widget->setFont(font);
        label = new QLabel(Widget);
        label->setObjectName("label");
        label->setGeometry(QRect(30, -10, 381, 91));
        QFont font1;
        font1.setPointSize(18);
        font1.setBold(false);
        font1.setItalic(true);
        label->setFont(font1);
        stackedWidget = new QStackedWidget(Widget);
        stackedWidget->setObjectName("stackedWidget");
        stackedWidget->setGeometry(QRect(320, 40, 521, 351));
        page = new QWidget();
        page->setObjectName("page");
        label_show = new QLabel(page);
        label_show->setObjectName("label_show");
        label_show->setGeometry(QRect(60, 40, 361, 181));
        label_show->setPixmap(QPixmap(QString::fromUtf8(":/res/draw_screenshot_30.09.2024.png")));
        lineEdit_output = new QLineEdit(page);
        lineEdit_output->setObjectName("lineEdit_output");
        lineEdit_output->setGeometry(QRect(60, 280, 361, 21));
        QFont font2;
        font2.setPointSize(10);
        font2.setBold(false);
        font2.setItalic(true);
        lineEdit_output->setFont(font2);
        label_5 = new QLabel(page);
        label_5->setObjectName("label_5");
        label_5->setGeometry(QRect(0, 270, 51, 31));
        QFont font3;
        font3.setPointSize(12);
        font3.setBold(false);
        font3.setItalic(true);
        label_5->setFont(font3);
        pushButton_2 = new QPushButton(page);
        pushButton_2->setObjectName("pushButton_2");
        pushButton_2->setGeometry(QRect(440, 280, 71, 21));
        pushButton_2->setFont(font3);
        stackedWidget->addWidget(page);
        page_3 = new QWidget();
        page_3->setObjectName("page_3");
        widget_3 = new QWidget(page_3);
        widget_3->setObjectName("widget_3");
        widget_3->setGeometry(QRect(10, 10, 431, 311));
        verticalLayout = new QVBoxLayout(widget_3);
        verticalLayout->setObjectName("verticalLayout");
        label_2 = new QLabel(widget_3);
        label_2->setObjectName("label_2");
        QFont font4;
        font4.setPointSize(14);
        font4.setBold(false);
        font4.setItalic(true);
        label_2->setFont(font4);
        label_2->setTextFormat(Qt::AutoText);
        label_2->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(label_2);

        widget = new QWidget(widget_3);
        widget->setObjectName("widget");
        gridLayout = new QGridLayout(widget);
        gridLayout->setObjectName("gridLayout");
        horizontalSpacer = new QSpacerItem(30, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout->addItem(horizontalSpacer, 0, 2, 1, 1);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout->addItem(horizontalSpacer_2, 0, 0, 1, 1);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout->addItem(horizontalSpacer_3, 0, 4, 1, 1);

        lineEdit_port = new QLineEdit(widget);
        lineEdit_port->setObjectName("lineEdit_port");
        QFont font5;
        font5.setPointSize(14);
        font5.setBold(true);
        font5.setItalic(true);
        lineEdit_port->setFont(font5);

        gridLayout->addWidget(lineEdit_port, 1, 3, 1, 1);

        label_3 = new QLabel(widget);
        label_3->setObjectName("label_3");
        label_3->setFont(font3);

        gridLayout->addWidget(label_3, 0, 1, 1, 1);

        label_4 = new QLabel(widget);
        label_4->setObjectName("label_4");
        label_4->setFont(font3);

        gridLayout->addWidget(label_4, 1, 1, 1, 1);

        lineEdit_ip = new QLineEdit(widget);
        lineEdit_ip->setObjectName("lineEdit_ip");

        gridLayout->addWidget(lineEdit_ip, 0, 3, 1, 1);


        verticalLayout->addWidget(widget);

        widget_2 = new QWidget(widget_3);
        widget_2->setObjectName("widget_2");
        horizontalLayout = new QHBoxLayout(widget_2);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_4);

        btn_ip_connect = new QPushButton(widget_2);
        btn_ip_connect->setObjectName("btn_ip_connect");
        QFont font6;
        font6.setPointSize(13);
        font6.setBold(true);
        font6.setItalic(true);
        btn_ip_connect->setFont(font6);

        horizontalLayout->addWidget(btn_ip_connect);

        horizontalSpacer_6 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_6);

        btn_ip_cancel = new QPushButton(widget_2);
        btn_ip_cancel->setObjectName("btn_ip_cancel");
        btn_ip_cancel->setFont(font6);

        horizontalLayout->addWidget(btn_ip_cancel);

        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_5);


        verticalLayout->addWidget(widget_2);

        stackedWidget->addWidget(page_3);
        page_2 = new QWidget();
        page_2->setObjectName("page_2");
        textEdit_quiz = new QTextEdit(page_2);
        textEdit_quiz->setObjectName("textEdit_quiz");
        textEdit_quiz->setGeometry(QRect(110, 20, 351, 41));
        textEdit_quiz->setFont(font2);
        textEdit_reply = new QTextEdit(page_2);
        textEdit_reply->setObjectName("textEdit_reply");
        textEdit_reply->setGeometry(QRect(10, 90, 411, 151));
        textEdit_reply->setFont(font2);
        pushButton_chat = new QPushButton(page_2);
        pushButton_chat->setObjectName("pushButton_chat");
        pushButton_chat->setGeometry(QRect(320, 260, 91, 21));
        pushButton_chat->setFont(font3);
        pushButton_recording = new QPushButton(page_2);
        pushButton_recording->setObjectName("pushButton_recording");
        pushButton_recording->setGeometry(QRect(40, 260, 101, 21));
        pushButton_recording->setFont(font3);
        stackedWidget->addWidget(page_2);
        pushButton = new QPushButton(Widget);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(40, 90, 141, 31));
        QFont font7;
        font7.setPointSize(19);
        font7.setBold(false);
        font7.setItalic(true);
        pushButton->setFont(font7);
        pushButton_audio = new QPushButton(Widget);
        pushButton_audio->setObjectName("pushButton_audio");
        pushButton_audio->setGeometry(QRect(40, 150, 141, 31));
        pushButton_audio->setFont(font7);
        pushButton_run = new QPushButton(Widget);
        pushButton_run->setObjectName("pushButton_run");
        pushButton_run->setGeometry(QRect(40, 220, 141, 31));
        pushButton_run->setFont(font7);
        pushButton_settings = new QPushButton(Widget);
        pushButton_settings->setObjectName("pushButton_settings");
        pushButton_settings->setGeometry(QRect(40, 290, 141, 31));
        pushButton_settings->setFont(font7);
        line = new QFrame(Widget);
        line->setObjectName("line");
        line->setGeometry(QRect(210, 90, 41, 291));
        line->setFrameShape(QFrame::VLine);
        line->setFrameShadow(QFrame::Sunken);
        stackedWidget->raise();
        label->raise();
        pushButton->raise();
        pushButton_audio->raise();
        pushButton_run->raise();
        pushButton_settings->raise();
        line->raise();

        retranslateUi(Widget);

        stackedWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(Widget);
    } // setupUi

    void retranslateUi(QWidget *Widget)
    {
        Widget->setWindowTitle(QCoreApplication::translate("Widget", "Widget", nullptr));
        label->setText(QCoreApplication::translate("Widget", "WELCOME TO CUBE SOLVER V0.63", nullptr));
        label_show->setText(QString());
        label_5->setText(QCoreApplication::translate("Widget", "\350\276\223\345\207\272\357\274\232", nullptr));
        pushButton_2->setText(QCoreApplication::translate("Widget", "\345\274\200\345\247\213", nullptr));
        label_2->setText(QCoreApplication::translate("Widget", "Connect to Cube Solver", nullptr));
        lineEdit_port->setText(QCoreApplication::translate("Widget", "9090", nullptr));
        label_3->setText(QCoreApplication::translate("Widget", "IP Address", nullptr));
        label_4->setText(QCoreApplication::translate("Widget", "           Port", nullptr));
        btn_ip_connect->setText(QCoreApplication::translate("Widget", "connect", nullptr));
        btn_ip_cancel->setText(QCoreApplication::translate("Widget", "cancel", nullptr));
        pushButton_chat->setText(QCoreApplication::translate("Widget", "\345\274\200\345\247\213\350\201\212\345\244\251", nullptr));
        pushButton_recording->setText(QCoreApplication::translate("Widget", "\351\225\277\346\214\211\345\275\225\351\237\263", nullptr));
        pushButton->setText(QCoreApplication::translate("Widget", "Connect", nullptr));
        pushButton_audio->setText(QCoreApplication::translate("Widget", "Audio", nullptr));
        pushButton_run->setText(QCoreApplication::translate("Widget", "Run", nullptr));
        pushButton_settings->setText(QCoreApplication::translate("Widget", "Settings", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Widget: public Ui_Widget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WIDGET_H
