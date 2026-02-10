#ifndef NETWORK_H
#define NETWORK_H

#include <QObject>
#include <QList>
#include <QNetworkReply>
#include <QNetworkAccessManager>
#include <QUdpSocket>
#include <QJsonDocument>
#include <progressdialog.h>

struct Video
{
    QString name, id, path, resolution, length, frame;
    int size;

    bool operator==(const Video &left) const
    {
        return left.name == name;
    }
};

struct Screen
{
    QString name, id, ip;
    int size, pWidth, pHeight;
    bool status, isRegistered;

    bool operator==(const Screen &left) const
    {
        return left.id == id;
    }
};

struct User
{
    QString id, name;
    int role, block;
    bool operator==(const User &left) const
    {
        return left.name == name;
    }
};

Q_DECLARE_METATYPE(Screen);
Q_DECLARE_METATYPE(Video);
Q_DECLARE_METATYPE(User);

class Network : public QObject
{
    Q_OBJECT

public:
    explicit Network(QString, QString, QObject *parent = nullptr);
    QList<Video> videoList;
    QList<Screen> screenList;
    QList<User> userList;
    QString Ip, Port;

    void checkOnline();
    bool checkScreenRegistration(QString id);
    void errorMessage(int, int);

public slots:
    void validateLogin(QString, QString);
    void newLogin(QString, QString, int);
    void requestUsers();
    void deleteUser(QString);
    void changeUser(QString, QString, QString, int);

    void requestTemplatesList(int emittent);
    void deleteTemplate(QString id);

    void requestSchedule(QString, QString);
    void sendSchedule(QString, QJsonDocument);

    void sendTemplate(bool, QString, QString, QJsonDocument);

    void requestVideoList(int emitent, QString name = "", QString id = "");
    void deleteVideo(QString);
    void uploadVideo(QString);

    void requestScreenList();
    void searchScreens();
    void deleteScreen(QString);
    void processPendingDatagrams();
    //void insertScreen(int pos);
    void insertScreen(QString, QString, QString, int, int, int);

private:
    void decodeUserList(QNetworkReply *reply);

    void decodeTemplatesList(QNetworkReply *reply, int emittent);

    void decodeVideoList(QNetworkReply *reply, int emitent, QString = "", QString id = "");

    void decodeScreenList(QNetworkReply *reply);

    void handleResult(QNetworkReply *reply);


    QUdpSocket *udpSocket = nullptr;
    QUdpSocket *checkSocket = nullptr;


    ProgressDialog *progressDialog;
    QHash<int, QString> errHash;
    QHash<int, QString> typeHash;


signals:
    void userListReady(QList<User>);
    void userDeleted();

    void validationResult(int, int, QString, int);

    void templatesListReadyForTemplates(QStringList, QStringList, QList<QJsonDocument>);
    void templatesListReadyForScheduler(QStringList, QStringList, QList<QJsonDocument>);

    void videoListReadyForEdit(QList<Video>);
    void videoListReadyForScheduler(QString, QString);
    void videoListReadyForTemplates();
    void videoDeleted(int, QString name = "", QString id = "");
    void videoUploaded(int, QString name = "", QString id = "");

    void screenListUpdated();
    void screenListChanged(QList<Screen> *screenList);

    void scheduleRecieved(QString, QString, QJsonDocument);

    void requestStatusChanged(bool);

};

Q_DECLARE_METATYPE(Network);



#endif // NETWORK_H
