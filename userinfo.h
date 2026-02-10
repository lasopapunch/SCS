#ifndef USERINFO_H
#define USERINFO_H

#include <QWidget>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>


class UserInfo : public QWidget
{
    Q_OBJECT
public:
    explicit UserInfo(bool isAdmin, QString currId, QString idIns, QString name, int role, int block, QWidget *parent = nullptr);

    QPushButton *deleteBtn;

private:
    QWidget *mainWidget, *infoWidget, *btnWidget;

    QVBoxLayout *mainLayout;

    QHBoxLayout *infoLayout;

    QLabel *background, *nameLbl, *roleLbl, *bottomLine;

    QPushButton *confBtn;

    //accDeletingV *acceptionDial;

    QString userId, userName;
    int userRole, userBlock;

signals:
    void deleteUserClicked(QString id);
    void changeUserClicked(QString id, QString name, int role, int block);
    //void addVideoClicked();
};

#endif // USERINFO_H
