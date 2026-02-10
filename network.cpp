#include "network.h"
#include <QTimer>
#include <QEventLoop>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>
#include <QHttpMultiPart>
#include <QFile>
#include <QFileInfo>
#include <QNetworkInterface>
#include <QCryptographicHash>
#include <QtNetwork>

#include <errordialog.h>

Network::Network(QString ip, QString port, QObject *parent) : QObject{parent}
{
    Ip = ip;
    Port = port;
    errHash[0] = "Ok";
    errHash[1] = "Файл с таким именем уже существует!";
    errHash[2] = "Не удалось добавить файл в базу данных!";
    errHash[3] = "Не удалось подключиться к базе данных!";
    errHash[4] = "Файл слишком большой!";
    errHash[5] = "Файлы данного формата не поддерживаются!";

    typeHash[0] = "Попытка загрузки видео";
    typeHash[1] = "Попытка удаления видео";

    udpSocket = new QUdpSocket(this);
    udpSocket->bind(45454, QUdpSocket::ShareAddress);
    connect(udpSocket, &QUdpSocket::readyRead,this, &Network::processPendingDatagrams);

    connect(this, &Network::videoDeleted,this,&Network::requestVideoList);
    connect(this, &Network::userDeleted,this,&Network::requestUsers);
    connect(this, &Network::videoUploaded,this,&Network::requestVideoList);
    connect(this, &Network::videoListReadyForScheduler,this,&Network::requestSchedule);
}

void Network::validateLogin(QString login, QString password)
{
    QNetworkAccessManager *networkManager = new QNetworkAccessManager();
    QUrl url("http://"+Ip+":"+Port+"/validateLogin.php");
    QNetworkRequest validateRequest = QNetworkRequest(url);

    QHttpMultiPart *multiPart = new QHttpMultiPart(QHttpMultiPart::FormDataType);

    QHttpPart loginPart;
    loginPart.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"login\";"));
    loginPart.setBody(login.toUtf8());

    QHttpPart passwordPart;
    passwordPart.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"password\";"));
    QByteArray passHash = QCryptographicHash::hash(password.toUtf8(),QCryptographicHash::Sha256);
    passwordPart.setBody(passHash);

    multiPart->append(loginPart);
    multiPart->append(passwordPart);

    QTimer smallTimeout;
    smallTimeout.setSingleShot(true);
    QEventLoop loop;
    connect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
    connect(&smallTimeout,SIGNAL(timeout()),&loop,SLOT(quit()));
    QNetworkReply* validateReply =  networkManager->post(validateRequest, multiPart);
    smallTimeout.start(25000);
    loop.exec();
    if(smallTimeout.isActive())
    {
        smallTimeout.stop();
        if(validateReply->error() > 0)
        {
            emit validationResult(4, -1, "", 0); //ошибка запроса
            //emit writeLog("Ответ не получен. Ошибка: " + dataReply->errorString());
        }
        else
        {
            int v = validateReply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            if(v >= 200 && v < 300)
            {
                QJsonDocument doc = QJsonDocument::fromJson(validateReply->readAll());
                QJsonObject repObj = doc.object();
                int result = repObj.value("result").toInt();
                int role = repObj.value("role").toInt();
                int block = repObj.value("block").toInt();
                QString id = repObj.value("id").toString();
                emit validationResult(result, role, id, block);
            }
        }
    }
    else
    {
        emit validationResult(3, -1, "", 0); //таймаут
        //emit writeLog("Ответ не получен. Таймаут");
        disconnect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
        validateReply->abort();
        validateReply->deleteLater();
    }
    networkManager->deleteLater();
}

void Network::newLogin(QString login, QString password, int role)
{
    emit requestStatusChanged(false);
    QNetworkAccessManager *networkManager = new QNetworkAccessManager();
    QUrl url("http://"+Ip+":"+Port+"/insertLogin.php");
    QNetworkRequest newLoginRequest = QNetworkRequest(url);

    QHttpMultiPart *multiPart = new QHttpMultiPart(QHttpMultiPart::FormDataType);

    QHttpPart loginPart;
    loginPart.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"login\";"));
    loginPart.setBody(login.toUtf8());

    QHttpPart passwordPart;
    passwordPart.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"password\";"));
    QByteArray passHash = QCryptographicHash::hash(password.toUtf8(),QCryptographicHash::Sha256);
    passwordPart.setBody(passHash);

    QHttpPart rolePart;
    rolePart.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"role\";"));
    rolePart.setBody(QString::number(role).toUtf8());

    multiPart->append(loginPart);
    multiPart->append(passwordPart);
    multiPart->append(rolePart);

    QTimer smallTimeout;
    smallTimeout.setSingleShot(true);
    QEventLoop loop;
    connect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
    connect(&smallTimeout,SIGNAL(timeout()),&loop,SLOT(quit()));
    QNetworkReply* newLoginReply =  networkManager->post(newLoginRequest, multiPart);
    smallTimeout.start(25000);
    loop.exec();
    if(smallTimeout.isActive())
    {
        smallTimeout.stop();
        if(newLoginReply->error() > 0)
        {
            //emit writeLog("Ответ не получен. Ошибка: " + dataReply->errorString());
        }
        else
        {
            int v = newLoginReply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            if(v >= 200 && v < 300)
            {
                requestUsers();
                //emit screenListChanged(&screenList);
            }
        }
    }
    else
    {
        //emit writeLog("Ответ не получен. Таймаут");
        disconnect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
        newLoginReply->abort();
        newLoginReply->deleteLater();
    }
    networkManager->deleteLater();
    emit requestStatusChanged(true);
}

void Network::deleteUser(QString id) //удаление видео с сервера
{
    emit requestStatusChanged(false);
    QNetworkAccessManager *networkManager = new QNetworkAccessManager();
    QUrl url("http://"+Ip+":"+Port+"/deleteUser.php?id="+id);
    QNetworkRequest deleteRequest = QNetworkRequest(url);
    QTimer smallTimeout;
    smallTimeout.setSingleShot(true);
    QEventLoop loop;
    connect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
    connect(&smallTimeout,SIGNAL(timeout()),&loop,SLOT(quit()));
    QNetworkReply* deleteReply =  networkManager->get(deleteRequest);
    smallTimeout.start(25000);
    loop.exec();
    if(smallTimeout.isActive())
    {
        smallTimeout.stop();
        if(deleteReply->error() > 0)
        {
            //emit writeLog("Ответ не получен. Ошибка: " + dataReply->errorString());
        }
        else
        {
            int v = deleteReply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            if(v >= 200 && v < 300)
            {
                handleResult(deleteReply);
                emit userDeleted();
                //qDebug()<<"deleted";
                //emit writeLog("Ответ получен. Начинаю расшифровку");
                //decodeVideoList(dataReply);
            }
        }
    }
    else
    {
        //emit writeLog("Ответ не получен. Таймаут");
        disconnect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
        deleteReply->abort();
        deleteReply->deleteLater();
    }
    networkManager->deleteLater();
    emit requestStatusChanged(true);
}

void Network::changeUser(QString id, QString name, QString pass, int role)
{
    emit requestStatusChanged(false);
    progressDialog = new ProgressDialog();
    progressDialog->show();
    QNetworkAccessManager *networkManager = new QNetworkAccessManager();
    QUrl url("http://"+Ip+":"+Port+"/updateUser.php");
    QNetworkRequest updateUserRequest = QNetworkRequest(url);

    QHttpMultiPart *multiPart = new QHttpMultiPart(QHttpMultiPart::FormDataType);

    QHttpPart idPart;
    idPart.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"id\";"));
    idPart.setBody(id.toUtf8());

    QHttpPart namePart;
    namePart.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"name\";"));
    namePart.setBody(name.toUtf8());


    QHttpPart passPart;
    passPart.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"pass\";"));
    passPart.setBody(pass.toUtf8());

    QHttpPart rolePart;
    rolePart.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"role\";"));
    rolePart.setBody(QString::number(role).toUtf8());

    multiPart->append(namePart);
    multiPart->append(idPart);
    multiPart->append(rolePart);
    if(!pass.isEmpty())
    {
        multiPart->append(passPart);
    }

    QTimer smallTimeout;
    smallTimeout.setSingleShot(true);
    QEventLoop loop;
    connect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
    connect(&smallTimeout,SIGNAL(timeout()),&loop,SLOT(quit()));
    QNetworkReply* updateUserReply =  networkManager->post(updateUserRequest, multiPart);
    smallTimeout.start(25000);
    loop.exec();
    if(smallTimeout.isActive())
    {
        smallTimeout.stop();
        if(updateUserReply->error() > 0)
        {
            //emit writeLog("Ответ не получен. Ошибка: " + dataReply->errorString());
        }
        else
        {
            int v = updateUserReply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            if(v >= 200 && v < 300)
            {
                progressDialog->hide();
                progressDialog->deleteLater();
                requestUsers();
                //handleResult(updateScheduleReply);
            }
        }
    }
    else
    {
        //emit writeLog("Ответ не получен. Таймаут");
        disconnect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
        updateUserReply->abort();
        updateUserReply->deleteLater();
    }
    networkManager->deleteLater();
    progressDialog->hide();
    progressDialog->deleteLater();
    emit requestStatusChanged(true);
}

void Network::requestUsers()
{
    //Отправка запроса на сервер
    emit requestStatusChanged(false);
    progressDialog = new ProgressDialog();
    progressDialog->show();
    //emit writeLog("Отправляю запрос серверу");
    QNetworkAccessManager *networkManager = new QNetworkAccessManager();
    QUrl url("http://"+Ip+":"+Port+"/getUsers.php");
    QNetworkRequest dataRequest = QNetworkRequest(url);
    QTimer smallTimeout;
    smallTimeout.setSingleShot(true);
    QEventLoop loop;
    connect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
    connect(&smallTimeout,SIGNAL(timeout()),&loop,SLOT(quit()));
    QNetworkReply* dataReply =  networkManager->get(dataRequest);
    //status.numReq++;
    smallTimeout.start(25000);
    loop.exec();
    if(smallTimeout.isActive())
    {
        smallTimeout.stop();
        if(dataReply->error() > 0)
        {
            //emit writeLog("Ответ не получен. Ошибка: " + dataReply->errorString());
        }
        else
        {
            int v = dataReply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            if(v >= 200 && v < 300)
            {
                progressDialog->hide();
                progressDialog->deleteLater();
                //emit writeLog("Ответ получен. Начинаю расшифровку");
                decodeUserList(dataReply);
            }
        }
    }
    else
    {
        //emit writeLog("Ответ не получен. Таймаут");
        disconnect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
        dataReply->abort();
        dataReply->deleteLater();
    }
    networkManager->deleteLater();
    progressDialog->hide();
    progressDialog->deleteLater();
    emit requestStatusChanged(true);
}

void Network::decodeUserList(QNetworkReply *reply)
{
    userList.clear();
    QJsonDocument usersDoc = QJsonDocument::fromJson(reply->readAll());
    QJsonObject usersObj = usersDoc.object();
    QJsonArray usersArray = usersObj.value("users").toArray();
    for(int i=0; i<usersArray.count(); i++)
    {
        QJsonObject userObj = usersArray[i].toObject();
        User *user = new User;
        user->id = userObj.value("id").toString();
        user->name = userObj.value("name").toString();
        user->role = userObj.value("role").toInt();
        user->block = userObj.value("block").toInt();
        userList.append(*user);
    }
    emit userListReady(userList);
}

void Network::requestTemplatesList(int emittent) //запрос списка шаблонов
{
    //Отправка запроса на сервер
    emit requestStatusChanged(false);
    progressDialog = new ProgressDialog();
    progressDialog->show();
    //emit writeLog("Отправляю запрос серверу");
    QNetworkAccessManager *networkManager = new QNetworkAccessManager();
    QUrl url("http://"+Ip+":"+Port+"/getTemplates.php");
    QNetworkRequest dataRequest = QNetworkRequest(url);
    QTimer smallTimeout;
    smallTimeout.setSingleShot(true);
    QEventLoop loop;
    connect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
    connect(&smallTimeout,SIGNAL(timeout()),&loop,SLOT(quit()));
    QNetworkReply* dataReply =  networkManager->get(dataRequest);
    //status.numReq++;
    smallTimeout.start(25000);
    loop.exec();
    if(smallTimeout.isActive())
    {
        smallTimeout.stop();
        if(dataReply->error() > 0)
        {
            //emit writeLog("Ответ не получен. Ошибка: " + dataReply->errorString());
        }
        else
        {
            int v = dataReply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            if(v >= 200 && v < 300)
            {
                progressDialog->hide();
                progressDialog->deleteLater();
                //emit writeLog("Ответ получен. Начинаю расшифровку");
                decodeTemplatesList(dataReply, emittent);
            }
        }
    }
    else
    {
        //emit writeLog("Ответ не получен. Таймаут");
        disconnect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
        dataReply->abort();
        dataReply->deleteLater();
    }
    networkManager->deleteLater();
    progressDialog->hide();
    progressDialog->deleteLater();
    emit requestStatusChanged(true);
}

void Network::decodeTemplatesList(QNetworkReply *reply, int emittent) //расшифровка списка шаблонов
{
    //screenList.clear();
    QStringList ids;
    QStringList names;
    QList<QJsonDocument> datas;
    QJsonDocument templatesDoc = QJsonDocument::fromJson(reply->readAll());
    QJsonObject templatesObj = templatesDoc.object();
    QJsonArray templatesArray = templatesObj.value("templates").toArray();
    for(int i=0; i<templatesArray.count(); i++)
    {
        QJsonObject templateObj = templatesArray[i].toObject();
        ids.append(templateObj.value("id").toString());
        names.append(templateObj.value("name").toString());
        QString raw = templateObj.value("schedule").toString();
        raw.replace("\n", "");
        QJsonDocument document = QJsonDocument::fromJson(raw.toUtf8());
        datas.append(document);
    }
    switch (emittent) {
    case 0:
        emit templatesListReadyForScheduler(ids, names, datas);
        break;
    case 1:
        emit templatesListReadyForTemplates(ids, names, datas);
        break;
    default:
        break;
    }

}

void Network::sendTemplate(bool flag, QString id, QString name, QJsonDocument doc) //сохранение шаблона на сервер
{
    emit requestStatusChanged(false);
    progressDialog = new ProgressDialog();
    progressDialog->show();
    QString updtFlag = "false";
    if(flag)
        updtFlag = "true";

    QNetworkAccessManager *networkManager = new QNetworkAccessManager();
    QUrl url("http://"+Ip+":"+Port+"/insertTemplate.php");
    QNetworkRequest sendTemplateRequest = QNetworkRequest(url);

    QHttpMultiPart *multiPart = new QHttpMultiPart(QHttpMultiPart::FormDataType);

    QHttpPart idPart;
    idPart.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"id\";"));
    idPart.setBody(id.toUtf8());

    QHttpPart updatePart;
    updatePart.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"update\";"));
    updatePart.setBody(updtFlag.toUtf8());

    QHttpPart namePart;
    namePart.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"name\";"));
    namePart.setBody(name.toUtf8());

    QHttpPart dataPart;
    dataPart.setHeader(QNetworkRequest::ContentDispositionHeader,  QVariant("form-data; name=\"data\";"));
    dataPart.setBody(doc.toJson());

    multiPart->append(updatePart);
    multiPart->append(idPart);
    multiPart->append(namePart);
    multiPart->append(dataPart);

    QTimer smallTimeout;
    smallTimeout.setSingleShot(true);
    QEventLoop loop;
    connect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
    connect(&smallTimeout,SIGNAL(timeout()),&loop,SLOT(quit()));
    QNetworkReply* sendTemplateReply =  networkManager->post(sendTemplateRequest, multiPart);
    smallTimeout.start(25000);
    loop.exec();
    if(smallTimeout.isActive())
    {
        smallTimeout.stop();
        if(sendTemplateReply->error() > 0)
        {
            //emit writeLog("Ответ не получен. Ошибка: " + dataReply->errorString());
        }
        else
        {
            int v = sendTemplateReply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            if(v >= 200 && v < 300)
            {
                progressDialog->hide();
                progressDialog->deleteLater();
                handleResult(sendTemplateReply);
            }
        }
    }
    else
    {
        //emit writeLog("Ответ не получен. Таймаут");
        disconnect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
        sendTemplateReply->abort();
        sendTemplateReply->deleteLater();
    }
    networkManager->deleteLater();
    progressDialog->hide();
    progressDialog->deleteLater();
    emit requestStatusChanged(true);

}

void Network::deleteTemplate(QString id) //удаление шаблона из БД
{
    //Отправка запроса на сервер
    emit requestStatusChanged(false);
    //emit writeLog("Отправляю запрос серверу");
    QNetworkAccessManager *networkManager = new QNetworkAccessManager();
    QString urlString = "http://"+Ip+":"+Port+"/deleteTemplate.php?id=";
    urlString += id;
    QUrl url(urlString);
    QNetworkRequest delRequest = QNetworkRequest(url);
    QTimer smallTimeout;
    smallTimeout.setSingleShot(true);
    QEventLoop loop;
    connect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
    connect(&smallTimeout,SIGNAL(timeout()),&loop,SLOT(quit()));
    QNetworkReply* delReply =  networkManager->get(delRequest);
    smallTimeout.start(25000);
    loop.exec();
    if(smallTimeout.isActive())
    {
        smallTimeout.stop();
        if(delReply->error() > 0)
        {
            //emit writeLog("Ответ не получен. Ошибка: " + dataReply->errorString());
        }
        else
        {
            int v = delReply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            if(v >= 200 && v < 300)
            {
                //emit writeLog("Ответ получен. Начинаю расшифровку");
                //decodeTemplatesList(delReply);
            }
        }
    }
    else
    {
        //emit writeLog("Ответ не получен. Таймаут");
        disconnect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
        delReply->abort();
        delReply->deleteLater();
    }
    networkManager->deleteLater();
    emit requestStatusChanged(true);
}


void Network::requestSchedule(QString name, QString id) //запрос расписания воспроизведения контента
{
    //Отправка запроса на сервер
    emit requestStatusChanged(false);
    progressDialog = new ProgressDialog();
    progressDialog->show();
    //emit writeLog("Отправляю запрос серверу");
    QString str ="{\"schedule\":[]}";
    QJsonDocument doc = QJsonDocument::fromJson(str.toLatin1());
    QNetworkAccessManager *networkManager = new QNetworkAccessManager();
    QUrl url("http://"+Ip+":"+Port+"/getSchedule.php?id="+id);
    QNetworkRequest dataRequest = QNetworkRequest(url);
    QTimer smallTimeout;
    smallTimeout.setSingleShot(true);
    QEventLoop loop;
    connect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
    connect(&smallTimeout,SIGNAL(timeout()),&loop,SLOT(quit()));
    QNetworkReply* dataReply =  networkManager->get(dataRequest);
    //status.numReq++;
    smallTimeout.start(25000);
    loop.exec();
    if(smallTimeout.isActive())
    {
        smallTimeout.stop();
        if(dataReply->error() > 0)
        {
            //emit writeLog("Ответ не получен. Ошибка: " + dataReply->errorString());
        }
        else
        {
            int v = dataReply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            if(v >= 200 && v < 300)
            {
                progressDialog->hide();
                progressDialog->deleteLater();
                //emit writeLog("Ответ получен. Начинаю расшифровку");
                doc = QJsonDocument::fromJson(dataReply->readAll());
            }
        }
    }
    else
    {
        //emit writeLog("Ответ не получен. Таймаут");
        disconnect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
        dataReply->abort();
        dataReply->deleteLater();
    }
    networkManager->deleteLater();
    progressDialog->hide();
    progressDialog->deleteLater();
    emit scheduleRecieved(name, id, doc);
    emit requestStatusChanged(true);
}

void Network::sendSchedule(QString id, QJsonDocument doc) //сохранение расписания воспроизведения контента на сервере
{
    emit requestStatusChanged(false);
    progressDialog = new ProgressDialog();
    progressDialog->show();
    QNetworkAccessManager *networkManager = new QNetworkAccessManager();
    QUrl url("http://"+Ip+":"+Port+"/updateSchedule.php");
    QNetworkRequest updateScheduleRequest = QNetworkRequest(url);

    QHttpMultiPart *multiPart = new QHttpMultiPart(QHttpMultiPart::FormDataType);

    QHttpPart paramPart;
    paramPart.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"id\";"));
    paramPart.setBody(id.toUtf8());

    QHttpPart dataPart;
    dataPart.setHeader(QNetworkRequest::ContentDispositionHeader,  QVariant("form-data; name=\"data\";"));
    dataPart.setBody(doc.toJson());

    multiPart->append(paramPart);
    multiPart->append(dataPart);

    QTimer smallTimeout;
    smallTimeout.setSingleShot(true);
    QEventLoop loop;
    connect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
    connect(&smallTimeout,SIGNAL(timeout()),&loop,SLOT(quit()));
    QNetworkReply* updateScheduleReply =  networkManager->post(updateScheduleRequest, multiPart);
    smallTimeout.start(25000);
    loop.exec();
    if(smallTimeout.isActive())
    {
        smallTimeout.stop();
        if(updateScheduleReply->error() > 0)
        {
            //emit writeLog("Ответ не получен. Ошибка: " + dataReply->errorString());
        }
        else
        {
            int v = updateScheduleReply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            if(v >= 200 && v < 300)
            {
                progressDialog->hide();
                progressDialog->deleteLater();
                handleResult(updateScheduleReply);
            }
        }
    }
    else
    {
        //emit writeLog("Ответ не получен. Таймаут");
        disconnect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
        updateScheduleReply->abort();
        updateScheduleReply->deleteLater();
    }
    networkManager->deleteLater();
    progressDialog->hide();
    progressDialog->deleteLater();
    emit requestStatusChanged(true);

}

void Network::requestVideoList(int emitent, QString name, QString id) //запрос списка видео
{
    //Отправка запроса на сервер
    emit requestStatusChanged(false);
    progressDialog = new ProgressDialog();
    progressDialog->show();
    //emit writeLog("Отправляю запрос серверу");
    QNetworkAccessManager *networkManager = new QNetworkAccessManager();
    QUrl url("http://"+Ip+":"+Port+"/getVideos.php");
    QNetworkRequest dataRequest = QNetworkRequest(url);
    QTimer smallTimeout;
    smallTimeout.setSingleShot(true);
    QEventLoop loop;
    connect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
    connect(&smallTimeout,SIGNAL(timeout()),&loop,SLOT(quit()));
    QNetworkReply* dataReply =  networkManager->get(dataRequest);
    //status.numReq++;
    smallTimeout.start(25000);
    loop.exec();
    if(smallTimeout.isActive())
    {
        smallTimeout.stop();
        if(dataReply->error() > 0)
        {
            //emit writeLog("Ответ не получен. Ошибка: " + dataReply->errorString());
        }
        else
        {
            int v = dataReply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            if(v >= 200 && v < 300)
            {
                progressDialog->hide();
                progressDialog->deleteLater();
                //emit writeLog("Ответ получен. Начинаю расшифровку");
                decodeVideoList(dataReply, emitent, name, id);
            }
        }
    }
    else
    {
        //emit writeLog("Ответ не получен. Таймаут");
        disconnect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
        dataReply->abort();
        dataReply->deleteLater();
    }
    networkManager->deleteLater();
    progressDialog->hide();
    progressDialog->deleteLater();
    emit requestStatusChanged(true);
}

void Network::decodeVideoList(QNetworkReply *reply, int emitent, QString name,  QString id) //расшифровка списка видео
{
    videoList.clear();
    QJsonDocument videosDoc = QJsonDocument::fromJson(reply->readAll());
    QJsonObject videosObj = videosDoc.object();
    QJsonArray videosArray = videosObj.value("videos").toArray();
    for(int i=0; i<videosArray.count(); i++)
    {
        QJsonObject videoObj = videosArray[i].toObject();
        Video *video = new Video;
        video->id = videoObj.value("id").toString();
        video->name = videoObj.value("name").toString();
        video->path = videoObj.value("path").toString();
        video->resolution = videoObj.value("resolution").toString();
        video->length = videoObj.value("length").toString();
        video->frame = videoObj.value("frame").toString();
        video->size = videoObj.value("size").toInt();
        videoList.append(*video);
    }
    switch (emitent) {
    case 0:
        emit videoListReadyForEdit(videoList);
        break;
    case 1:
        emit videoListReadyForScheduler(name, id);
        break;
    case 2:
        emit videoListReadyForTemplates();
        break;
    }
}

void Network::uploadVideo(QString fileName) //загрузка видео на сервер
{
    emit requestStatusChanged(false);
    progressDialog = new ProgressDialog("Одно мгновение, видео загружается");
    QNetworkAccessManager *networkManager = new QNetworkAccessManager();
    QUrl url("http://"+Ip+":"+Port+"/videoUpload.php");
    QNetworkRequest uploadRequest;
    uploadRequest.setUrl(url);

    QHttpMultiPart *multiPart = new QHttpMultiPart(QHttpMultiPart::FormDataType);

    QHttpPart filePart;

    filePart.setHeader(QNetworkRequest::ContentDispositionHeader, QVariant("form-data; name=\"file\"; filename=\"" + fileName + "\""));
    QFileInfo info(fileName);
    QString extension = info.suffix();
    filePart.setHeader(QNetworkRequest::ContentTypeHeader, QVariant("video/"+extension));
    QFile *file = new QFile(fileName);
    file->open( QIODevice::ReadOnly);
    filePart.setBodyDevice(file);

    multiPart->append(filePart);

    QEventLoop loop;
    connect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
    QNetworkReply* uploadReply =  networkManager->post(uploadRequest,multiPart);
    connect(uploadReply, &QNetworkReply::uploadProgress, progressDialog, &ProgressDialog::update);
    progressDialog->show();
    loop.exec();
    if(uploadReply->error() > 0)
    {
        qDebug()<<uploadReply->errorString();
    }
    else
    {
        int v = uploadReply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        if(v >= 200 && v < 300)
        {
            progressDialog->hide();
            progressDialog->deleteLater();
            handleResult(uploadReply);
            emit videoUploaded(0);
            qDebug()<<uploadReply->readAll();
        }
    }
    networkManager->deleteLater();
    progressDialog->hide();
    progressDialog->deleteLater();
    emit requestStatusChanged(true);
}

void Network::deleteVideo(QString id) //удаление видео с сервера
{
    emit requestStatusChanged(false);
    QNetworkAccessManager *networkManager = new QNetworkAccessManager();
    QUrl url("http://"+Ip+":"+Port+"/deleteVideo.php?id="+id);
    QNetworkRequest deleteRequest = QNetworkRequest(url);
    QTimer smallTimeout;
    smallTimeout.setSingleShot(true);
    QEventLoop loop;
    connect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
    connect(&smallTimeout,SIGNAL(timeout()),&loop,SLOT(quit()));
    QNetworkReply* deleteReply =  networkManager->get(deleteRequest);
    smallTimeout.start(25000);
    loop.exec();
    if(smallTimeout.isActive())
    {
        smallTimeout.stop();
        if(deleteReply->error() > 0)
        {
            //emit writeLog("Ответ не получен. Ошибка: " + dataReply->errorString());
        }
        else
        {
            int v = deleteReply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            if(v >= 200 && v < 300)
            {
                handleResult(deleteReply);
                requestTemplatesList(1);
                emit videoDeleted(0);
                //qDebug()<<"deleted";
                //emit writeLog("Ответ получен. Начинаю расшифровку");
                //decodeVideoList(dataReply);
            }
        }
    }
    else
    {
        //emit writeLog("Ответ не получен. Таймаут");
        disconnect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
        deleteReply->abort();
        deleteReply->deleteLater();
    }
    networkManager->deleteLater();
    emit requestStatusChanged(true);
}

void Network::requestScreenList() //запрос списка экранов
{
    emit requestStatusChanged(false);
    progressDialog = new ProgressDialog();
    progressDialog->show();
    QNetworkAccessManager *networkManager = new QNetworkAccessManager();
    QUrl url("http://"+Ip+":"+Port+"/getScreens.php");
    QNetworkRequest dataRequest = QNetworkRequest(url);
    QTimer smallTimeout;
    smallTimeout.setSingleShot(true);
    QEventLoop loop;
    connect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
    connect(&smallTimeout,SIGNAL(timeout()),&loop,SLOT(quit()));
    QNetworkReply* dataReply =  networkManager->get(dataRequest);
    //status.numReq++;
    smallTimeout.start(25000);
    loop.exec();
    if(smallTimeout.isActive())
    {
        smallTimeout.stop();
        if(dataReply->error() > 0)
        {
            //emit writeLog("Ответ не получен. Ошибка: " + dataReply->errorString());
        }
        else
        {
            int v = dataReply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            if(v >= 200 && v < 300)
            {
                progressDialog->hide();
                progressDialog->deleteLater();
                decodeScreenList(dataReply);
            }
        }
    }
    else
    {
        disconnect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
        dataReply->abort();
        dataReply->deleteLater();
    }
    networkManager->deleteLater();
    progressDialog->hide();
    progressDialog->deleteLater();
    emit requestStatusChanged(true);
}

void Network::decodeScreenList(QNetworkReply *reply) //расшифровка списка экранов
{
    screenList.clear();
    QJsonDocument screensDoc = QJsonDocument::fromJson(reply->readAll());
    QJsonObject screensObj = screensDoc.object();
    QJsonArray screensArray = screensObj.value("screens").toArray();
    for(int i=0; i<screensArray.count(); i++)
    {
        QJsonObject screenObj = screensArray[i].toObject();
        Screen *screen = new Screen;
        screen->id = screenObj.value("id").toString().replace(" ","");
        screen->name = screenObj.value("name").toString();
        screen->ip = screenObj.value("ip").toString();
        screen->size = screenObj.value("size").toInt();
        QJsonObject resolution = screenObj.value("resolution").toObject();
        screen->pWidth = resolution.value("width").toInt();
        screen->pHeight = resolution.value("height").toInt();
        screen->status = false;
        screen->isRegistered = true;
        screenList.append(*screen);
    }
    checkOnline();
    emit screenListUpdated();
}

void Network::searchScreens() //поиск экранов в локальной сети
{
    // Получить список всех сетевых интерфейсов
    QList<QNetworkInterface> list = QNetworkInterface::allInterfaces();
    QStringList broadcastList;
    QString hostAddress;
    // пройти через любой сетевой интерфейс
    foreach(QNetworkInterface interface,list)
    {
        if((interface.type()!=QNetworkInterface::Loopback)&&(interface.type()!=QNetworkInterface::Virtual))
        {
            // Получить список записей IP-адресов, каждая запись содержит IP-адрес, маску подсети и широковещательный адрес
            QList<QNetworkAddressEntry> entryList = interface.addressEntries();
            // пройти каждую запись IP-адреса
            foreach(QNetworkAddressEntry entry,entryList)
            {
                if(!entry.broadcast().isNull())
                {
                    broadcastList.append(entry.broadcast().toString());
                    hostAddress = entry.ip().toString();
                }
            }
        }
    }
    if(!broadcastList.isEmpty())
    {
            //QUdpSocket *udpSocket = new QUdpSocket();
            QByteArray datagram = "SCSAUSCREEN^" + hostAddress.toUtf8();
            udpSocket->writeDatagram(datagram, QHostAddress::Broadcast, 45454);
    }
}

void Network::deleteScreen(QString screenId)
{
    emit requestStatusChanged(false);
    QNetworkAccessManager *networkManager = new QNetworkAccessManager();
    QString url = "http://"+Ip+":"+Port+"/deleteScreen.php?id=";
    url += screenId;
    QNetworkRequest deleteRequest = QNetworkRequest(url);
    QTimer smallTimeout;
    smallTimeout.setSingleShot(true);
    QEventLoop loop;
    connect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
    connect(&smallTimeout,SIGNAL(timeout()),&loop,SLOT(quit()));
    QNetworkReply* deleteReply =  networkManager->get(deleteRequest);
    //status.numReq++;
    smallTimeout.start(25000);
    loop.exec();
    if(smallTimeout.isActive())
    {
        smallTimeout.stop();
        if(deleteReply->error() > 0)
        {
            //emit writeLog("Ответ не получен. Ошибка: " + dataReply->errorString());
        }
        else
        {
            int v = deleteReply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            if(v >= 200 && v < 300)
            {
                requestScreenList();
            }
        }
    }
    else
    {
        disconnect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
        deleteReply->abort();
        deleteReply->deleteLater();
    }
    networkManager->deleteLater();
    emit requestStatusChanged(true);
}

void Network::processPendingDatagrams() //Ожидание ответов от экранов в локальной сети
{
    QByteArray datagram;
    QStringList list;
    while (udpSocket->hasPendingDatagrams()) {
        datagram.resize(int(udpSocket->pendingDatagramSize()));
        udpSocket->readDatagram(datagram.data(), datagram.size());
        list = QString(datagram.constData()).split("^");
    }
    if(!list.isEmpty())
    {
        if((list[0]=="IAMSCREEN")&&(!list[1].isEmpty()))
        {
            QJsonDocument json = QJsonDocument::fromJson(list[1].toUtf8());
            QJsonObject obj = json.object();
            Screen *screen = new Screen;
            screen->id = obj.value("serial").toString().replace(" ","");
            screen->name = obj.value("name").toString();
            screen->ip = obj.value("ip").toString();
            screen->size = obj.value("size").toInt();
            screen->pWidth = obj.value("pixelWidth").toInt();
            screen->pHeight = obj.value("pixelHeight").toInt();
            screen->status = true;
            screen->isRegistered = checkScreenRegistration(screen->id);
            if(!screenList.contains(*screen))
            {
                screenList.append(*screen);
            }

        }
        if((list[0]=="TI_V_PORYADKE_SANYA!")&&(!list[1].isEmpty()))
        {
            screenList[list[1].toInt()].status = true;
            emit screenListUpdated();
        }
    }
    emit screenListChanged(&screenList);
}

void Network::checkOnline()
{
    QList<QNetworkInterface> list = QNetworkInterface::allInterfaces();
    QStringList broadcastList;
    QString hostAddress;
    // пройти через любой сетевой интерфейс
    foreach(QNetworkInterface interface,list)
    {
        if((interface.type()!=QNetworkInterface::Loopback)&&(interface.type()!=QNetworkInterface::Virtual))
        {
            // Получить список записей IP-адресов, каждая запись содержит IP-адрес, маску подсети и широковещательный адрес
            QList<QNetworkAddressEntry> entryList = interface.addressEntries();
            // пройти каждую запись IP-адреса
            foreach(QNetworkAddressEntry entry,entryList)
            {
                if(!entry.broadcast().isNull())
                {
                    broadcastList.append(entry.broadcast().toString());
                    hostAddress = entry.ip().toString();
                }
            }
        }
    }
    if(!screenList.isEmpty())
    {
        for(int i=0; i<screenList.length(); i++)
        {
            QByteArray datagram = "SANYA_TI_V_PORYADKE?^" + QString::number(i).toLatin1() + "^" + hostAddress.toUtf8();
            udpSocket->writeDatagram(datagram, QHostAddress(screenList[i].ip), 45454);
        }
    }
}

bool Network::checkScreenRegistration(QString id) //проверка на наличие экрана в БД
{
    emit requestStatusChanged(false);
    QNetworkAccessManager *networkManager = new QNetworkAccessManager();
    QUrl url("http://"+Ip+":"+Port+"/isRegistered.php?id="+id);
    QNetworkRequest checkRequest = QNetworkRequest(url);
    QTimer smallTimeout;
    smallTimeout.setSingleShot(true);
    QEventLoop loop;
    connect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
    connect(&smallTimeout,SIGNAL(timeout()),&loop,SLOT(quit()));
    QNetworkReply* checkReply =  networkManager->get(checkRequest);
    //status.numReq++;
    smallTimeout.start(1000);
    loop.exec();
    if(smallTimeout.isActive())
    {
        smallTimeout.stop();
        if(checkReply->error() > 0)
        {
            qDebug() << checkReply->errorString();
            emit requestStatusChanged(true);
            return 0;
        }
        else
        {
            int v = checkReply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            if(v >= 200 && v < 300)
            {
                QJsonDocument resDoc = QJsonDocument::fromJson(checkReply->readAll());
                QJsonObject resObj = resDoc.object();
                QString statusStr = resObj.value("status").toString();
                if(!statusStr.isEmpty())
                {
                    emit requestStatusChanged(true);
                    return resObj.value("status").toInt(0);
                }
            }
        }
    }
    else
    {
        disconnect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
        checkReply->abort();
        return 0;
    }
    emit requestStatusChanged(true);
    return 0;
}

// void Network::insertScreen(int pos) //добавление экрана в БД
// {
//     emit requestStatusChanged(false);
//     progressDialog = new ProgressDialog("Одно мгновение, добавляем экран в базу данных");
//     QNetworkAccessManager *networkManager = new QNetworkAccessManager();
//     QUrl url("http://"+Ip+":"+Port+"/insertScreen.php");
//     QNetworkRequest insertRequest;
//     insertRequest.setUrl(url);

//     QJsonObject screenObj;
//     screenObj.insert("id",screenList.at(pos).id);
//     screenObj.insert("name",screenList.at(pos).name);
//     screenObj.insert("ip",screenList.at(pos).ip);
//     screenObj.insert("size",screenList.at(pos).size);
//     screenObj.insert("pixel_w",screenList.at(pos).pWidth);
//     screenObj.insert("pixel_h",screenList.at(pos).pHeight);
//     QJsonDocument screenDoc(screenObj);

//     QTimer smallTimeout;
//     smallTimeout.setSingleShot(true);
//     QEventLoop loop;
//     connect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
//     QNetworkReply* uploadReply =  networkManager->post(insertRequest,screenDoc.toJson());
//     connect(uploadReply, &QNetworkReply::uploadProgress, progressDialog, &ProgressDialog::update);
//     progressDialog->show();
//     loop.exec();
//     if(uploadReply->error() > 0)
//     {
//         qDebug()<<uploadReply->errorString();
//     }
//     else
//     {
//         int v = uploadReply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
//         if(v >= 200 && v < 300)
//         {
//             progressDialog->hide();
//             progressDialog->deleteLater();
//             handleResult(uploadReply);
//             qDebug()<<uploadReply->readAll();
//             requestScreenList();
//             emit screenListChanged(&screenList);
//         }
//     }
//     networkManager->deleteLater();
//     emit requestStatusChanged(true);
// }

void Network::insertScreen(QString id, QString name, QString ip, int size, int width, int height) //добавление экрана в БД
{
    emit requestStatusChanged(false);
    progressDialog = new ProgressDialog("Одно мгновение, добавляем экран в базу данных");
    QNetworkAccessManager *networkManager = new QNetworkAccessManager();
    QUrl url("http://"+Ip+":"+Port+"/insertScreen.php");
    QNetworkRequest insertRequest;
    insertRequest.setUrl(url);

    QJsonObject screenObj;
    screenObj.insert("id",id);
    screenObj.insert("name",name);
    screenObj.insert("ip",ip);
    screenObj.insert("size",size);
    screenObj.insert("pixel_w",width);
    screenObj.insert("pixel_h",height);
    QJsonDocument screenDoc(screenObj);

    QTimer smallTimeout;
    smallTimeout.setSingleShot(true);
    QEventLoop loop;
    connect(networkManager, SIGNAL(finished(QNetworkReply*)), &loop, SLOT(quit()));
    QNetworkReply* uploadReply =  networkManager->post(insertRequest,screenDoc.toJson());
    connect(uploadReply, &QNetworkReply::uploadProgress, progressDialog, &ProgressDialog::update);
    progressDialog->show();
    loop.exec();
    if(uploadReply->error() > 0)
    {
        qDebug()<<uploadReply->errorString();
    }
    else
    {
        int v = uploadReply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        if(v >= 200 && v < 300)
        {
            progressDialog->hide();
            progressDialog->deleteLater();
            handleResult(uploadReply);
            qDebug()<<uploadReply->readAll();
            requestScreenList();
            emit screenListChanged(&screenList);
        }
    }
    networkManager->deleteLater();
    emit requestStatusChanged(true);
}

void Network::handleResult(QNetworkReply *reply) //Обработчик ответов от сервера
{
    QJsonDocument resultDoc = QJsonDocument::fromJson(reply->readAll());
    QJsonObject resultObj = resultDoc.object();
    int reqType = resultObj.value("req_type").toInt();
    int errCode = resultObj.value("error_code").toInt();
    errorMessage(reqType, errCode);
    // if(errCode!=0)
    // {
    //     QString errString = "Упс! " "Что-то пошло не так.\n";
    //     errString += typeHash[reqType];
    //     errString += " потерпела крах:\n";
    //     errString += errHash[errCode];
    //     ErrorDialog *errDialog = new ErrorDialog(errString);
    //     errDialog->show();
    // }
}

void Network::errorMessage(int reqType, int errCode)
{
    if(errCode!=0)
    {
        QString errString = "Упс! " "Что-то пошло не так.\n";
        errString += typeHash[reqType];
        errString += " потерпела крах:\n";
        errString += errHash[errCode];
        ErrorDialog *errDialog = new ErrorDialog(errString);
        errDialog->show();
    }
}
