#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QAudioFormat>
#include <QTextToSpeech>//语音播放
#include <QDebug>
#include <QPushButton>
#include <QFile>
#include <QAudioSource>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonParseError>
#include <QJsonObject>
#include <QJsonArray>
#include <QObject>
#include <QWebSocket>
#include <QMessageBox>
#include <QTcpSocket>
#include <QUdpSocket>


QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();
    void startrecording();
    void processaudio();
    void accessTokenResult(QNetworkReply*);
    void get_accesstoken();
    void recognizeResult(QNetworkReply*);
    void getreply();
    void processreply(QNetworkReply*);
    void send_color_control_msg();
    void onConnected();
    void closed();
    void send_topic_msgs();
    void socket_Read_Data();

public slots:
    void picture_show();

private slots:
    void on_pushButton_clicked();

    void on_pushButton_audio_clicked();

    void on_pushButton_run_clicked();

    void on_pushButton_recording_pressed();

    void on_pushButton_recording_released();

    void on_pushButton_chat_clicked();

    void on_btn_ip_connect_clicked();

    void on_pushButton_2_clicked();

private:
    Ui::Widget *ui;
    //QAudio *audio;

    QTextToSpeech my_speaker;
    QString outputFile;
    QString result;
    QString prompt;
    QString accessToken;
    QString content;
    QFile audioFile;
    QFile File;
    QAudioSource *audioSource;
    QByteArray audiodata;
    QByteArray replydata;
    QNetworkAccessManager *get_accessToken;
    QNetworkAccessManager *to_recognize;
    QNetworkAccessManager manager;
    bool isConnected =false;
    QWebSocket *socket;
    int switchs;
    QTcpSocket *tcpsocket;
    QUdpSocket udpsocket;

};
#endif // WIDGET_H
