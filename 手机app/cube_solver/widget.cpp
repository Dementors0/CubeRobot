#include "widget.h"
#include "ui_widget.h"
//下面填写你百度智能云的AK和SK，百度智能云官网上有很详细的教学文档
//不需要充值百度智能云，官方会赠送你5万次免费使用次数，根本用不完
const QString API_Key = "93mxJHsXShs05dqDDMpMl26U";
const QString Secret_Key = "T0YVrYkw9lW9bRCZZc8Sj0a2smmT0bCz";
Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentIndex(0);
    QPixmap image(":/res/draw_screenshot_30.09.2024.png");
    ui->label_show->setScaledContents(true);
    ui->label_show->setPixmap(image);
    ui->lineEdit_output->setReadOnly(true);
    //this->setFixedSize(320,240);
    setWindowTitle("魔方智能复原竞速机器人");
    ui->pushButton_recording->setText("按下录音");
    ui->textEdit_reply->setReadOnly(true);
    /********建立WEB_SOCKET通信*********/
    socket = new QWebSocket();
    connect(socket, &QWebSocket::connected, [=](){ onConnected(); });
    connect(socket, &QWebSocket::disconnected, [=](){ closed(); });
    /********建立TCP通信********/
    tcpsocket = new QTcpSocket(this);
    connect(tcpsocket, &QTcpSocket::readyRead, this, &Widget::socket_Read_Data);//读取数据
    //connect(tcpsocket, &QTcpSocket::disconnected, this, &Widget::socket_Disconnected);//断开连接
    /********建立UDP通信********/
    connect(&udpsocket,SIGNAL(readyRead()),this,SLOT(picture_show()));
}

Widget::~Widget()
{
    //关闭ui界面
    delete ui;
    //关闭WebSocket通信和TCP通信的Socket
    socket->close();
    tcpsocket->disconnectFromHost();
}

/*********和ros通信*********/
// 接收ros用UDP发送的魔方展开图并显示于label_show
void Widget::picture_show()
{
    //电脑上调试时可以用qDebug在控制台输出，手机上调试时可以在textEdit_reply上添加文本看函数是否执行
    //qDebug()<<"666666666";
    //ui->textEdit_reply->append("99999999999999");
    // 获取待接收数据报的大小
    quint64 size = udpsocket.pendingDatagramSize();
    // 创建一个QByteArray来存储接收到的数据
    QByteArray buff;
    buff.resize(size);

    // 声明QHostAddress和quint16来存储发送者的地址和端口
    QHostAddress addr;
    quint16 port;

    // 从receiver1套接字接收数据报
    udpsocket.readDatagram(buff.data(), buff.size(), &addr, &port);
    // 检查接收到的数据大小
    if (buff.size() == 0) {
        qDebug()<< "Received empty datagram" ;
        return;
    }
    // 尝试将QByteArray转换为QImage
    QImage image;
    if (buff.size() > 0) {
        image.loadFromData(buff);
    }
    // 检查是否成功读取图像
    if (image.isNull()) {
        qDebug()<< "Failed to decode image data" ;
        return;
    }

    ui->label_show->setScaledContents(true);
    ui->label_show->setPixmap(QPixmap::fromImage(image));
}
//接收ros用TCP发送的复原步骤并显示于lineEdit_output
void Widget::socket_Read_Data()
{
    QByteArray buffer;
    buffer = tcpsocket->readAll();//读取缓冲区数据
    qDebug()<<buffer;
    ui->lineEdit_output->setText(buffer);

}
//向rosbridge发送包含switch_serial话题的json数据
void Widget::send_topic_msgs()
{
    QJsonObject json;
    QJsonObject msgjson;
    json["op"] = "publish";
    json["topic"] = "/switch_serial";
    msgjson["serial"]= 1;
    json["msg"] = msgjson;
    QJsonDocument doc(json);
    QByteArray docByteArray = doc.toJson(QJsonDocument::Compact);
    QString strJson = QLatin1String(docByteArray);
    socket->sendTextMessage(strJson);
};
//向rosbridge发送包含switch_color话题的json数据
void Widget::send_color_control_msg()
{
    QJsonObject json;
    QJsonObject msgjson;
    json["op"] = "publish";
    json["topic"] = "/switch_color";
    msgjson["serial"]= 1;
    json["msg"] = msgjson;
    QJsonDocument doc(json);
    QByteArray docByteArray = doc.toJson(QJsonDocument::Compact);
    QString strJson = QLatin1String(docByteArray);
    socket->sendTextMessage(strJson);
}

/*********语音识别功能**********/
//开始录音并存入recording.pcm
void Widget::startrecording()
{
    QAudioFormat format;
    format.setSampleRate(8000); // 设置采样率
    format.setChannelCount(1);   // 设置声道数
    format.setSampleFormat(QAudioFormat::Int16); // 设置采样格式
    format.setChannelConfig(QAudioFormat::ChannelConfigStereo);

    audioSource = new QAudioSource(format, this);
    audioFile.setFileName("recording.pcm");
    if (!audioFile.open(QIODevice::WriteOnly)) {
        qWarning() << "Could not open file for writing";
    }
    audioSource->start(&audioFile);
    //ui->textEdit_reply->append("录音正常");
}
//停止录音并读取录音文件数据
void Widget::processaudio()
{
    audioSource->stop();
    audioFile.close();

    QFile file("recording.pcm");
    if (!file.open(QIODeviceBase::ReadOnly)) {
        qWarning() << "Could not open file for writing";
        return ;
    }
    audiodata = file.readAll();
    file.close();
    ui->textEdit_reply->append("【录音正常】");
    if (accessToken.isEmpty())
    {
        qDebug() << "accessToken is empty trying to get one";
        //ui->textEdit_reply->append("accessToken is empty trying to get one");
        get_accesstoken();
    }
    else
        getreply();
}
//获取百度智能云的accesstoken
void Widget::get_accesstoken()
{
    QNetworkRequest request;
    request.setRawHeader("Content-Type", "audio/pcm;rate=16000");

    QUrl url("https://aip.baidubce.com/oauth/2.0/token?grant_type=client_credentials&client_id=" + API_Key + "&client_secret=" + Secret_Key);
    request.setUrl(url);
    QByteArray data;
    get_accessToken = new QNetworkAccessManager(this);
    connect(get_accessToken, &QNetworkAccessManager::finished, this, &Widget::accessTokenResult);
    //connect(get_accessToken, &QNetworkAccessManager::finished, this, &Widget::getreply);
    get_accessToken->post(request, data);
    //ui->textEdit_reply->append("NetworkRequest正常");
}
//用获取的accesstoken连接百度语音大模型
void Widget::accessTokenResult(QNetworkReply* pReply)
{

    //ui->textEdit_reply->append("NetworkAccessManager::finished");

    //ui->textEdit_reply->append("99999999999999");
    if(pReply->error() == QNetworkReply::NoError)
    {
        QByteArray ba = pReply->readAll();
        //ui->textEdit_reply->append(ba);
        //qDebug()<<QString(ba);
        //获取内容
        QJsonParseError jsonErr;
        QJsonDocument jsonDoc = QJsonDocument::fromJson(ba, &jsonErr);
        if (jsonDoc.isObject())
        {
            QJsonObject jsonObj = jsonDoc.object();
            accessToken = jsonObj.take("access_token").toString();
            qDebug()<<"access_token:" + accessToken;

            ui->textEdit_reply->append("【百度语音大模型已连接成功】");
            getreply();
        }
    }
    else{
        ui->textEdit_reply->append("ERROR：百度语音大模型连接失败");
        QByteArray ba = pReply->readAll();
        //ui->textEdit_reply->append("66666666666666");
        ui->textEdit_reply->append(ba);
        //ui->textEdit_reply->append("66666666666666");
    }
}
//向百度语音大模型发送录音数据
void Widget::getreply()
{
    ui->textEdit_reply->append("succeed to get reply");

    if (audiodata.isEmpty())
    {
        qDebug() << "audiodata empty";
        ui->textEdit_reply->append("audiodata empty");
        return;
    }
    if (accessToken.isEmpty())
    {
        qDebug() << "accessToken empty";
        ui->textEdit_reply->append("accessToken empty");
        return;
    }
    QUrl url1;
    url1.setUrl("http://vop.baidu.com/server_api?dev_pid=1537&cuid=trice-ASUS-TUF-Gaming-A15-FA506QM-FA506QM&token=" + accessToken);

    QNetworkRequest request;
    request.setUrl(url1);
    request.setHeader(QNetworkRequest::ContentTypeHeader,QVariant("Content-Type: audio/pcm;rate=16000"));
    to_recognize = new QNetworkAccessManager(this);
    connect(to_recognize, &QNetworkAccessManager::finished, this, &Widget::recognizeResult);
    to_recognize->post(request, audiodata);
}
//将百度语音大模型返回的语音识别结果存入result，并显示于textEdit_quiz
void Widget::recognizeResult(QNetworkReply* reply)
{
    if(reply != nullptr && reply->error() == QNetworkReply::NoError)
    {
        replydata = reply->readAll();
        //获取内容
        QJsonParseError jsonErr;
        QJsonDocument jsonDoc = QJsonDocument::fromJson(replydata, &jsonErr);
        if (jsonDoc.isObject())
        {
            QJsonObject jsonObj = jsonDoc.object();
            QJsonArray jsonArray = jsonObj["result"].toArray();
            if (!jsonArray.isEmpty() && jsonArray.size() > 0)
            {
                result = jsonArray.at(0).toString();
                qDebug() << result;
            }
        }
        ui->textEdit_quiz->append(result);
    }
    else
    {
        qDebug() << "请求失败";
    }
}

/*********语音控制功能*********/
//将语音识别后的数据发送给零一万物大模型
void Widget::on_pushButton_chat_clicked()
{
    prompt = "你是我的魔方复原机器人cube_solver的语音助手，请你根据我输入的内容作出回应。"
             "如果我输入的内容中有关于要复原魔方的指令，请你以字符串的形式输出：Restore。"
             "例如如果我输入的内容是:你好，请帮我把这个魔方复原了；或是：给我把这个魔方复原了；或者是：给小爷我把这个魔方复原了。你要以字符串的形式输出：Restore。"
             "如果我输入的内容有关学习魔方复原的指令，请你正常输出。"
             "例如我输入的内容是：我们应该如何学习复原魔方，你要正常输出。"
             "其余问题你都要正常输出。"
             "我输入的内容是："   + result
        ;
    //qDebug()<<prompt;
    QUrl url("https://api.lingyiwanwu.com/v1/chat/completions");
    QNetworkRequest request;

    // 设置请求头
    request.setUrl(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, QVariant("application/json"));
    request.setRawHeader("Authorization", "Bearer 5e38b29f5ffe48ffacb207bc94ff93b0");

    QJsonObject object;
    object.insert("model","yi-large");
    ui->textEdit_reply->append("【正在连接yi-large大模型】");
    QJsonArray messages;
    QJsonObject object1;
    object1.insert("role","user");
    object1.insert("content",prompt);
    messages.append(object1);
    object.insert("messages",messages);

    QByteArray data = QJsonDocument(object).toJson(QJsonDocument::Compact);
    qDebug()<< "user  info " << object;
    // 发起POST请求
    QNetworkReply *reply = manager.post(request, data);
    //qDebug()<<"66666666666666";
    QObject::connect(reply, &QNetworkReply::finished, this,[this,reply]() {
        this->processreply(reply);
    });


}
//将零一万物大模型返回的数据显示于textEdit_reply，并处理复原指令
void Widget::processreply(QNetworkReply* reply)
{
    //语音识别的数据包含要复原魔方的语义时大模型会返回Restore
    //当检测到返回的数据是Restore时便执行send_topic_msgs函数，向ros发送复原指令
    ui->textEdit_reply->append("【连接yi-large成功】");
    if (reply->error() == QNetworkReply::NoError)
    {
        QString response = reply->readAll();
        qDebug() << "Response:" << response;
        //将字符串解析成QJsonDocument对象
        // QJsonParseError类用于在JSON解析期间报告错误。
        QJsonParseError jsonError;
        // 将json解析为UTF-8编码的json文档，并从中创建一个QJsonDocument。
        // 如果解析成功，返回QJsonDocument对象，否则返回null
        QJsonDocument doc = QJsonDocument::fromJson(response.toUtf8(), &jsonError);
        // 判断是否解析失败
        if (jsonError.error != QJsonParseError::NoError && !doc.isNull()) {
            qDebug() << "Json格式错误！" << jsonError.error;
            return;
        }
        //获取根 { }
        QJsonObject rootObj = doc.object();
        // 根据键获取值
        QJsonValue choicesValue = rootObj.value("choices");
        //qDebug() <<"6666666666666666666";
        QJsonArray choicesArray = choicesValue.toArray();
        QJsonObject firstChoice = choicesArray.first().toObject();
        QJsonObject messageObject = firstChoice.value("message").toObject();
        content = messageObject.value("content").toString();
        qDebug()<<content;
        if (content=="Restore")
        {
            ui->textEdit_reply->append("好的，这就为您复原魔方");
            QTextToSpeech *tts = new QTextToSpeech(this);
            tts->setLocale(QLocale::Chinese);//设置语言环境
            tts->setRate(0.0);//设置语速-1.0到1.0
            tts->setPitch(1.0);//设置音高-1.0到1.0
            tts->setVolume(1.0);//设置音量0.0-1.0
            if(tts->state()==QTextToSpeech::Ready)
            {
                tts->say("好的，这就为您复原魔方");
            }
            send_topic_msgs();
        }
        else
        {
            ui->textEdit_reply->append(content);
            QTextToSpeech *tts = new QTextToSpeech(this);
            tts->setLocale(QLocale::Chinese);//设置语言环境
            tts->setRate(0.0);//设置语速-1.0到1.0
            tts->setPitch(1.0);//设置音高-1.0到1.0
            tts->setVolume(1.0);//设置音量0.0-1.0
            if(tts->state()==QTextToSpeech::Ready)
            {
                tts->say(content);
            }
        }

    }
    else {qDebug() << "Error:" << reply->errorString();}
    reply->deleteLater();
}

/*********TCP、UDP、WebSocket通信**********/
void Widget::on_btn_ip_connect_clicked()
{
    if(ui->lineEdit_ip->text().isEmpty() || ui->lineEdit_port->text().isEmpty())
    {
        QMessageBox::warning(this, tr("Missing inputs"),
                             tr("IP address and port information are needed."),
                             QMessageBox::Ok);
    }
    else
    {

        if(ui->btn_ip_connect->text().toStdString() == "Disconnect")
        {
            socket->abort();
            tcpsocket->abort();
            udpsocket.abort();
            ui->btn_ip_connect->setText("Connect");
        }
        else
        {
            QString URL;
            URL = "ws://"+QString(ui->lineEdit_ip->text())+":"+QString(ui->lineEdit_port->text());
            qDebug() << URL;
            socket->open((QUrl(URL)));
            tcpsocket->connectToHost(QHostAddress(ui->lineEdit_ip->text()), 2000);
            udpsocket.bind(QHostAddress::Any,3000);
            if(socket->state() == QAbstractSocket::ConnectedState || socket->state() == QAbstractSocket::ConnectingState)
            {
                ui->btn_ip_connect->setText("Disconnect");
                ui->stackedWidget->setCurrentIndex(0);
            }
        }
    }
}

/*********ui界面和按钮操作*********/
void Widget::onConnected()
{
    qDebug() << socket->state();

    isConnected = true;
    ui->btn_ip_connect->setText("Disconnect");
};
void Widget::closed()
{
    qDebug() << socket->state();

    isConnected = false;
    ui->btn_ip_connect->setText("Connect");
};
void Widget::on_pushButton_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
}
void Widget::on_pushButton_audio_clicked()
{
    ui->stackedWidget->setCurrentIndex(2);
}
void Widget::on_pushButton_run_clicked()
{
    switchs = 1;
    ui->stackedWidget->setCurrentIndex(0);
    send_topic_msgs();
}
void Widget::on_pushButton_recording_pressed()
{
    ui->pushButton_recording->setText("松开识别");
    /* 开始录音 */
    startrecording();
}
void Widget::on_pushButton_recording_released()
{
    ui->pushButton_recording->setText("按下录音");
    processaudio();
}
void Widget::on_pushButton_2_clicked()
{
    send_color_control_msg();
}

