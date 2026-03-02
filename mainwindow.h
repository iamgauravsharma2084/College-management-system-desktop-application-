#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include "theme.h"
#include <QButtonGroup>
#include <functional>
#include <QLineEdit>
#include <QListWidgetItem>
#include <QPushButton>
#include <QMovie>

#include <QTimer>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
//#include <QJsonObject>
#include <QJsonArray>
#include <QDebug>



QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pushButtonLogin_clicked();

    void on_pushButtonSignup_clicked();

    void initNavigationButtons();

    void setupExclusiveButtons();

    void updateClock();
    //void getUserInfo(const QString &email, const QString &password);

    // void showTaskLineEdit();


    //QListWidgetItem* ensureCompletedHeader();
    // void on_pushButton_myday_clicked();





    // void on_pushButton_Completed_task_clicked();





    //void on_pushButton_settings_clicked();
    void initNavigationButtonss();

    // void on_pushButton_total_task_clicked();

    //void on_pushButton_total_important_task_Work_clicked();

    //  void on_pushButton_total_completed_task_Work_clicked();
    // void ReadloginWithEmail(const QString &email,
    //                         const QString &password);

    // void on_pushButton_Profile_clicked();


    void updateUserProfile(const QString &idToken,
                           const QString &newEmail,
                           const QString &newName,
                           const QString &newPassword);
    void getUserInfoByIdToken(const QString &idToken);

    void on_pushButton_update_clicked();
    void deleteUserAccount(const QString &idToken);

    void on_pushButton_user_delete_clicked();

    void openManageAccount();
    void goHome();
    // void sendOTP(QString mobile);
    void checkEmailVerifiedAndLogin(const QString &idToken);
    void resendVerificationEmail(const QString &idToken);
    void checkEmailVerifiedForSignup(const QString &idToken, QTimer *timer);
    void on_pushButton_2_clicked();

    void on_pushButton_Save_clicked();
    void fetchStudentData();
    void searchStudentData(QString studentKey, std::function<void(bool)> callback);
    QString generateRandomUpperNum(int length);
    void onTotalMonthChanged(const QString &text);
    void onTotalMonthChangedFRDD(const QString &text);



    void on_pushButton_Calc_clicked();
    void on_pushButton_search_clicked();
    void printMonthIndex(int index);
    void printMonthIndexFees(int index);
    void getTotalStudents();

    void fetchStudentDataUI();

    void on_pushButton_Show_clicked();

    void on_pushButton_4_clicked();
    void deleteStudentByKey(const QString &studentKey);

    void on_pushButton_Delete_clicked();

    void on_pushButton_close_clicked();
    void countStudentsByBranchDynamic();

    void on_pushButton_Fees_clicked();

    void on_pushButton_Edit_clicked();

    void on_pushButton_fess_save_clicked();
    void deleteAllStudents();

    void on_pushButton_setting_clicked();

    void on_pushButton_all_delete_clicked();

    void on_pushButton_Update_clicked();
    void readFirebaseData();
    void setupValidation();
    void clearInvalidFields();
    bool isWifiConnected();
  //  void updateStudentData(QString studentKey, std::function<void(bool)> callback);
    void checkWifiStatus();
    void UpdatesearchStudentData(QString studentKey);
    void showStudentInTable(const QString &studentKey, const QJsonObject &student);

private:
    Ui::MainWindow *ui;
    QNetworkAccessManager *manager;
    Theme *the;

    QButtonGroup *navButtonGroup;
    QButtonGroup *navButtonGroupp;
    QButtonGroup *exclusiveGroup;   // button group member
    bool is24HourFormat = false;
    QLineEdit *taskLineEdit;
    QButtonGroup *radioGroup;
    QString email;// = ui->lineEditEmail->text();
    QString password ;//= ui->lineEditPassword->text();
    QString idToken;// = obj["idToken"].toString();
    QString localId ;
    QMenu *profileMenu;
    QPushButton *prevButton = nullptr;  // ✅ Previous button track ke liye
    QMovie *loadingMovie;
    QString otpSessionInfo;   // 🔐 Firebase OTP session

    QString currentIdToken;
    QTimer *verificationTimer;
    QTimer *pollTimer = nullptr;

    //QString localId;

    bool verificationEmailSent = false;  // ✅ only send email once
    bool cooldownActive = false;   // cooldown for resend email
    int cooldownSeconds=0;
    QNetworkAccessManager *networkManager;
    QString Admission;
    QString selectedMonth ;
    QString formattedDate;
    QString st;

    // 🔹 Branch summary map
    struct FeeSummary {
        int totalStudents = 0;
        int fullyPaidStudents = 0;
        double totalPaid = 0;
        double totalPending = 0;
    };

};
#endif // MAINWINDOW_H
