#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QNetworkRequest>

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>   // <-- ADD THIS
#include <QJsonValue>
#include <QRadioButton>
#include <QMovie>
#include<QMessageBox>
#include<QScrollArea>
#include <QNetworkInterface>

#include <QDebug>





//#include <QRegExp>
#define MSG91_AUTHKEY "496155A83IjjLJpd699d35dcP1"
#define MSG91_TEMPLATE_ID "699d333b0bcd08ef670d8702"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setWindowTitle("Elcom To Do");
    the = new Theme;
    the->applyThemeWithStyleSheet(this, 2);
    manager = new QNetworkAccessManager(this);
    loadingMovie = nullptr;
    // Optional: default test email/password
    ui->stackedWidget_2->setCurrentIndex(0);
    ui->lineEditEmail->setText("avyannsharma45i@gmail.com");
    ui->lineEditPassword->setText("123456");

    ui->pagelabel->setText("Login");
    ui->stackedWidget->setCurrentIndex(0);
    connect(ui->LoginpagepushButton, &QPushButton::clicked, this, [=](){
        ui->pagelabel->setText("Login");
        ui->stackedWidget->setCurrentIndex(0);
    });

    radioGroup = new QButtonGroup(this);
    radioGroup->setExclusive(true);


    connect(ui->SignuppagepushButton, &QPushButton::clicked, this, [=](){
        ui->pagelabel->setText("Signup");
        ui->stackedWidget->setCurrentIndex(1);
    });

    initNavigationButtons();
    initNavigationButtonss();
    ui->stackedWidget_3->setCurrentIndex(0);
    //ui->label_window_name->setText("My Day");

    // updateClock();

    taskLineEdit = new QLineEdit(this);
    taskLineEdit->setPlaceholderText("Enter task and press Enter");
    // SAME place & size as button
    //taskLineEdit->setGeometry(ui->pushaddtaksButton->geometry());
    taskLineEdit->hide();


    verificationTimer = new QTimer(this);
    verificationTimer->setInterval(3000); // check every 3 seconds
    connect(verificationTimer, &QTimer::timeout, this, [=]() {
        if (!currentIdToken.isEmpty()) {
            checkEmailVerifiedAndLogin(currentIdToken);
        }
    });
    ui->lineEditEmail_2 ->setText("avyannsharma45i@gmail.com");
    ui->lineEditPassword_2->setText("123456");
    ui->lineEdit_user->setText("Avyaans Sharma");
    ui->lineEdit_Phone_number ->setText("7678501554");
    ui->stackedWidget_4->setCurrentIndex(0);


    networkManager = new QNetworkAccessManager(this);
    ui->comboBox_month->clear();

    QStringList months = {
        "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };

    ui->comboBox_month->addItems(months);
    connect(ui->lineEdit_total_month, &QLineEdit::textChanged,
            this, &MainWindow::onTotalMonthChanged);



    connect(ui->lineEdit_ex_fess, &QLineEdit::textChanged,
            this, &MainWindow::onTotalMonthChangedFRDD);



    connect(ui->comboBox_month, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::printMonthIndex);




    connect(ui->comboBox_fees_moth, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::printMonthIndexFees);



    ui->lineEdit_moth_fee->setText("1500");
    printMonthIndex(1);
    ui->lineEdit_total_month->setValidator(new QIntValidator(1, 120, this));
    connect(ui->comboBox_class, &QComboBox::currentTextChanged,
            this, &MainWindow::fetchStudentDataUI);


    // 🔹 First time runtime check
    bool hasData = !ui->fetchStudentData->text().trimmed().isEmpty();

    ui->pushButton_close->setEnabled(hasData);
    ui->pushButton_Delete->setEnabled(hasData);
    ui->pushButton_search->setEnabled(hasData);
    ui->pushButton_Fees->setEnabled(hasData);
    ui->pushButton_Update->setEnabled(hasData);

    if(!hasData){
        ui->fetchStudentData->setStyleSheet("border:2px solid red;");
    } else {
        ui->fetchStudentData->setStyleSheet("border:2px solid green;");
    }


    ui->pushButton_close->setStyleSheet(
        "border: 1px solid blue;"
        "border-radius: 4px;"
        "font: 700 11pt 'Segoe UI';"
        );

    ui->pushButton_Delete->setStyleSheet(
        "border: 1px solid blue;"
        "border-radius: 4px;"
        "font: 700 11pt 'Segoe UI';"
        );


    ui->pushButton_search->setStyleSheet(
        "border: 1px solid blue;"
        "border-radius: 4px;"
        "font: 700 11pt 'Segoe UI';"
        );

    ui->pushButton_Fees->setStyleSheet(
        "border: 1px solid blue;"
        "border-radius: 4px;"
        "font: 700 11pt 'Segoe UI';"
        );

    ui->pushButton_Update->setStyleSheet(
        "border: 1px solid blue;"
        "border-radius: 4px;"
        "font: 700 11pt 'Segoe UI';"
        );

    ui->comboBox_class->setStyleSheet(
        "border: 1px solid blue;"
        "border-radius: 4px;"
        "font: 700 11pt 'Segoe UI';"
        );


    // 🔹 Live runtime validation
    connect(ui->fetchStudentData, &QLineEdit::textChanged, this, [this](const QString &text){

        bool hasData = !text.trimmed().isEmpty();

        // Enable/disable buttons based on text
        ui->pushButton_close->setEnabled(hasData);
        ui->pushButton_Delete->setEnabled(hasData);
        ui->pushButton_search->setEnabled(hasData);
        ui->pushButton_Fees->setEnabled(hasData);
        ui->pushButton_Update->setEnabled(hasData);

        // Change fetchStudentData border color
        if(!hasData){
            ui->fetchStudentData->setStyleSheet("border: 2px solid red; border-radius: 4px;");
        } else {
            ui->fetchStudentData->setStyleSheet("border: 2px solid green; border-radius: 4px;");
        }

        // Set all button borders to blue
        QList<QPushButton*> buttons = {
            ui->pushButton_Delete,
            ui->pushButton_search,
            ui->pushButton_Fees,
            ui->pushButton_Update
        };

        for(QPushButton* button : buttons){
            if(button){
                button->setStyleSheet(
                    "border: 1px solid blue;"
                    "border-radius: 4px;"
                    "font: 700 11pt 'Segoe UI';"
                    );
            }
        }
    });


    countStudentsByBranchDynamic();
    ui->comboBox_class->hide();
    readFirebaseData();



    setupValidation();
    ui->lineEdit_ex_fess->setText("0");



    QTimer *wifiTimer = new QTimer(this);

    // ⏱ हर 2 सेकंड में check
    connect(wifiTimer, &QTimer::timeout, this, &MainWindow::checkWifiStatus);

    wifiTimer->start(2000); // 2000 ms = 2 sec


    ui->fetchStudentData->setFocus();

}


void MainWindow::checkWifiStatus()
{
    static int lastState = -1;   // -1 = first run, 0 = disconnected, 1 = connected

    bool current = isWifiConnected();

    // 🚀 Same state → no UI update
    if(lastState != -1 && current == lastState)
        return;

    lastState = current;

    QPixmap pix;
    QString iconPath;

    if(current){
        qDebug() << "📶 WiFi Connected (Timer Check)";
        iconPath = ":/img/images-removebg-preview.png";
    }else{
        qDebug() << "❌ WiFi Not Connected (Timer Check)";
        iconPath = ":/img/white-wireless-no-internet-connection-signal-icon-transparent-png-701751695036998vlfl9lhfuq-removebg-preview.png";
    }

    if(!pix.load(iconPath)){
        qDebug() << "⚠️ Icon load failed:" << iconPath;
        return;
    }

    QPixmap scaledPix = pix.scaled(24, 24, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    ui->label_wifi_icon->setPixmap(scaledPix);
}




MainWindow::~MainWindow()
{
    delete ui;
}



bool MainWindow::isWifiConnected()
{
    const auto interfaces = QNetworkInterface::allInterfaces();

    for (const QNetworkInterface &iface : interfaces) {
        if (iface.flags().testFlag(QNetworkInterface::IsUp) &&
            iface.flags().testFlag(QNetworkInterface::IsRunning) &&
            !iface.addressEntries().isEmpty()) {

            QString name = iface.humanReadableName().toLower();

            // Windows/Linux/macOS wifi naming
            if (name.contains("wi-fi") || name.contains("wlan") || name.contains("wireless")) {
                return true; // ✅ WiFi connected
            }
        }
    }
    return false; // ❌ WiFi not connected
}





void MainWindow::readFirebaseData()
{

    qDebug() << "❌readFirebaseData ";
    QString url = "https://task-62ac9-default-rtdb.firebaseio.com/users.json";

    // Create request as a separate variable
    QNetworkRequest request;
    request.setUrl(QUrl(url));

    QNetworkReply *reply = manager->get(request);  // ✅ pass the variable, not a temporary

    connect(reply, &QNetworkReply::finished, this, [=]() {
        QByteArray response = reply->readAll();
        qDebug() << "Firebase Response:" << response;

        QJsonDocument doc = QJsonDocument::fromJson(response);
        if(!doc.isObject()){
            qDebug() << "❌ Response is not a JSON object";
            reply->deleteLater();
            return;
        }

        QJsonObject obj = doc.object();
        for(auto it = obj.begin(); it != obj.end(); ++it){
            QString userId = it.key();
            QJsonObject userObj = it.value().toObject();
            qDebug() << "UserID:" << userId;
            for(auto uit = userObj.begin(); uit != userObj.end(); ++uit){
                qDebug() << "   " << uit.key() << ":" << uit.value().toVariant();
            }
        }

        reply->deleteLater();
    });
}












void MainWindow::setupExclusiveButtons()
{
    exclusiveGroup = new QButtonGroup(this);
    exclusiveGroup->setExclusive(true);
    QList<QAbstractButton*> buttons = {
        ui->LoginpagepushButton,
        ui->SignuppagepushButton,
        ui->pushButtonSignup,
        ui->pushButtonLogin

    };

    // Add all buttons in group
    for (auto *btn : buttons) {
        btn->setCheckable(true);
        exclusiveGroup->addButton(btn);
    }
}

void MainWindow::initNavigationButtons()
{
    navButtonGroup = new QButtonGroup(this);
    navButtonGroup->setExclusive(true);   // ⭐ only one checked

    QList<QPushButton*> buttons = {
        ui->LoginpagepushButton,
        ui->SignuppagepushButton

    };

    // Make all buttons checkable & add to group
    for (QPushButton *btn : buttons) {
        btn->setCheckable(true);
        navButtonGroup->addButton(btn);
    }

    // ✅ FIRST TIME DEFAULT
    ui->LoginpagepushButton->setChecked(true);
    //ui->pushButton_myday->setChecked(true);
}

void MainWindow::initNavigationButtonss()
{

    navButtonGroupp = new QButtonGroup(this);
    navButtonGroupp->setExclusive(true);   // ⭐ only one checked

    QList<QPushButton*> buttons = {
        ui->pushButton_4,
        ui->pushButton_2,
        ui->pushButton_Show,
        ui->pushButton_setting

    };

    // Make all buttons checkable & add to group
    for (QPushButton *btn : buttons) {
        btn->setCheckable(true);
        navButtonGroupp->addButton(btn);
    }

    ui->pushButton_4->setChecked(true);
}


// ==================== Login Button Click ====================
void MainWindow::on_pushButtonLogin_clicked()
{
    QString email = ui->lineEditEmail->text().trimmed();
    QString password = ui->lineEditPassword->text().trimmed();

    if(email.isEmpty() || password.isEmpty()) {
        ui->labelStatus->setText("Enter Email and Password ❌");
        return;
    }

    ui->labelStatus->setText("Logging in... ⏳");

    QString url =
        "https://identitytoolkit.googleapis.com/v1/accounts:signInWithPassword"
        "?key=AIzaSyBfF_MjYORIjG8kXJMzTDnWsn0w3AneGFc";

    QNetworkRequest request;
    request.setUrl(QUrl(url));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QJsonObject json;
    json["email"] = email;
    json["password"] = password;
    json["returnSecureToken"] = true;

    QNetworkReply *reply = manager->post(request, QJsonDocument(json).toJson());

    connect(reply, &QNetworkReply::finished, this, [=]() {
        QByteArray response = reply->readAll();
        qDebug() << "Login Response:" << response;

        QJsonObject obj = QJsonDocument::fromJson(response).object();

        if(obj.contains("idToken")) {
            currentIdToken = obj["idToken"].toString();

            localId = obj["localId"].toString();
            QString emailResp = obj["email"].toString();
            QString displayName  = obj["displayName"].toString();
            QString phone = obj["phone"].toString();
            QString college = obj["college"].toString();




            qDebug() << "=== Login Successful ===";
            qDebug() << "Email:" << emailResp;
            qDebug() << "college:" << college;
            qDebug() << "UID:" << localId;
            qDebug() << "ID Token:" << currentIdToken;
            qDebug() << "Display Name:" << displayName<<phone ;
            ui->label_window_name->setText(QString("Welcome %1").arg(displayName));
            // ui->fetchStudentData->setText(localId);
            getTotalStudents();
            verificationEmailSent = false; // Reset flag for this login
            cooldownActive = false;        // Reset cooldown

            // Check verification & start polling
            checkEmailVerifiedAndLogin(currentIdToken);

        } else if(obj.contains("error")) {
            QString msg = obj["error"].toObject()["message"].toString();
            ui->labelStatus->setText("Login Failed ❌ : " + msg);
        }

        reply->deleteLater();
    });
}



// ==================== Check Email Verified ====================
void MainWindow::checkEmailVerifiedAndLogin(const QString &idToken)
{
    QString url =
        "https://identitytoolkit.googleapis.com/v1/accounts:lookup"
        "?key=AIzaSyBfF_MjYORIjG8kXJMzTDnWsn0w3AneGFc";

    QNetworkRequest request;
    request.setUrl(QUrl(url));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QJsonObject json;
    json["idToken"] = idToken;

    QNetworkReply *reply = manager->post(request, QJsonDocument(json).toJson());

    connect(reply, &QNetworkReply::finished, this, [=]() {
        QByteArray response = reply->readAll();
        qDebug() << "Lookup Response:" << response;

        QJsonObject obj = QJsonDocument::fromJson(response).object();

        bool verified = false;
        if(obj.contains("users")) {
            QJsonArray users = obj["users"].toArray();
            if(!users.isEmpty()) {
                verified = users[0].toObject()["emailVerified"].toBool();
            }
        }

        if(verified) {
            ui->labelStatus->setText("Login Success ✅ Email Verified");
            fetchStudentData();

            countStudentsByBranchDynamic();
            // Switch stackedWidget pages
            ui->stackedWidget_2->setCurrentIndex(1);
            ui->stackedWidget_3->setCurrentIndex(1);

            // Stop polling
            if(pollTimer){
                pollTimer->stop();
                pollTimer->deleteLater();
                pollTimer = nullptr;
            }

            // Reset flag for next login
            verificationEmailSent = false;

        } else {
            // Only send verification email once
            if(!verificationEmailSent){
                resendVerificationEmail(idToken);
                verificationEmailSent = true;
            }

            // Start polling every 5 sec if not already started
            if(!pollTimer){
                pollTimer = new QTimer(this);
                pollTimer->setInterval(5000);
                connect(pollTimer, &QTimer::timeout, this, [=]() {
                    checkEmailVerifiedAndLogin(currentIdToken);
                });
                pollTimer->start();
            }
        }

        reply->deleteLater();
    });
}


// ==================== Resend Verification Email ====================
void MainWindow::resendVerificationEmail(const QString &idToken)
{
    if(cooldownActive) return;

    cooldownActive = true;

    QString url =
        "https://identitytoolkit.googleapis.com/v1/accounts:sendOobCode"
        "?key=AIzaSyBfF_MjYORIjG8kXJMzTDnWsn0w3AneGFc";

    QNetworkRequest request;
    request.setUrl(QUrl(url));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QJsonObject json;
    json["requestType"] = "VERIFY_EMAIL";
    json["idToken"] = idToken;

    QNetworkReply *reply = manager->post(request, QJsonDocument(json).toJson());

    connect(reply, &QNetworkReply::finished, this, [=]() mutable {
        QByteArray response = reply->readAll();
        qDebug() << "Resend Email Response:" << response;

        QJsonObject obj = QJsonDocument::fromJson(response).object();

        if(obj.contains("email")) {
            ui->labelStatus->setText("Verification email sent to " + obj["email"].toString() + " 📧");
        }
        else if(obj.contains("error")) {
            QString msg = obj["error"].toObject()["message"].toString();
            if(msg == "TOO_MANY_ATTEMPTS_TRY_LATER"){
                ui->labelStatus->setText("Too many attempts ❌ Try again later ⏳");
            } else {
                ui->labelStatus->setText("Failed to resend email ❌ : " + msg);
            }
        }

        reply->deleteLater();

        // Cooldown 1 minute
        QTimer::singleShot(60*1000, [=]() { cooldownActive = false; });
    });
}



















void MainWindow::on_pushButtonSignup_clicked()
{
    QString email = ui->lineEditEmail_2->text().trimmed();
    QString password = ui->lineEditPassword_2->text().trimmed();
    QString name = ui->lineEdit_user->text().trimmed();
    QString phone = ui->lineEdit_Phone_number->text().trimmed();
    //QString coll = ui->lineEdit_college->text().trimmed();

    if(email.isEmpty() || password.isEmpty() || name.isEmpty() || phone.isEmpty()) {
        ui->labelStatus_2->setText("All fields required ❌");
        return;
    }

    QRegularExpression regex(R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}$)");
    if(!regex.match(email).hasMatch()) {
        ui->labelStatus_2->setText("Invalid email format ❌");
        return;
    }

    QString url = "https://identitytoolkit.googleapis.com/v1/accounts:signUp?key=AIzaSyBfF_MjYORIjG8kXJMzTDnWsn0w3AneGFc";

    QNetworkRequest request{ QUrl(url) };
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QJsonObject json;
    json["displayName"] = name;
    json["email"] = email;
    json["password"] = password;
    json["phone"] = phone;
    //json["college"] = coll;
    json["returnSecureToken"] = true;

    QNetworkReply *reply = manager->post(request, QJsonDocument(json).toJson());

    connect(reply, &QNetworkReply::finished, this, [=]() {

        QByteArray response = reply->readAll();
        QJsonObject obj = QJsonDocument::fromJson(response).object();

        if(obj.contains("idToken")) {
            QString idToken = obj["idToken"].toString();
            localId = obj["localId"].toString();

            // ✅ Print user info in console
            qDebug() << "=== Signup Attempt ===";
            qDebug() << "Name:" << name;
            qDebug() << "Email:" << email;
            qDebug() << "Phone:" << phone;
            // qDebug() << "college:" << coll;
            qDebug() << "UID:" << localId;
            qDebug() << "ID Token:" << idToken;

            // -----------------------------
            // 1️⃣ Send verification email silently
            // -----------------------------
            resendVerificationEmail(idToken); // send email in background


            ui->labelStatus_2->setText("Verification email sent. Waiting for user to click link. " + email + " 📧");
            QTimer *pollTimer = new QTimer(this);
            connect(pollTimer, &QTimer::timeout, this, [=]() mutable {
                checkEmailVerifiedForSignup(idToken, pollTimer);
            });
            pollTimer->start(5000); // every 5 seconds


        } else if(obj.contains("error")) {
            QString msg = obj["error"].toObject()["message"].toString();
            ui->labelStatus_2->setText("Signup Failed ❌: " + msg);
            qDebug() << "Signup Failed:" << msg;
        }

        reply->deleteLater();
    });
}















// -----------------------------
// 2️⃣ Polling Function for Signup Email Verification
// -----------------------------
void MainWindow::checkEmailVerifiedForSignup(const QString &idToken, QTimer *timer)
{
    QString url = "https://identitytoolkit.googleapis.com/v1/accounts:lookup?key=AIzaSyBfF_MjYORIjG8kXJMzTDnWsn0w3AneGFc";

    // ✅ Correct QNetworkRequest creation
    QNetworkRequest request;
    request.setUrl(QUrl(url));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QJsonObject json;
    json["idToken"] = idToken;

    QNetworkReply *reply = manager->post(request, QJsonDocument(json).toJson());

    connect(reply, &QNetworkReply::finished, this, [=]() {
        QByteArray response = reply->readAll();
        QJsonObject obj = QJsonDocument::fromJson(response).object();

        bool verified = false;
        if(obj.contains("users")){
            QJsonArray users = obj["users"].toArray();
            if(!users.isEmpty()){
                verified = users[0].toObject()["emailVerified"].toBool();
            }
        }

        if(verified){
            if(timer) timer->stop();

            ui->labelStatus_2->setText("Account created ✅ Verification email clicked 📧");
            ui->stackedWidget_2->setCurrentIndex(1);
            ui->stackedWidget_3->setCurrentIndex(1);

            qDebug() << "User email verified! Pages switched.";
        }

        reply->deleteLater();
    });
}













void MainWindow::updateClock()
{
    //ui->label_time->setTextFormat(Qt::RichText);
    QTime systemTime = QTime::currentTime();
    QDate currentDate = QDate::currentDate();
    QString formattedTime;

    // 24h or 12h format
    if (is24HourFormat) {
        formattedTime = systemTime.toString("HH:mm:ss");
    } else {
        int hour24 = systemTime.hour();
        int hour12 = hour24 % 12;
        if (hour12 == 0) hour12 = 12;

        QString ampm = (hour24 < 12) ? "AM" : "PM";

        formattedTime = QString("%1:%2:%3 %4")
                            .arg(hour12, 2, 10, QChar('0'))
                            .arg(systemTime.minute(), 2, 10, QChar('0'))
                            .arg(systemTime.second(), 2, 10, QChar('0'))
                            .arg(ampm);
    }

    // Greeting
    QString greeting;
    int hour = systemTime.hour();

    if (hour >= 5 && hour < 12)
        greeting = "Good Morning ☀️";
    else if (hour >= 12 && hour < 17)
        greeting = "Good Afternoon 🌤️";
    else if (hour >= 17 && hour < 21)
        greeting = "Good Evening 🌇";
    else
        greeting = "Good Night 🌙";

    // Date
    formattedDate = currentDate.toString("dddd, MMMM d, yyyy");
        //ui->label_time->setText(formattedDate);
}

void MainWindow::openManageAccount()
{
    // ui->pushButton_Profile->setChecked(true);
    if (profileMenu)
        profileMenu->hide();

    ui->labelStatus->clear();
    ui->stackedWidget_3->setCurrentIndex(4);

    getUserInfoByIdToken(idToken);
}

void MainWindow::goHome()
{
    if (profileMenu)
        profileMenu->hide();
    // ui->pushButton_myday->setChecked(true);
    ui->stackedWidget_2->setCurrentIndex(0);
}

void MainWindow::updateUserProfile(const QString &idToken,
                                   const QString &newEmail,
                                   const QString &newPassword,
                                   const QString &newName)
{
    // 🔑 Firebase Web API Key
    QString url =
        "https://identitytoolkit.googleapis.com/v1/accounts:update?key=AIzaSyBfF_MjYORIjG8kXJMzTDnWsn0w3AneGFc";

    QNetworkRequest request;
    request.setUrl(QUrl(url));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QJsonObject json;
    json["idToken"] = idToken;
    json["returnSecureToken"] = true;

    // ✅ Update email if provided
    if (!newEmail.isEmpty())
        json["email"] = newEmail;

    // ✅ Update password if provided
    if (!newPassword.isEmpty())
        json["password"] = newPassword;

    // ✅ Update name (displayName)
    if (!newName.isEmpty())
        json["displayName"] = newName;

    QNetworkReply *reply =
        manager->post(request, QJsonDocument(json).toJson());

    connect(reply, &QNetworkReply::finished, this, [=]() {
        QByteArray response = reply->readAll();
        qDebug() << "Update Response:" << response;

        QJsonDocument doc = QJsonDocument::fromJson(response);
        QJsonObject obj = doc.object();

        if (obj.contains("idToken")) {
            ui->labelStatus->setText("Profile Updated Successfully ✅");

            // 🔁 New token (important)
            QString newIdToken = obj["idToken"].toString();
            qDebug() << "New idToken:" << newIdToken;

        } else if (obj.contains("error")) {
            QString errorMsg =
                obj["error"].toObject()["message"].toString();
            ui->labelStatus->setText("Update Failed ❌: " + errorMsg);
        }

        reply->deleteLater();
    });
}

void MainWindow::getUserInfoByIdToken(const QString &idToken)
{
    QString url =
        "https://identitytoolkit.googleapis.com/v1/accounts:lookup?key=AIzaSyBfF_MjYORIjG8kXJMzTDnWsn0w3AneGFc";

    // ✅ CORRECT DECLARATION
    QNetworkRequest request;
    request.setUrl(QUrl(url));
    request.setHeader(QNetworkRequest::ContentTypeHeader,
                      "application/json");

    QJsonObject json;
    json["idToken"] = idToken;

    QNetworkReply *reply =
        manager->post(request, QJsonDocument(json).toJson());

    connect(reply, &QNetworkReply::finished, this, [=]() {
        QByteArray response = reply->readAll();
        qDebug() << "User Info Response:" << response;

        QJsonDocument doc = QJsonDocument::fromJson(response);
        QJsonObject obj = doc.object();

        if (obj.contains("users")) {
            QJsonObject user = obj["users"].toArray().first().toObject();

            QString email = user["email"].toString();
            QString name  = user["displayName"].toString();


            // ui->label_window_name->setText(name);

            ui->lineEdit_up_email->setText(email);
            ui->lineEdit_up_name->setText(name);
        } else if (obj.contains("error")) {
            QString err =
                obj["error"].toObject()["message"].toString();
            qDebug() << "Error:" << err;
        }

        reply->deleteLater();
    });
}

void MainWindow::on_pushButton_update_clicked()
{

    QString Up_email = ui->lineEdit_up_email->text();
    QString Up_password = ui->lineEdit_up_password->text();
    QString Up_name = ui->lineEdit_up_name->text();

    if (Up_email.isEmpty() && Up_password.isEmpty() && Up_name.isEmpty()) {
        QMessageBox::warning(this, "Update", "Kuch bhi update nahi kiya ❌");
        return;
    }
    //ui->pushButton_Profile->setText(Up_name);
    //ui->label_window_name->setText(Up_name);
    updateUserProfile(idToken,Up_email,Up_password,Up_name);
}

void MainWindow::deleteUserAccount(const QString &idToken)
{
    QString url = "https://identitytoolkit.googleapis.com/v1/accounts:delete?key=AIzaSyBfF_MjYORIjG8kXJMzTDnWsn0w3AneGFc";

    // ✅ Correct declaration
    QNetworkRequest request;
    request.setUrl(QUrl(url));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QJsonObject json;
    json["idToken"] = idToken;

    QNetworkReply *reply = manager->post(request, QJsonDocument(json).toJson());

    connect(reply, &QNetworkReply::finished, this, [=]() {
        QByteArray response = reply->readAll();
        qDebug() << "Delete Response:" << response;

        QMessageBox::information(this, "Delete", "Account Deleted Successfully ✅");
        ui->stackedWidget_2->setCurrentIndex(0);
        reply->deleteLater();
    });
}

void MainWindow::on_pushButton_user_delete_clicked()
{
    deleteUserAccount(idToken);
}

bool Tocheckstrat=false;
void MainWindow::on_pushButton_2_clicked()
{
    ui->stackedWidget_4->setCurrentIndex(1);
    ui->window_status->setText("Admission Open");

    if(Tocheckstrat==false)
    {
        QString admin = generateRandomUpperNum(8);
        ui->lineEdit_Admission_number->setText(admin);
        ui->lineEdit_Admission_number->setDisabled(true);
        Tocheckstrat=true;
    }


    ui->comboBox_class->hide();
}



// ========================
// Validation function
// ========================
void MainWindow::setupValidation()
{
    ui->lineEdit_ex_fess->setValidator(new QIntValidator(0, 9999999, this));
    ui->lineEdit_total_month->setValidator(new QIntValidator(0, 9999999, this));
    ui->lineEdit_moth_fee->setValidator(new QIntValidator(0, 9999999, this));
    ui->lineEdit_free->setValidator(new QIntValidator(0, 9999999, this));


    QRegularExpression re("^\\d{10}$"); // exactly 10 digits
    QRegularExpressionValidator *validator = new QRegularExpressionValidator(re, this);
    ui->lineEdit_Phone->setValidator(validator);


    QRegularExpression rer("^[A-Za-z ]+$");
    QRegularExpressionValidator *validator_ap = new QRegularExpressionValidator(rer, this);
    ui->lineEdit_FullName->setValidator(validator_ap);
    ui->lineEdit_Gender->setValidator(validator_ap);
    ui->lineEdit_father->setValidator(validator_ap);
    ui->lineEdit_Mother->setValidator(validator_ap);



    ui->lineEdit_moth_fee->setStyleSheet("border: 2px solid green; border-radius: 4px;");
    ui->lineEdit_total_month->setStyleSheet("border: 2px solid green; border-radius: 4px;");
    ui->lineEdit_free->setStyleSheet("border: 2px solid green; border-radius: 4px;");

    ui->comboBox_month->setStyleSheet(
        "font: 700 11pt 'Segoe UI';"
        "border: 2px solid green;"
        "border-radius: 4px;"
        );
    ui->lineEdit_Admission_number->setStyleSheet("border: 2px solid green; border-radius: 4px;");


    ui->lineEdit_FullName->setStyleSheet("border: 2px solid red; border-radius: 4px;");
    ui->lineEdit_Gender->setStyleSheet("border: 2px solid red; border-radius: 4px;");
    ui->lineEdit_father->setStyleSheet("border: 2px solid red; border-radius: 4px;");
    ui->lineEdit_Mother->setStyleSheet("border: 2px solid red; border-radius: 4px;");



    ui->lineEdit_Branch->setStyleSheet("border: 2px solid red; border-radius: 4px;");
    ui->lineEdit_email->setStyleSheet("border: 2px solid red; border-radius: 4px;");
    ui->lineEdit_DOF->setStyleSheet("border: 2px solid red; border-radius: 4px;");
    ui->lineEdit_ex_fess->setStyleSheet("border: 2px solid red; border-radius: 4px;");
    ui->lineEdit_Phone->setStyleSheet("border: 2px solid red; border-radius: 4px;");



    connect(ui->lineEdit_FullName, &QLineEdit::textChanged, this, [this]() {
        QString text = ui->lineEdit_FullName->text().trimmed();
        bool valid = (text.length() >= 6) && QRegularExpression("^[A-Za-z ]+$").match(text).hasMatch();

        if(valid)
            ui->lineEdit_FullName->setStyleSheet("border: 2px solid green; border-radius: 4px;");
        else
            ui->lineEdit_FullName->setStyleSheet("border: 2px solid red; border-radius: 4px;");
    });



    // ✅ Lambda to validate a QLineEdit with optional regex
    auto validateField = [this](QLineEdit* field, QRegularExpression re = QRegularExpression(".+")) {
        connect(field, &QLineEdit::textChanged, this, [this, field, re]() {
            QString text = field->text().trimmed();
            if(!text.isEmpty() && re.match(text).hasMatch())
                field->setStyleSheet("border: 2px solid green; border-radius: 4px;");
            else
                field->setStyleSheet("border: 2px solid red; border-radius: 4px;");
        });
    };

    // 🔹 Full Name: letters and spaces only
    validateField(ui->lineEdit_FullName, QRegularExpression("^[A-Za-z ]+$"));

    // 🔹 Date of Birth: any non-empty string (you can add proper date regex later)
    validateField(ui->lineEdit_DOF, QRegularExpression(".+"));

    // 🔹 Gender: non-empty
    validateField(ui->lineEdit_Gender, QRegularExpression(".+"));

    // 🔹 Phone: exactly 10 digits
    validateField(ui->lineEdit_Phone, QRegularExpression("^\\d{10}$"));

    // 🔹 Email: valid email format
    validateField(ui->lineEdit_email, QRegularExpression("^[\\w\\.\\-]+@[a-zA-Z0-9\\-]+\\.[a-zA-Z]{2,}$"));

    // 🔹 Father Name: letters and spaces only
    validateField(ui->lineEdit_father, QRegularExpression("^[A-Za-z ]+$"));

    // 🔹 Mother Name: letters and spaces only
    validateField(ui->lineEdit_Mother, QRegularExpression("^[A-Za-z ]+$"));

    // 🔹 Branch: letters and spaces only
    validateField(ui->lineEdit_Branch, QRegularExpression("^[A-Za-z ]+$"));

    // 🔹 Month Fee: digits only
    validateField(ui->lineEdit_moth_fee, QRegularExpression("^\\d+$"));

    // 🔹 Total Month: digits only
    validateField(ui->lineEdit_total_month, QRegularExpression("^\\d+$"));

    // 🔹 Fee: digits only
    validateField(ui->lineEdit_free, QRegularExpression("^\\d+$"));

    // 🔹 Extra Fees: digits only
    validateField(ui->lineEdit_ex_fess, QRegularExpression("^\\d+$"));





}



void MainWindow::clearInvalidFields()
{
    // List of fields to clear
    QList<QLineEdit*> fieldsToClear = {
        ui->lineEdit_FullName,
        ui->lineEdit_Gender,
        ui->lineEdit_father,
        ui->lineEdit_Mother,
        ui->lineEdit_DOF,
        ui->lineEdit_Phone,
        ui->lineEdit_email,
        ui->lineEdit_Branch,
        ui->lineEdit_ex_fess

    };

    for(QLineEdit* field : fieldsToClear){
        if(field){
            field->clear(); // remove text
            field->setStyleSheet("border: 2px solid red; border-radius: 4px;"); // mark as empty/invalid
        }
    }

    // Optional: focus first cleared field
    if(!fieldsToClear.isEmpty())
        fieldsToClear.first()->setFocus();
    //ui->statusbar->showMessage("❌ Invalid fields cleared. Please re-enter.", 5000);
}

#include <QNetworkAccessManager>
void MainWindow::on_pushButton_Save_clicked()
{
    if(localId.isEmpty()) {
        ui->statusbar->showMessage("❌ localId खाली है!", 5000); // 5 seconds
        return;
    }

    // 🔹 Safe read from UI
    Admission     = ui->lineEdit_Admission_number ? ui->lineEdit_Admission_number->text().trimmed() : "";
    QString Full_name     = ui->lineEdit_FullName ? ui->lineEdit_FullName->text().trimmed() : "";
    QString Date_of_Birth = ui->lineEdit_DOF ? ui->lineEdit_DOF->text().trimmed() : "";
    QString Gender        = ui->lineEdit_Gender ? ui->lineEdit_Gender->text().trimmed() : "";
    QString Phone         = ui->lineEdit_Phone ? ui->lineEdit_Phone->text().trimmed() : "";
    QString Email         = ui->lineEdit_email ? ui->lineEdit_email->text().trimmed() : "";
    QString Father        = ui->lineEdit_father ? ui->lineEdit_father->text().trimmed() : "";
    QString Mother        = ui->lineEdit_Mother ? ui->lineEdit_Mother->text().trimmed() : "";
    QString Branch        = ui->lineEdit_Branch ? ui->lineEdit_Branch->text().trimmed() : "";
    QString combo_curr_index = QString::number(ui->comboBox_month->currentIndex() + 1);
    QString moth_fee  = ui->lineEdit_moth_fee ? ui->lineEdit_moth_fee->text().trimmed() : "";
    QString total_month = ui->lineEdit_total_month ? ui->lineEdit_total_month->text().trimmed() : "";
    QString fee           = ui->lineEdit_free ? ui->lineEdit_free->text().trimmed() : "";
    QString ex_fess = ui->lineEdit_ex_fess ? ui->lineEdit_ex_fess->text().trimmed() : "";

    // 🔹 Validation
    QRegularExpression emailRegex(R"((^[\w\.\-]+@[a-zA-Z0-9\-]+\.[a-zA-Z]{2,}$))");
    bool valid = true;

    QList<QLineEdit*> requiredFields = {
        ui->lineEdit_FullName, ui->lineEdit_DOF, ui->lineEdit_Gender,
        ui->lineEdit_Phone, ui->lineEdit_email, ui->lineEdit_father,
        ui->lineEdit_Mother, ui->lineEdit_Branch, ui->lineEdit_moth_fee,
        ui->lineEdit_total_month, ui->lineEdit_free
    };

    for(QLineEdit* field : requiredFields) {
        if(!field) continue;

        QString text = field->text().trimmed();

        if(text.isEmpty()) {
            // ❌ red border
            field->setStyleSheet("border: 2px solid red; border-radius: 4px;");
            valid = false;
        } else {
            // ✅ green border
            field->setStyleSheet("border: 2px solid green; border-radius: 4px;");
        }
    }
    // Email format check
    if(!emailRegex.match(Email).hasMatch()) {
        ui->lineEdit_email->setStyleSheet("border: 2px solid red; border-radius: 4px;");
        valid = false;
    }

    if(!valid) {
        ui->statusbar->showMessage("❌ Form invalid! Correct highlighted fields.", 5000); // 5 seconds
        return;
    }

    // ✅ All fields valid
    ui->statusbar->showMessage("✅ All fields valid. Saving data...", 5000);

    updateClock();
    QJsonObject studentData;
    studentData["Admission"]      = Admission;
    studentData["Full_name"]      = Full_name;
    studentData["Date_of_Birth"]  = Date_of_Birth;
    studentData["Gender"]         = Gender;
    studentData["Phone"]          = Phone;
    studentData["Email"]          = Email;
    studentData["Father"]         = Father;
    studentData["Mother"]         = Mother;
    studentData["Branch"]         = Branch.toUpper();;

    //studentData["Month_Index"]    = combo_curr_index;   // month number (1–12)
    studentData["Month_Index"]    = ui->comboBox_month->currentText();   // month number (1–12)
    studentData["Month_Fee"]      = moth_fee;
    studentData["Total_Month"]    = total_month;

    studentData["ex_fess"]         =   ex_fess;
    studentData["fee"]         =    fee + " (Fees Date : "+formattedDate + ")";

    QJsonDocument doc(studentData);
    QByteArray jsonData = doc.toJson();

    QString firebaseUrl = QString("https://task-62ac9-default-rtdb.firebaseio.com/users/%1/students.json").arg(localId);
    QUrl url(firebaseUrl);
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    // networkManager must be initialized in constructor
    QNetworkReply* reply = networkManager->post(request, jsonData);

    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        if(reply->error() == QNetworkReply::NoError){
            qDebug() << "✅ Data saved:" << reply->readAll();
            this->statusBar()->showMessage("Student record saved successfully ✔", 3000);
            // Clear all invalid fields
            clearInvalidFields();
            QString admin = generateRandomUpperNum(8);
            ui->lineEdit_Admission_number->setText(admin);
            ui->lineEdit_Admission_number->setDisabled(true);
            Tocheckstrat=false;
        } else {
            qDebug() << "❌ Error:" << reply->errorString();
            this->statusBar()->showMessage("❌ Error: " +  reply->errorString() , 3000);
        }
        reply->deleteLater();
    });



    ui->comboBox_class->addItem(Branch.toUpper());
}







// void MainWindow::fetchStudentData()
// {
//     // अगर localId खाली है तो user_int से भर दो
//     if(localId.isEmpty())
//     {

//         qDebug() << "❌ localId और user_int दोनों खाली हैं! search नहीं हो सकता।";
//         return;
//     }

//     // अब localId हमेशा available है
//     qDebug() << "🔍 Fetching data for localId:" << localId;

//     // 🔹 Firebase URL under localId
//     QString firebaseUrl = QString("https://task-62ac9-default-rtdb.firebaseio.com/users/%1/students.json").arg(localId);

//     QUrl url(firebaseUrl);
//     QNetworkRequest request(url);

//     // 🔹 Send GET request
//     QNetworkReply* reply = networkManager->get(request);

//     // 🔹 Handle response
//     connect(reply, &QNetworkReply::finished, this, [this, reply]() {
//         if(!reply) return;

//         if(reply->error() == QNetworkReply::NoError){
//             QByteArray responseData = reply->readAll();
//             qDebug() << "✅ Data fetched successfully:" << responseData;

//             // Parse JSON
//             QJsonDocument doc = QJsonDocument::fromJson(responseData);
//             if(doc.isObject()) {
//                 QJsonObject obj = doc.object();

//                 // Iterate through all students
//                 for(auto it = obj.begin(); it != obj.end(); ++it){
//                     QString key = it.key(); // auto-generated key
//                     QJsonObject student = it.value().toObject();
//                     qDebug() << "Student key:" << key;
//                     qDebug()<< "Admission : "<<student["Admission"].toString();
//                     qDebug() << "Full name:" << student["Full_name"].toString();
//                     qDebug() << "Admission:" << student["Admission"].toString();
//                     qDebug() << "Branch:" << student["Branch"].toString();
//                     ui->comboBox_class->addItems(student["Branch"].toString());
//                     qDebug()<<  "Phone : "<<student["Phone"].toString();
//                     qDebug()<< "Date_of_Birth : "<<student["Date_of_Birth"].toString();
//                     qDebug()<< "Gender : "<<student["Gender"].toString();
//                     qDebug()<< "Email : "<<student["Email"].toString();
//                     qDebug()<< "Father : "<<student["Father"].toString();
//                     qDebug()<< "Mother : "<<student["Mother"].toString();
//                     qDebug()<< "Branch : "<<student["Branch"].toString();



//                     qDebug()<< "Month_Index : "<<student["Month_Index"].toString();
//                     qDebug()<< "Month_Fee : "<<student["Month_Fee"].toString();
//                     qDebug()<< "Total_Month : "<<student["Total_Month"].toString();
//                     qDebug()<< "Fee : "<<student["fee"].toString();




//                     qDebug() << "--------------------------------";
//                 }
//             }
//         } else {
//             qDebug() << "❌ Error fetching data:" << reply->errorString();
//         }

//         reply->deleteLater();
//     });
// }




void MainWindow::fetchStudentData()
{
    if(localId.isEmpty())
    {
        qDebug() << "❌ localId खाली है!";
        return;
    }

    QString firebaseUrl = QString(
                              "https://task-62ac9-default-rtdb.firebaseio.com/users/%1/students.json"
                              ).arg(localId);

    QUrl url(firebaseUrl);

    QNetworkRequest request;
    request.setUrl(url);   // ✅ correct way

    QNetworkReply* reply = networkManager->get(request);

    connect(reply, &QNetworkReply::finished, this, [this, reply]() {

        if(reply->error() != QNetworkReply::NoError)
        {
            qDebug() << "❌ Error:" << reply->errorString();
            reply->deleteLater();
            return;
        }

        QByteArray responseData = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(responseData);

        if(!doc.isObject())
        {
            qDebug() << "❌ Invalid JSON";
            reply->deleteLater();
            return;
        }

        QJsonObject obj = doc.object();

        // 🔥 ComboBox reset
        ui->comboBox_class->clear();

        QSet<QString> branchSet;   // ✅ duplicate remove automatically

        // ================= DATA READ =================
        for(auto it = obj.begin(); it != obj.end(); ++it)
        {
            QJsonObject student = it.value().toObject();

            QString branch = student["Branch"].toString().trimmed();

            if(!branch.isEmpty())
                branchSet.insert(branch);   // unique only
        }

        // ================= UI FILL =================
        ui->comboBox_class->clear();
        ui->comboBox_class->addItem("All");   // 🔥 First item

        for(const QString &b : branchSet)
        {
            ui->comboBox_class->addItem(b);
        }

        // 🔥 Default selection
        ui->comboBox_class->setCurrentText("All");
        qDebug() << "✅ Branch loaded in comboBox_class:" << branchSet.values();

        reply->deleteLater();
    });
}


#include <QRandomGenerator>
QString MainWindow::generateRandomUpperNum(int length)
{
    const QString chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    QString result;

    for(int i = 0; i < length; ++i)
    {
        int index = QRandomGenerator::global()->bounded(chars.length());
        result.append(chars[index]);
    }
    return result;
}





// void MainWindow::fetchStudentDataUI()
// {
//     if(localId.isEmpty())
//     {
//         qDebug() << "❌ localId खाली है!";
//         return;
//     }

//     QString selectedClass = ui->comboBox_class->currentText().trimmed(); // 🔥 selected value

//     QString firebaseUrl = QString(
//                               "https://task-62ac9-default-rtdb.firebaseio.com/users/%1/students.json"
//                               ).arg(localId);

//     QUrl url(firebaseUrl);
//     QNetworkRequest request(url);
//     QNetworkReply* reply = networkManager->get(request);

//     connect(reply, &QNetworkReply::finished, this, [this, reply, selectedClass]() {

//         if(reply->error() != QNetworkReply::NoError)
//         {
//             qDebug() << "❌ Error:" << reply->errorString();
//             reply->deleteLater();
//             return;
//         }

//         QByteArray responseData = reply->readAll();
//         QJsonDocument doc = QJsonDocument::fromJson(responseData);

//         if(!doc.isObject())
//         {
//             qDebug() << "❌ Invalid JSON";
//             reply->deleteLater();
//             return;
//         }

//         QJsonObject obj = doc.object();

//         // ================= UI RESET =================
//         ui->tableWidget_Students->clear();
//         ui->tableWidget_Students->setRowCount(0);
//         ui->tableWidget_Students->setColumnCount(15);

//         QStringList headers;
//         headers << "S.No" << "Key" << "Full Name" << "Admission" << "Branch"
//                 << "Phone" << "DOB" << "Gender" << "Email" << "Father"
//                 << "Mother" << "Month Index" << "Month Fee" << "Total Month" <<"Exam fees"<< "Fee";
//         ui->tableWidget_Students->setHorizontalHeaderLabels(headers);

//         int row = 0;
//         int sno = 1;

//         // ================= DATA + FILTER =================
//         for(auto it = obj.begin(); it != obj.end(); ++it)
//         {
//             QString key = it.key();
//             QJsonObject student = it.value().toObject();

//             QString branch = student["Branch"].toString().trimmed();

//             // 🔥 FILTER LOGIC
//             if(selectedClass != "All" && branch != selectedClass)
//                 continue;   // skip non-matching class

//             ui->tableWidget_Students->insertRow(row);

//             ui->tableWidget_Students->setItem(row, 0, new QTableWidgetItem(QString::number(sno)));
//             ui->tableWidget_Students->setItem(row, 1, new QTableWidgetItem(key));
//             ui->tableWidget_Students->setItem(row, 2, new QTableWidgetItem(student["Full_name"].toString()));
//             ui->tableWidget_Students->setItem(row, 3, new QTableWidgetItem(student["Admission"].toString()));
//             ui->tableWidget_Students->setItem(row, 4, new QTableWidgetItem(branch));
//             ui->tableWidget_Students->setItem(row, 5, new QTableWidgetItem(student["Phone"].toString()));
//             ui->tableWidget_Students->setItem(row, 6, new QTableWidgetItem(student["Date_of_Birth"].toString()));
//             ui->tableWidget_Students->setItem(row, 7, new QTableWidgetItem(student["Gender"].toString()));
//             ui->tableWidget_Students->setItem(row, 8, new QTableWidgetItem(student["Email"].toString()));
//             ui->tableWidget_Students->setItem(row, 9, new QTableWidgetItem(student["Father"].toString()));
//             ui->tableWidget_Students->setItem(row,10, new QTableWidgetItem(student["Mother"].toString()));
//             ui->tableWidget_Students->setItem(row,11, new QTableWidgetItem(student["Month_Index"].toString()));
//             ui->tableWidget_Students->setItem(row,12, new QTableWidgetItem(student["Month_Fee"].toString()));
//             ui->tableWidget_Students->setItem(row,13, new QTableWidgetItem(student["Total_Month"].toString()));
//             ui->tableWidget_Students->setItem(row,14, new QTableWidgetItem(student["ex_fess"].toString()));
//             ui->tableWidget_Students->setItem(row,15, new QTableWidgetItem(student["fee"].toString()));

//             row++;
//             sno++;
//         }

//         reply->deleteLater();
//     });
// }


void MainWindow::fetchStudentDataUI()
{
    if(localId.isEmpty())
    {
        qDebug() << "❌ localId खाली है!";
        return;
    }

    QString selectedClass = ui->comboBox_class->currentText().trimmed();

    QString firebaseUrl = QString(
                              "https://task-62ac9-default-rtdb.firebaseio.com/users/%1/students.json"
                              ).arg(localId);

    QUrl url(firebaseUrl);
    QNetworkRequest request(url);
    QNetworkReply* reply = networkManager->get(request);

    connect(reply, &QNetworkReply::finished, this, [this, reply, selectedClass]() {

        if(reply->error() != QNetworkReply::NoError)
        {
            qDebug() << "❌ Error:" << reply->errorString();
            reply->deleteLater();
            return;
        }

        QByteArray responseData = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(responseData);

        if(!doc.isObject())
        {
            qDebug() << "❌ Invalid JSON";
            reply->deleteLater();
            return;
        }

        QJsonObject obj = doc.object();

        // ================= UI RESET =================
        ui->tableWidget_Students->clear();
        ui->tableWidget_Students->setRowCount(0);
        ui->tableWidget_Students->setColumnCount(16); // 16 columns for all fields

        QStringList headers;
        headers << "S.No" << "Student key" << "Full Name" << "Admission" << "Branch"
                << "Phone" << "DOB" << "Gender" << "Email" << "Father"
                << "Mother" << "Month Name" << "Month Fee" << "Total Month" <<"Exam fees"<< "Fee";
        ui->tableWidget_Students->setHorizontalHeaderLabels(headers);


        ui->tableWidget_Students->horizontalHeader()->setStyleSheet(
            "QHeaderView::section {"
            "color: #000000;"          // black text
            "background-color: #F2F2F2;" // light bg
            "padding: 6px;"
            "font-weight: bold;"
            "border: 1px solid #D0D0D0;"
            "}"
            );
        int row = 0;
        int sno = 1;

        // ================= DATA + FILTER =================
        for(auto it = obj.begin(); it != obj.end(); ++it)
        {
            QString key = it.key();
            QJsonObject student = it.value().toObject();

            QString branch = student["Branch"].toString().trimmed();

            // 🔥 FILTER LOGIC
            if(selectedClass != "All" && branch != selectedClass)
                continue;   // skip non-matching class

            ui->tableWidget_Students->insertRow(row);

            // ui->tableWidget_Students->setItem(row, 0, new QTableWidgetItem(QString::number(sno)));
            // ui->tableWidget_Students->setItem(row, 0, new QTableWidgetItem(key));
            // ui->tableWidget_Students->setItem(row, 1, new QTableWidgetItem(student["Full_name"].toString()));
            // ui->tableWidget_Students->setItem(row, 2, new QTableWidgetItem(student["Admission"].toString()));
            // ui->tableWidget_Students->setItem(row, 3, new QTableWidgetItem(branch));
            // ui->tableWidget_Students->setItem(row, 4, new QTableWidgetItem(student["Phone"].toString()));
            // ui->tableWidget_Students->setItem(row, 5, new QTableWidgetItem(student["Date_of_Birth"].toString()));
            // ui->tableWidget_Students->setItem(row, 6, new QTableWidgetItem(student["Gender"].toString()));
            // ui->tableWidget_Students->setItem(row, 7, new QTableWidgetItem(student["Email"].toString()));
            // ui->tableWidget_Students->setItem(row, 8, new QTableWidgetItem(student["Father"].toString()));
            // ui->tableWidget_Students->setItem(row,9, new QTableWidgetItem(student["Mother"].toString()));
            // ui->tableWidget_Students->setItem(row,10, new QTableWidgetItem(student["Month_Index"].toString()));
            // ui->tableWidget_Students->setItem(row,11, new QTableWidgetItem(student["Month_Fee"].toString()));
            // //ui->tableWidget_Students->setItem(row,13, new QTableWidgetItem(student["Total_Month"].toString()+1));
            // ui->tableWidget_Students->setItem(row, 12,
            //                                   new QTableWidgetItem(QString::number(student["Total_Month"].toString().toInt() + 1)));
            // ui->tableWidget_Students->setItem(row,13, new QTableWidgetItem(student["ex_fess"].toString()));
            // ui->tableWidget_Students->setItem(row,14, new QTableWidgetItem(student["fee"].toString()));


            ui->tableWidget_Students->setItem(row, 0, new QTableWidgetItem(QString::number(sno)));   // S.No
            ui->tableWidget_Students->setItem(row, 1, new QTableWidgetItem(key));                    // StudentKey
            ui->tableWidget_Students->setItem(row, 2, new QTableWidgetItem(student["Full_name"].toString()));
            ui->tableWidget_Students->setItem(row, 3, new QTableWidgetItem(student["Admission"].toString()));
            ui->tableWidget_Students->setItem(row, 4, new QTableWidgetItem(branch));
            ui->tableWidget_Students->setItem(row, 5, new QTableWidgetItem(student["Phone"].toString()));
            ui->tableWidget_Students->setItem(row, 6, new QTableWidgetItem(student["Date_of_Birth"].toString()));
            ui->tableWidget_Students->setItem(row, 7, new QTableWidgetItem(student["Gender"].toString()));
            ui->tableWidget_Students->setItem(row, 8, new QTableWidgetItem(student["Email"].toString()));
            ui->tableWidget_Students->setItem(row, 9, new QTableWidgetItem(student["Father"].toString()));
            ui->tableWidget_Students->setItem(row,10, new QTableWidgetItem(student["Mother"].toString()));
            ui->tableWidget_Students->setItem(row,11, new QTableWidgetItem(student["Month_Index"].toString()));
            ui->tableWidget_Students->setItem(row,12, new QTableWidgetItem(student["Month_Fee"].toString()));

            // ✅ Total_Month + 1 (correct int logic)
            int totalMonth = student["Total_Month"].toString().toInt();
            ui->tableWidget_Students->setItem(
                row, 13,
                new QTableWidgetItem(QString::number(totalMonth + 1))
                );

            ui->tableWidget_Students->setItem(row,14, new QTableWidgetItem(student["ex_fess"].toString()));
            ui->tableWidget_Students->setItem(row,15, new QTableWidgetItem(student["fee"].toString()));



            row++;
            sno++;
        }

        reply->deleteLater();
    });
}









// void MainWindow::searchStudentData(QString studentKey, std::function<void(bool)> callback)
// {
//     if(studentKey.isEmpty() || localId.isEmpty()){
//         callback(false);
//         return;
//     }

//     QString firebaseUrl = QString(
//                               "https://task-62ac9-default-rtdb.firebaseio.com/users/%1/students/%2.json"
//                               ).arg(localId, studentKey);

//     QNetworkRequest request{ QUrl(firebaseUrl) };
//     QNetworkReply* reply = networkManager->get(request);

//     connect(reply, &QNetworkReply::finished, this, [=]() {

//         if(reply->error() != QNetworkReply::NoError){
//             qDebug() << "❌ Firebase Error:" << reply->errorString();
//             reply->deleteLater();
//             callback(false);
//             return;
//         }

//         QByteArray responseData = reply->readAll();
//         QJsonDocument doc = QJsonDocument::fromJson(responseData);

//         if(!doc.isObject()){
//             qDebug() << "❌ Invalid JSON";
//             reply->deleteLater();
//             callback(false);
//             return;
//         }

//         QJsonObject student = doc.object();

//         if(student.isEmpty()){
//             qDebug() << "❌ Data not found in Firebase";
//             reply->deleteLater();
//             callback(false);
//             return;
//         }

//         // ================= UI UPDATE =================
//         ui->tableWidget_Students->clear();
//         ui->tableWidget_Students->setRowCount(1);
//         ui->tableWidget_Students->setColumnCount(15);  // 15 columns for all fields

//         QStringList headers = {
//             "StudentKey","Admission","Full_name","Branch","Phone",
//             "Date_of_Birth","Gender","Email","Father","Mother",
//             "Month_Index","Month_Fee","Total_Month","Exam fees","Total Fee"
//         };
//         ui->tableWidget_Students->setHorizontalHeaderLabels(headers);

//         int row = 0, col = 0;
//         auto setItem = [&](const QString &text){
//             QTableWidgetItem *item = new QTableWidgetItem(text);
//             item->setTextAlignment(Qt::AlignCenter);
//             ui->tableWidget_Students->setItem(row, col++, item);
//         };

//         // Set fields
//         setItem(studentKey);
//         setItem(student["Admission"].toString());
//         setItem(student["Full_name"].toString());
//         setItem(student["Branch"].toString());
//         setItem(student["Phone"].toString());
//         setItem(student["Date_of_Birth"].toString());
//         setItem(student["Gender"].toString());
//         setItem(student["Email"].toString());
//         setItem(student["Father"].toString());
//         setItem(student["Mother"].toString());
//         setItem(student["Month_Index"].toString());
//         setItem(student["Month_Fee"].toString());
//         setItem(student["Total_Month"].toString());
//         setItem(student["ex_fess"].toString());
//         setItem(student["fee"].toString());

//         // 🔹 Calculate total fee = (Month_Fee × Total_Month) + Exam Fee
//         // int monthFee = student["Month_Fee"].toInt();
//         // int totalMonths = student["Total_Month"].toInt();
//         // int examFee = student["ex_fess"].toInt();
//         // int totalFee = (monthFee * totalMonths) + examFee;

//         //setItem("fee"QString::number(totalFee));
//         //setItem("fee: " + QString::number(totalFee));

//         reply->deleteLater();
//         callback(true);   // SUCCESS
//     });
// }




void MainWindow::searchStudentData(QString searchValue, std::function<void(bool)> callback)
{
    if(searchValue.isEmpty() || localId.isEmpty()){
        callback(false);
        return;
    }

    // 🔹 First try as studentKey
    QString directUrl = QString(
                            "https://task-62ac9-default-rtdb.firebaseio.com/users/%1/students/%2.json"
                            ).arg(localId, searchValue);

    QNetworkRequest request{ QUrl(directUrl) };
    QNetworkReply* reply = networkManager->get(request);

    connect(reply, &QNetworkReply::finished, this, [=]() {

        // ---------- CASE 1: Found by studentKey ----------
        if(reply->error() == QNetworkReply::NoError){

            QByteArray responseData = reply->readAll();
            QJsonDocument doc = QJsonDocument::fromJson(responseData);

            if(doc.isObject()){
                QJsonObject student = doc.object();

                if(!student.isEmpty()){
                    // ✅ Found directly
                    showStudentInTable(searchValue, student);
                    reply->deleteLater();
                    callback(true);
                    return;
                }
            }
        }

        reply->deleteLater();  // cleanup first reply

        // ---------- CASE 2: Search by Admission ----------
        QString listUrl = QString(
                              "https://task-62ac9-default-rtdb.firebaseio.com/users/%1/students.json"
                              ).arg(localId);

        QNetworkRequest listRequest{ QUrl(listUrl) };
        QNetworkReply* listReply = networkManager->get(listRequest);

        connect(listReply, &QNetworkReply::finished, this, [=]() {

            if(listReply->error() != QNetworkReply::NoError){
                qDebug() << "❌ Firebase Error:" << listReply->errorString();
                listReply->deleteLater();
                callback(false);
                return;
            }

            QByteArray data = listReply->readAll();
            QJsonDocument doc = QJsonDocument::fromJson(data);

            if(!doc.isObject()){
                listReply->deleteLater();
                callback(false);
                return;
            }

            QJsonObject allStudents = doc.object();

            // 🔍 Loop all students
            for(auto it = allStudents.begin(); it != allStudents.end(); ++it){

                QString studentKey = it.key();
                QJsonObject student = it.value().toObject();

                QString admission = student["Admission"].toString();

                if(admission == searchValue){
                    // ✅ Found by Admission
                    showStudentInTable(studentKey, student);
                    listReply->deleteLater();
                    callback(true);
                    return;
                }
            }

            // ❌ Not found in both
            qDebug() << "❌ Student not found by key or admission";
            listReply->deleteLater();
            callback(false);
        });
    });
}


void MainWindow::showStudentInTable(const QString &studentKey, const QJsonObject &student)
{
    ui->tableWidget_Students->clear();
    ui->tableWidget_Students->setRowCount(1);
    ui->tableWidget_Students->setColumnCount(15);

    QStringList headers = {
        "StudentKey","Admission","Full_name","Branch","Phone",
        "Date_of_Birth","Gender","Email","Father","Mother",
        "Month_Index","Month_Fee","Total_Month","Exam fees","Total Fee"
    };
    ui->tableWidget_Students->setHorizontalHeaderLabels(headers);

    int row = 0, col = 0;
    auto setItem = [&](const QString &text){
        QTableWidgetItem *item = new QTableWidgetItem(text);
        item->setTextAlignment(Qt::AlignCenter);
        ui->tableWidget_Students->setItem(row, col++, item);
    };

    setItem(studentKey);
    setItem(student["Admission"].toString());
    setItem(student["Full_name"].toString());
    setItem(student["Branch"].toString());
    setItem(student["Phone"].toString());
    setItem(student["Date_of_Birth"].toString());
    setItem(student["Gender"].toString());
    setItem(student["Email"].toString());
    setItem(student["Father"].toString());
    setItem(student["Mother"].toString());
    setItem(student["Month_Index"].toString());
    setItem(student["Month_Fee"].toString());
    setItem(student["Total_Month"].toString());
    setItem(student["ex_fess"].toString());
    setItem(student["fee"].toString());
}












void MainWindow::deleteStudentByKey(const QString &studentKey)
{
    if(localId.isEmpty())
    {
        qDebug() << "❌ localId empty!";
        return;
    }

    if(studentKey.isEmpty())
    {
        qDebug() << "❌ studentKey empty!";
        return;
    }

    // 🔥 Firebase delete URL
    QString firebaseUrl = QString(
                              "https://task-62ac9-default-rtdb.firebaseio.com/users/%1/students/%2.json"
                              ).arg(localId, studentKey);

    QUrl url(firebaseUrl);

    QNetworkRequest request;
    request.setUrl(url);   // ✅ correct

    QNetworkReply* reply = networkManager->deleteResource(request);

    connect(reply, &QNetworkReply::finished, this, [this, reply, studentKey]() {

        if(reply->error() == QNetworkReply::NoError)
        {
            qDebug() << "✅ Student deleted successfully!";
            qDebug() << "Deleted studentKey:" << studentKey;

            ui->statusbar->showMessage("✅ Student deleted successfully!" + studentKey, 3000);
            // 🔥 Optional: UI refresh
            fetchStudentDataUI();   // table reload
        }
        else
        {
            qDebug() << "❌ Delete failed:" << reply->errorString();
        }

        reply->deleteLater();
    });
}


void MainWindow::deleteAllStudents()
{
    if(localId.isEmpty())
    {
        qDebug() << "❌ localId empty!";
        ui->statusbar->showMessage("❌ User not logged in", 3000);
        return;
    }

    QString firebaseUrl = QString(
                              "https://task-62ac9-default-rtdb.firebaseio.com/users/%1/students.json"
                              ).arg(localId);

    QUrl url(firebaseUrl);

    QNetworkRequest request;
    request.setUrl(url);

    QNetworkReply* reply = networkManager->deleteResource(request);

    connect(reply, &QNetworkReply::finished, this, [this, reply]() {

        if(reply->error() == QNetworkReply::NoError)
        {
            qDebug() << "🔥 ALL students deleted successfully!";

            fetchStudentDataUI();   // refresh table

            ui->statusbar->showMessage("✅ All students deleted successfully!", 4000);
        }
        else
        {
            qDebug() << "❌ Delete all failed:" << reply->errorString();
            ui->statusbar->showMessage("❌ Delete failed!", 4000);
        }

        reply->deleteLater();
    });
}









void MainWindow::onTotalMonthChanged(const QString &text)
{
    if(text.isEmpty())
    {
        qDebug() << "⚠️ User input empty";
        return;
    }

    qDebug() << "🟢 User Entered Value:" << text;


    bool ok;
    int value = text.toInt(&ok);
    if(ok){
        qDebug() << "🔢 Integer Value =" << value;
        ui->comboBox_month->setCurrentIndex(value-1);
        on_pushButton_Calc_clicked();
    }
    else
        qDebug() << "❌ Not a valid number!";
}




void MainWindow::onTotalMonthChangedFRDD(const QString &text)
{
    if(text.isEmpty())
    {
        qDebug() << "⚠️ User input empty";
        return;
    }

    qDebug() << "🟢 User Entered Value:" << text;




    int moth =  ui->lineEdit_moth_fee->text().toInt(); /// mom

    int mo  = ui->lineEdit_total_month->text().toInt();

    int cal = (moth*mo)+ui->lineEdit_ex_fess->text().toInt();

    // Add and update
    ui->lineEdit_free->setText(QString::number(cal));

}












void MainWindow::on_pushButton_Calc_clicked()
{
    QString monthStr = ui->lineEdit_total_month->text().trimmed();
    QString fee = ui->lineEdit_moth_fee->text();


    if(monthStr.isEmpty()){
        qDebug() << "❌ Total month empty!";
        return;
    }

    int totalMonth = monthStr.toInt();
    int totalfee = fee.toInt();

    qDebug() << "✅ Total Month =" << totalMonth;

    // Example logic
    int feesPerMonth = totalfee;
    int totalFees = totalMonth * feesPerMonth;

    ui->lineEdit_free->setText(QString::number(totalFees));
    qDebug() << "💰 Total Fees =" << totalFees;
}


void MainWindow::printMonthIndex(int index)
{
    qDebug() << "Current Index:" << index;
    qDebug() << "Month Name:" << ui->comboBox_month->itemText(index);

    int monthNumber = index + 1;   // 🔥 0-based → 1-based
    ui->lineEdit_total_month->setText(QString::number(monthNumber));
    on_pushButton_Calc_clicked();
}

void MainWindow::printMonthIndexFees(int index)
{
    // 🔹 Convert 0-based index to 1-based month number
    int monthNumber = index + 1;

    ui->lineEdit_total_moth->setText(QString::number(monthNumber));

    int exfess = ui->lineEdit_exam_fees->text().toInt();

    // // 🔹 Get total fees string (e.g., "3000 (Fees Date : ...)")
    QString totalFeesStr = ui->lineEdit_fees_total_yeas_fess->text();

    // // 🔹 Extract only the numeric part at the start
    QString feeStr = totalFeesStr.split(' ').first();  // "3000"
    int fee = feeStr.toInt();                          // Convert to int

    // // 🔹 Optional: multiply by month number (if total is per month)
    int totalForMonths = fee * monthNumber ;

    // // 🔹 Display in lineEdit_total
    ui->lineEdit_total->setText(QString::number(totalForMonths + exfess));
}

void MainWindow::on_pushButton_search_clicked()
{
    ui->fetchStudentData->setFocus();
    QString user_input = ui->fetchStudentData->text().trimmed();
    ui->comboBox_class->hide();
    ui->window_status->setText("Search");
    if(user_input.isEmpty()) {
        ui->statusbar->showMessage("❌ Input field is empty!", 3000);
        ui->fetchStudentData->setStyleSheet("border:2px solid red;");
        return;
    }

    searchStudentData(user_input, [=](bool success){

        if(!success){
            ui->statusbar->showMessage("❌ Data not found", 3000);
            ui->fetchStudentData->setStyleSheet("border:2px solid red;");
            return;
        }

        ui->statusbar->showMessage("✅ Student data fetched successfully", 3000);
        ui->stackedWidget_4->setCurrentIndex(3);
    });
}




void MainWindow::getTotalStudents()
{
    if(localId.isEmpty()){
        qDebug() << "❌ localId empty hai!";
        return;
    }

    // 🔹 Firebase URL
    QString firebaseUrl = QString(
                              "https://task-62ac9-default-rtdb.firebaseio.com/users/%1/students.json"
                              ).arg(localId);

    QNetworkRequest request{ QUrl(firebaseUrl) };

    QNetworkReply* reply = networkManager->get(request);

    connect(reply, &QNetworkReply::finished, this, [=]() {

        if(reply->error() != QNetworkReply::NoError){
            qDebug() << "❌ Firebase Error:" << reply->errorString();
            reply->deleteLater();
            return;
        }

        QByteArray responseData = reply->readAll();

        QJsonDocument doc = QJsonDocument::fromJson(responseData);

        // 🔴 No students
        if(doc.isNull() || !doc.isObject()){
            qDebug() << "👥 Total Students: 0";
            ui->label_total_st->setText("📊 Total Students " + QString::number(0));
            reply->deleteLater();
            return;
        }

        QJsonObject obj = doc.object();

        int totalStudents = obj.keys().size();  // 🔥 count keys

        qDebug() << "👥 Total Students =" << totalStudents;
        ui->label_total_st->setText(
            "<div style='text-align:center;'>"
            "📊 Total Students<br>"
            "<b>" + QString::number(totalStudents) + "</b>"
                                               "</div>"
            );

        // Center the QLabel itself (optional if layout already centers it)
        ui->label_total_st->setAlignment(Qt::AlignCenter);
        // ui->label_total_st->setText("Total Students \n                  " + QString::number(totalStudents));
        // ✅ UI show (optional)
        // ui->labelTotalStudents->setText(QString::number(totalStudents));

        reply->deleteLater();
    });
}







void MainWindow::on_pushButton_Show_clicked()
{
    ui->stackedWidget_4->setCurrentIndex(3);

    // ✅ Page switch
    //  ui->stackedWidget_4->setCurrentIndex(3);
    ui->window_status->setText("Show All Students Data");
    ui->comboBox_class->show();
    fetchStudentDataUI();
}


void MainWindow::on_pushButton_4_clicked()
{
    ui->stackedWidget_4->setCurrentIndex(0);
    ui->window_status->setText("Dashboard");
    ui->comboBox_class->hide();
    fetchStudentData();
    getTotalStudents();
    countStudentsByBranchDynamic();

}


void MainWindow::on_pushButton_Delete_clicked()
{
    QString item = ui->fetchStudentData->text().trimmed();
    ui->window_status->setText("Delete");
    if(item.isEmpty()){
        ui->statusbar->showMessage("❌ No Student ID to delete", 3000);
        ui->fetchStudentData->setStyleSheet("border:2px solid red;");
        return;
    }

    // 🧾 Step 1: Pehle data fetch/show

    searchStudentData(item, [=](bool success){

        if(!success){
            ui->statusbar->showMessage("❌ Data not found", 3000);
            ui->fetchStudentData->setStyleSheet("border:2px solid red;");
            return;
        }

        // ✅ Data show ho gaya table me
        ui->statusbar->showMessage("⚠️ Student found", 2000);

        // 🛑 Step 2: Confirmation dialog
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(
            this,
            "Confirm Delete",
            "⚠️ Are you sure you want to delete this student?\nThis action cannot be undone.",
            QMessageBox::Yes | QMessageBox::No
            );

        // ❌ User said NO
        if(reply == QMessageBox::No){
            ui->statusbar->showMessage("❎ Delete cancelled", 3000);
            return;
        }
        ui->stackedWidget_4->setCurrentIndex(3);
        // ✅ User said YES → Delete
        deleteStudentByKey(item);

        ui->fetchStudentData->clear();
        ui->statusbar->showMessage("🗑️ Student " + item + " deleted successfully", 3000);

        // 🔄 UI refresh
        fetchStudentDataUI();
        // ui->stackedWidget_4->setCurrentIndex(3);
    });
}


void MainWindow::on_pushButton_close_clicked()
{
    ui->fetchStudentData->setFocus();
    // 🔍 Check runtime data
    if(ui->fetchStudentData->text().trimmed().isEmpty())
    {
        // ❌ Empty hai → kuch bhi mat karo (no page switch)
        return;
    }

    // ✅ Data hai → clear + disable
    ui->fetchStudentData->clear();
    ui->pushButton_close->setEnabled(false);
    ui->pushButton_Delete->setEnabled(false);

    // on_pushButton_Show_clicked();



    // Optional refresh
    fetchStudentData();
}





// void MainWindow::countStudentsByBranchDynamic()
// {
//     qDebug() << "countStudentsByBranchDynamic";

//     if(localId.isEmpty()){
//         qDebug() << "❌ localId empty!";
//         return;
//     }

//     // 🔹 Firebase URL
//     QString firebaseUrl = QString(
//                               "https://task-62ac9-default-rtdb.firebaseio.com/users/%1/students.json"
//                               ).arg(localId);

//     QNetworkRequest request{ QUrl(firebaseUrl) };
//     QNetworkReply* reply = networkManager->get(request);

//     connect(reply, &QNetworkReply::finished, this, [=]() {

//         if(reply->error() != QNetworkReply::NoError){
//             qDebug() << "❌ Firebase Error:" << reply->errorString();
//             reply->deleteLater();
//             return;
//         }

//         QByteArray responseData = reply->readAll();
//         QJsonDocument doc = QJsonDocument::fromJson(responseData);

//         if(doc.isNull() || !doc.isObject()){
//             qDebug() << "👥 No students data";
//             reply->deleteLater();
//             return;
//         }

//         QJsonObject studentsObj = doc.object();

//         // 🔹 Branch summary struct
//         struct FeeSummary {
//             int totalStudents = 0;
//             int fullyPaidStudents = 0;
//             double totalPaid = 0;
//             double totalPending = 0;
//             int exam_fees=0;
//         };

//         QMap<QString, FeeSummary> branchSummary;



//         for(const QString &key : studentsObj.keys())
//         {
//             QJsonObject studentObj = studentsObj.value(key).toObject();

//             QString branch = studentObj.value("Branch").toString().trimmed();
//             if(branch.isEmpty()) branch = "Unknown";

//             int monthFee   = studentObj.value("Month_Fee").toString().toInt();
//             int totalMonth = studentObj.value("Total_Month").toString().toInt();
//             int exx_fess   = studentObj.value("ex_fess").toString().toInt();
//             int totalPaid  = studentObj.value("fee").toString().toInt();

//             // ✅ Correct expected total
//             int expectedTotal = (monthFee * totalMonth) + exx_fess;

//             // ✅ Pending never negative
//             int pending = expectedTotal - totalPaid;
//             if(pending < 0) pending = 0;

//             FeeSummary &fs = branchSummary[branch];
//             fs.totalStudents++;

//             fs.totalPaid   += totalPaid;
//             fs.totalPending += pending;
//             fs.exam_fees   += exx_fess;

//             // ✅ Fully paid logic
//             if(totalPaid >= expectedTotal)
//                 fs.fullyPaidStudents++;
//         }



//         // 🔹 UI container inside listView
//         ui->listView->show();

//         QScrollArea *scrollArea = qobject_cast<QScrollArea*>(ui->listView->findChild<QScrollArea*>("scrollArea"));
//         QWidget *container = nullptr;
//         QVBoxLayout *layout = nullptr;

//         if(!scrollArea){
//             scrollArea = new QScrollArea(ui->listView);
//             scrollArea->setObjectName("scrollArea");
//             scrollArea->setWidgetResizable(true);
//             scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
//             scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
//             scrollArea->setFrameShape(QFrame::NoFrame);

//             container = new QWidget();
//             layout = new QVBoxLayout(container);
//             layout->setSpacing(10);
//             layout->setContentsMargins(5,5,5,5);

//             scrollArea->setWidget(container);

//             QVBoxLayout *frameLayout = new QVBoxLayout(ui->listView);
//             frameLayout->addWidget(scrollArea);
//             frameLayout->setContentsMargins(0,0,0,0);
//         } else {
//             container = scrollArea->widget();
//             layout = qobject_cast<QVBoxLayout*>(container->layout());

//             // Clear old labels
//             QLayoutItem *child;
//             while((child = layout->takeAt(0)) != nullptr){
//                 if(child->widget()) child->widget()->deleteLater();
//                 delete child;
//             }
//         }

//         // 🔹 Add dynamic labels per branch
//         // Add dynamic labels per branch
//         for(auto it = branchSummary.begin(); it != branchSummary.end(); ++it)
//         {
//             const FeeSummary &fs = it.value();
//             QLabel *label = new QLabel(container);

//             label->setTextFormat(Qt::RichText);    // Important for HTML
//             label->setAlignment(Qt::AlignCenter);
//             label->setWordWrap(true);              // allow multi-line  //   //  //studentData["ex_fess"]         =   ex_fess;

//             label->setText(
//                 "<div style='text-align:center; font-size:14px;'>"
//                 "<b style='font-size:16px; color:black;'>Class: " + it.key() + "</b><br>"
//                              "<span style='color:darkgreen;'>Total Students: " + QString::number(fs.totalStudents) + "</span><br>"
//                                                       "<span style='color:purple;'>Total Fees (Expected): " + QString::number(fs.totalStudents * fs.totalPaid + fs.totalPending) + "</span><br>"
//                                                                                        "<span style='color:blue;'>Fully Paid Students: " + QString::number(fs.fullyPaidStudents) + "</span><br>"
//                                                           "<span style='color:orange;'>Total Paid: " + QString::number(fs.totalPaid) + "</span><br>"
//                                                   "<span style='color:red;'>Exam fess: " + QString::number(fs.exam_fees) + "</span><br>"
//                                                   "<span style='color:red;'>Pending Amount: " + QString::number(fs.totalPending) + "</span>"
//                                                      "</div>"
//                 );

//             // 🔹 Ensure label has proper size
//             label->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
//             label->setMinimumHeight(80);  // enough for multi-line text
//             label->setStyleSheet(
//                 "border:1px solid #ccc;"
//                 "border-radius:8px;"
//                 "padding:8px;"
//                 "background:#f8f9fa;"
//                 );

//             layout->addWidget(label);
//         }

//         layout->addStretch(); // push labels to top
//         reply->deleteLater();
//     });
// }





void MainWindow::countStudentsByBranchDynamic()
{
    qDebug() << "countStudentsByBranchDynamic";

    if(localId.isEmpty()){
        qDebug() << "❌ localId empty!";
        return;
    }

    // 🔹 Firebase URL
    QString firebaseUrl = QString(
                              "https://task-62ac9-default-rtdb.firebaseio.com/users/%1/students.json"
                              ).arg(localId);

    // ✅ Correct QNetworkRequest creation (no compile error)
    QNetworkRequest request{ QUrl(firebaseUrl) };
    QNetworkReply* reply = networkManager->get(request);

    connect(reply, &QNetworkReply::finished, this, [=]() {

        if(reply->error() != QNetworkReply::NoError){
            qDebug() << "❌ Firebase Error:" << reply->errorString();
            reply->deleteLater();
            return;
        }

        QByteArray responseData = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(responseData);

        if(doc.isNull() || !doc.isObject()){
            qDebug() << "👥 No students data";
            reply->deleteLater();
            return;
        }

        QJsonObject studentsObj = doc.object();

        // 🔹 Branch summary struct
        struct FeeSummary {
            int totalStudents = 0;
            int fullyPaidStudents = 0;
            double totalPaid = 0;
            double totalPending = 0;
            double exam_fees = 0;
        };

        QMap<QString, FeeSummary> branchSummary;

        // 🔹 Process students
        for(const QString &key : studentsObj.keys())
        {
            QJsonObject studentObj = studentsObj.value(key).toObject();

            QString branch = studentObj.value("Branch").toString().trimmed();
            if(branch.isEmpty()) branch = "Unknown";

            int monthFee   = studentObj.value("Month_Fee").toString().toInt();
            int totalMonth = studentObj.value("Total_Month").toString().toInt();
            int examFees   = studentObj.value("ex_fess").toString().toInt();
            int totalPaid  = studentObj.value("fee").toString().toInt();

            // ✅ Expected total fee
            int expectedTotal = (monthFee * totalMonth) + examFees;

            // ✅ Pending never negative
            int pending = expectedTotal - totalPaid;
            if(pending < 0) pending = 0;

            FeeSummary &fs = branchSummary[branch];
            fs.totalStudents++;
            fs.totalPaid   += totalPaid;
            fs.totalPending += pending;
            fs.exam_fees   += examFees;

            // ✅ Fully paid logic
            if(totalPaid >= expectedTotal)
                fs.fullyPaidStudents++;
        }

        // 🔹 UI container
        ui->listView->show();

        QScrollArea *scrollArea = qobject_cast<QScrollArea*>(
            ui->listView->findChild<QScrollArea*>("scrollArea")
            );

        QWidget *container = nullptr;
        QVBoxLayout *layout = nullptr;

        if(!scrollArea){
            scrollArea = new QScrollArea(ui->listView);
            scrollArea->setObjectName("scrollArea");
            scrollArea->setWidgetResizable(true);
            scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
            scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            scrollArea->setFrameShape(QFrame::NoFrame);

            container = new QWidget();
            layout = new QVBoxLayout(container);
            layout->setSpacing(10);
            layout->setContentsMargins(8,8,8,8);

            scrollArea->setWidget(container);

            QVBoxLayout *frameLayout = new QVBoxLayout(ui->listView);
            frameLayout->addWidget(scrollArea);
            frameLayout->setContentsMargins(0,0,0,0);
        }
        else {
            container = scrollArea->widget();
            layout = qobject_cast<QVBoxLayout*>(container->layout());

            // 🔹 Clear old widgets
            QLayoutItem *child;
            while((child = layout->takeAt(0)) != nullptr){
                if(child->widget()) child->widget()->deleteLater();
                delete child;
            }
        }

        // 🔹 Add dynamic labels
        for(auto it = branchSummary.begin(); it != branchSummary.end(); ++it)
        {
            const FeeSummary &fs = it.value();
            double expectedTotal = fs.totalPaid + fs.totalPending;   // ✅ correct

            QLabel *label = new QLabel(container);
            label->setTextFormat(Qt::RichText);
            label->setAlignment(Qt::AlignCenter);
            label->setWordWrap(true);

            label->setText(
                "<div style='text-align:center; font-size:14px;'>"
                "<b style='font-size:16px; color:black;'>Class: " + it.key() + "</b><br>"
                             "<span style='color:darkgreen;'>Total Students: " + QString::number(fs.totalStudents) + "</span><br>"
                                                      "<span style='color:purple;'>Total Fees (Expected): " + QString::number(expectedTotal) + "</span><br>"
                                                   "<span style='color:blue;'>Fully Paid Students: " + QString::number(fs.fullyPaidStudents) + "</span><br>"
                                                          "<span style='color:orange;'>Total Paid: " + QString::number(fs.totalPaid) + "</span><br>"
                                                  "<span style='color:brown;'>Exam Fees: " + QString::number(fs.exam_fees) + "</span><br>"
                                                  "<span style='color:red;'>Pending Amount: " + QString::number(fs.totalPending) + "</span>"
                                                     "</div>"
                );

            label->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
            label->setMinimumHeight(100);
            label->setStyleSheet(
                "border:1px solid #dcdcdc;"
                "border-radius:10px;"
                "padding:10px;"
                "background:#f8f9fa;"
                );

            layout->addWidget(label);
        }

        layout->addStretch();
        reply->deleteLater();
    });
}




/************************************************************************/
// void MainWindow::on_pushButton_Fees_clicked()
// {
//     QString st_num = ui->fetchStudentData->text().trimmed();
//     if(st_num.isEmpty()){
//         ui->statusbar->showMessage("❌ Please enter Student ID", 3000);
//         return;
//     }

//     ui->stackedWidget_4->setCurrentIndex(4);

//     searchStudentData(st_num, [=](bool success){

//         if(!success){
//             ui->statusbar->showMessage("❌ Student not found", 3000);
//             // Clear frame_6 if data not found
//             if(ui->frame_6->layout()){
//                 QLayoutItem *child;
//                 while((child = ui->frame_6->layout()->takeAt(0)) != nullptr){
//                     if(child->widget()) child->widget()->deleteLater();
//                     delete child;
//                 }
//             }
//             return;
//         }

//         // Clear previous layout in frame_6
//         QVBoxLayout *layout = qobject_cast<QVBoxLayout*>(ui->frame_6->layout());
//         if(!layout){
//             layout = new QVBoxLayout(ui->frame_6);
//             ui->frame_6->setLayout(layout);
//         } else {
//             QLayoutItem *child;
//             while((child = layout->takeAt(0)) != nullptr){
//                 if(child->widget()) child->widget()->deleteLater();
//                 delete child;
//             }
//         }

//         // Get student object from table safely
//         QJsonObject student;
//         int rowCount = ui->tableWidget_Students->rowCount();
//         if(rowCount > 0){
//             int row = 0; // first row
//             auto safeText = [this,row](int col)->QString{
//                 QTableWidgetItem *item = ui->tableWidget_Students->item(row,col);
//                 return item ? item->text() : "";
//             };

//             student["StudentKey"]    = safeText(0);
//             student["Admission"]     = safeText(1);
//             student["Full_name"]     = safeText(2);
//             student["Branch"]        = safeText(3);
//             student["Phone"]         = safeText(4);
//             student["Date_of_Birth"] = safeText(5);
//             student["Gender"]        = safeText(6);
//             student["Email"]         = safeText(7);
//             student["Father"]        = safeText(8);
//             student["Mother"]        = safeText(9);
//             student["Month_Index"]   = safeText(10);
//             student["Month_Fee"]     = safeText(11);
//             student["Total_Month"]   = safeText(12);
//             student["ex_fess"]       = safeText(13);
//             student["fee"]           = safeText(14);
//         }

//         // Month mapping
//         QStringList monthNames = {
//             "January", "February", "March", "April", "May", "June",
//             "July", "August", "September", "October", "November", "December"
//         };

//         // Fill combo box safely
//         ui->comboBox_fees_moth->clear();
//         ui->comboBox_fees_moth->addItems(monthNames);

//         QString monthName = student["Month_Index"].toString();
//         int monthIdx = monthNames.indexOf(monthName);
//         if(monthIdx < 0 || monthIdx >= monthNames.size()) monthIdx = 0;
//         ui->comboBox_fees_moth->setCurrentIndex(monthIdx);

//         // Fill fee-related line edits
//         ui->lineEdit_fees_total_yeas_fess->setText(student["Month_Fee"].toString());
//         ui->lineEdit_total_moth->setText(student["Total_Month"].toString());

//         // Extract numeric fee only
//         QString totalfrees = student["fee"].toString();
//         qDebug()<<"totalfreestotalfreestotalfrees"<<totalfrees;
//         QString numberStr = totalfrees.split(' ').first();  // Take first part
//         int fee = numberStr.toInt();
//         ui->lineEdit_total->setText(QString::number(fee));



//         QString monthNameex_fess = student["ex_fess"].toString();

//         ui->lineEdit_exam_fees->setText(monthNameex_fess);






//         int monthFee = ui->lineEdit_fees_total_yeas_fess->text().toInt(); // monthly fee
//         int totalMonths = ui->lineEdit_total_moth->text().toInt();       // number of months
//         int examFee = ui->lineEdit_exam_fees->text().toInt();            // exam fee

//         int totalFees = (monthFee * totalMonths) + examFee;             // total calculation

//         ui->lineEdit_total->setText(QString::number(totalFees));        // set text


//         int value  = ui->lineEdit_total_moth->text().toInt();
//         ui->comboBox_fees_moth->setCurrentIndex(value);





//         // Show student info in RichText label
//         QLabel *label = new QLabel(ui->frame_6);
//         label->setTextFormat(Qt::RichText);
//         label->setWordWrap(true);
//         label->setAlignment(Qt::AlignLeft);
//         label->setStyleSheet(
//             "border:1px solid #ccc;"
//             "border-radius:8px;"
//             "padding:10px;"
//             "background:#f8f9fa;"
//             );

//         QString html = "<div style='font-size:16px; color:black;'>"
//                        "<b>Student Key:</b> " + student["StudentKey"].toString() + "<br>"
//                                                             "<b>Admission:</b> " + student["Admission"].toString() + "<br>"
//                                                            "<b>Full Name:</b> " + student["Full_name"].toString() + "<br>"
//                                                            "<b>Branch:</b> " + student["Branch"].toString() + "<br>"
//                                                         "<b>Phone:</b> " + student["Phone"].toString() + "<br>"
//                                                        "<b>Date of Birth:</b> " + student["Date_of_Birth"].toString() + "<br>"
//                                                                "<b>Gender:</b> " + student["Gender"].toString() + "<br>"
//                                                         "<b>Email:</b> " + student["Email"].toString() + "<br>"
//                                                        "<b>Father:</b> " + student["Father"].toString() + "<br>"
//                                                         "<b>Mother:</b> " + student["Mother"].toString() + "<br>"
//                                                         "<b>Month Fee:</b> " + student["Month_Fee"].toString() + "<br>"
//                                                            "<b>Total Month:</b> " + student["Total_Month"].toString() + "<br>"
//                                                              "<b>Exam Fee:</b> " + student["ex_fess"].toString() + "<br>"
//                                                          "<b>Total Fee Paid:</b> " + student["fee"].toString() + "<br>"
//                                                      "</div>";

//         label->setText(html);
//         layout->addWidget(label);
//         layout->addStretch();

//         ui->frame_6->show();

//         // Enable / disable inputs
//         bool enable = true;  // or false to disable
//         ui->comboBox_fees_moth->setDisabled(enable);
//         ui->lineEdit_fees_total_yeas_fess->setDisabled(enable);
//         ui->lineEdit_total_moth->setDisabled(enable);
//         ui->lineEdit_total->setDisabled(enable);
//     });
// }


void MainWindow::on_pushButton_Fees_clicked()
{
    ui->window_status->setText("Fees");
    ui->fetchStudentData->setFocus();
    QString st_num = ui->fetchStudentData->text().trimmed();
    if(st_num.isEmpty()){
        ui->statusbar->showMessage("❌ Please enter Student ID", 3000);
        ui->fetchStudentData->setStyleSheet("border:2px solid red;");
        return;
    }



    searchStudentData(st_num, [=](bool success){

        if(!success){
            ui->statusbar->showMessage("❌ Student not found", 3000);
            ui->fetchStudentData->setStyleSheet("border:2px solid red;");

            // Clear frame_6 layout if student not found
            if(ui->frame_6->layout()){
                QLayoutItem *child;
                while((child = ui->frame_6->layout()->takeAt(0)) != nullptr){
                    if(child->widget()) child->widget()->deleteLater();
                    delete child;
                }
            }
            return;
        }

        ui->stackedWidget_4->setCurrentIndex(4);
        // Clear previous layout in frame_6
        QVBoxLayout *layout = qobject_cast<QVBoxLayout*>(ui->frame_6->layout());
        if(!layout){
            layout = new QVBoxLayout(ui->frame_6);
            ui->frame_6->setLayout(layout);
        } else {
            QLayoutItem *child;
            while((child = layout->takeAt(0)) != nullptr){
                if(child->widget()) child->widget()->deleteLater();
                delete child;
            }
        }

        // Get student object safely from table
        QJsonObject student;
        int rowCount = ui->tableWidget_Students->rowCount();
        if(rowCount > 0){
            int row = 0; // first row
            auto safeText = [this,row](int col)->QString{
                QTableWidgetItem *item = ui->tableWidget_Students->item(row,col);
                return item ? item->text() : "";
            };

            student["StudentKey"]    = safeText(0);
            student["Admission"]     = safeText(1);
            student["Full_name"]     = safeText(2);
            student["Branch"]        = safeText(3);
            student["Phone"]         = safeText(4);
            student["Date_of_Birth"] = safeText(5);
            student["Gender"]        = safeText(6);
            student["Email"]         = safeText(7);
            student["Father"]        = safeText(8);
            student["Mother"]        = safeText(9);
            student["Month_Index"]   = safeText(10);
            student["Month_Fee"]     = safeText(11);
            student["Total_Month"]   = safeText(12);
            student["ex_fess"]       = safeText(13);
            student["fee"]           = safeText(14);
        }

        // Month mapping
        QStringList monthNames = {
            "January", "February", "March", "April", "May", "June",
            "July", "August", "September", "October", "November", "December"
        };

        // Fill combo box safely
        ui->comboBox_fees_moth->clear();
        ui->comboBox_fees_moth->addItems(monthNames);

        // Set current month index
        QString monthName = student["Month_Index"].toString();
        int monthIdx = monthNames.indexOf(monthName);
        if(monthIdx < 0 || monthIdx >= monthNames.size()) monthIdx = 0;
        ui->comboBox_fees_moth->setCurrentIndex(monthIdx);

        ui->lineEdit_total_moth->setText(QString::number(ui->comboBox_fees_moth->currentIndex()));
        // Fill fee-related line edits
        ui->lineEdit_fees_total_yeas_fess->setText(student["Month_Fee"].toString());
        ui->lineEdit_total_moth->setText(student["Total_Month"].toString());
        ui->lineEdit_exam_fees->setText(student["ex_fess"].toString());

        // Extract numeric fee from total fee string
        QString totalfrees = student["fee"].toString();
        QString numberStr = totalfrees.split(' ').first();
        int fee = numberStr.toInt();
        ui->lineEdit_total->setText(QString::number(fee));

        // Safe conversion for calculations
        int monthFee = ui->lineEdit_fees_total_yeas_fess->text().toInt();
        int totalMonths = ui->lineEdit_total_moth->text().toInt();
        int examFee = ui->lineEdit_exam_fees->text().toInt();

        // Increment total months by 1
        totalMonths += 1;
        ui->lineEdit_total_moth->setText(QString::number(totalMonths));

        // Calculate total fees
        int totalFees = (monthFee * totalMonths) + examFee;
        ui->lineEdit_total->setText(QString::number(totalFees));

        // Display student info in RichText label
        QLabel *label = new QLabel(ui->frame_6);
        label->setTextFormat(Qt::RichText);
        label->setWordWrap(true);
        label->setAlignment(Qt::AlignLeft);
        label->setStyleSheet(
            "border:1px solid #ccc;"
            "border-radius:8px;"
            "padding:10px;"
            "background:#f8f9fa;"
            );

        QString html = "<div style='font-size:16px; color:black;'>"
                       "<b>Student Key:</b> " + student["StudentKey"].toString() + "<br>"
                                                            "<b>Admission:</b> " + student["Admission"].toString() + "<br>"
                                                           "<b>Full Name:</b> " + student["Full_name"].toString() + "<br>"
                                                           "<b>Branch:</b> " + student["Branch"].toString() + "<br>"
                                                        "<b>Phone:</b> " + student["Phone"].toString() + "<br>"
                                                       "<b>Date of Birth:</b> " + student["Date_of_Birth"].toString() + "<br>"
                                                               "<b>Gender:</b> " + student["Gender"].toString() + "<br>"
                                                        "<b>Email:</b> " + student["Email"].toString() + "<br>"
                                                       "<b>Father:</b> " + student["Father"].toString() + "<br>"
                                                        "<b>Mother:</b> " + student["Mother"].toString() + "<br>"
                                                        "<b>Month Fee:</b> " + student["Month_Fee"].toString() + "<br>"
                                                           "<b>Total Month:</b> " + QString::number(totalMonths) + "<br>"
                                                        "<b>Exam Fee:</b> " + student["ex_fess"].toString() + "<br>"
                                                         "<b>Total Fee Paid:</b> " + QString::number(totalFees) + "<br>"
                                                      "</div>";

        label->setText(html);
        layout->addWidget(label);
        layout->addStretch();

        ui->frame_6->show();

        // Disable inputs to prevent editing
        ui->comboBox_fees_moth->setDisabled(true);
        ui->lineEdit_fees_total_yeas_fess->setDisabled(true);
        ui->lineEdit_total_moth->setDisabled(true);
        ui->lineEdit_total->setDisabled(true);
        ui->lineEdit_exam_fees->setDisabled(true);
        ui->pushButton_fess_save->setDisabled(true);
    });
}




void MainWindow::on_pushButton_Edit_clicked()
{
    ui->comboBox_fees_moth->setEnabled(!ui->comboBox_fees_moth->isEnabled());
    ui->lineEdit_fees_total_yeas_fess->setEnabled(!ui->lineEdit_fees_total_yeas_fess->isEnabled());
    // ui->lineEdit_total_moth->setEnabled(!ui->lineEdit_total_moth->isEnabled());
    ui->lineEdit_total->setEnabled(!ui->lineEdit_total->isEnabled());
    ui->pushButton_fess_save->setEnabled(true);
    ui->lineEdit_exam_fees->setEnabled(true);
}


// void MainWindow::on_pushButton_fess_save_clicked()
// {
//     // 🔹 Check if localId exists
//     if (localId.isEmpty()) {
//         qDebug() << "❌ localId missing!";
//         return;
//     }

//     // 🔹 Get student key from input field
//     QString studentKey = ui->fetchStudentData->text().trimmed();
//     if (studentKey.isEmpty()) {
//         qDebug() << "❌ Student key is empty!";
//         return;
//     }

//     // 🔹 Read fees info from UI
//     int monthIndex = ui->comboBox_fees_moth->currentIndex();  // 0-based

//     QString totalYearFee = ui->lineEdit_fees_total_yeas_fess->text();
//     QString totalMonth   = ui->lineEdit_total_moth->text();
//     QString totalFee     = ui->lineEdit_total->text();

//     qDebug() << "Saving fees info for student:" << studentKey;
//     qDebug() << "MonthIndex:" << monthIndex
//              << "TotalYearFee:" << totalYearFee
//              << "TotalMonth:" << totalMonth
//              << "TotalFee:" << totalFee;

//     // 🔹 Prepare Firebase URL
//     QString firebaseUrl = QString(
//                               "https://task-62ac9-default-rtdb.firebaseio.com/users/%1/students/%2.json"
//                               ).arg(localId, studentKey);

//     // 🔹 Safe QNetworkRequest construction
//     QNetworkRequest request;
//     request.setUrl(QUrl(firebaseUrl));
//     request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");


//     updateClock();




//     // 🔹 JSON object with only fees fields
//     QJsonObject jsonObj;
//     jsonObj["Month_Index"] = monthIndex;   // store index as integer
//     jsonObj["Month_Fee"]   = totalYearFee;
//     jsonObj["Total_Month"] = totalMonth;
//     jsonObj["fee"]         = totalFee + " (Fees Date : "+formattedDate + ")";

//     // 🔹 Convert to JSON and send PATCH request
//     QJsonDocument jsonDoc(jsonObj);
//     QByteArray jsonData = jsonDoc.toJson(QJsonDocument::Compact);

//     QNetworkReply* reply = networkManager->sendCustomRequest(request, "PATCH", jsonData);
//     connect(reply, &QNetworkReply::finished, this, [=]() {
//         if (reply->error() == QNetworkReply::NoError) {
//             qDebug() << "✅ Fees updated successfully for student:" << studentKey;
//             on_pushButton_Fees_clicked();
//         } else {
//             qDebug() << "❌ Firebase update error:" << reply->errorString();
//         }
//         reply->deleteLater();
//     });
// }



// void MainWindow::on_pushButton_fess_save_clicked()
// {
//     // 🔹 Check if localId exists
//     if (localId.isEmpty()) {
//         qDebug() << "❌ localId missing!";
//         return;
//     }

//     // 🔹 Get student key from input field
//     QString studentKey = ui->fetchStudentData->text().trimmed();
//     if (studentKey.isEmpty()) {
//         qDebug() << "❌ Student key is empty!";
//         return;
//     }

//     QString mont = ui->comboBox_fees_moth->currentText();
//     int monthIndex = ui->comboBox_fees_moth->currentIndex();  // 0-based

//     // Month mapping
//     QStringList monthNames = {
//         "January", "February", "March", "April", "May", "June",
//         "July", "August", "September", "October", "November", "December"
//     };

//     QString monthName = "Unknown";
//     if (monthIndex >= 0 && monthIndex < monthNames.size()) {
//         monthName = monthNames[monthIndex];  // map index → month name
//     }

//     // Read fees info from UI
//     QString totalYearFee = ui->lineEdit_fees_total_yeas_fess->text();
//     QString totalMonth   = ui->lineEdit_total_moth->text();
//     QString totalFee     = ui->lineEdit_total->text();
//     QString exx_fees     = ui->lineEdit_exam_fees->text();

//     // 🔹 Add exam fees to total fee
//     int totalFeeInt = totalFee.toInt();
//     int examFeeInt  = exx_fees.toInt();
//     int combinedFee = totalFeeInt + examFeeInt;

//     qDebug() << "Saving fees info for student:" << studentKey;
//     qDebug() << "Month:" << monthName
//              << "TotalYearFee:" << totalYearFee
//              << "TotalMonth:" << totalMonth
//              << "TotalFee (including exam):" << combinedFee;

//     // 🔹 Prepare Firebase URL
//     QString firebaseUrl = QString(
//                               "https://task-62ac9-default-rtdb.firebaseio.com/users/%1/students/%2.json"
//                               ).arg(localId, studentKey);


//     ui->lineEdit_total->setText(QString::number(combinedFee));
//     // 🔹 Safe QNetworkRequest
//     QNetworkRequest request;
//     request.setUrl(QUrl(firebaseUrl));
//     request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

//     updateClock();  // your existing function to get formattedDate

//     // 🔹 JSON object with fees fields
//     QJsonObject jsonObj;
//     jsonObj["Month_Index"]  = mont;
//     jsonObj["Month_Fee"]    = totalYearFee;
//     jsonObj["Total_Month"]  = totalMonth;
//     jsonObj["ex_fess"]      = exx_fees;
//     jsonObj["fee"]          = QString::number(combinedFee) + " (Fees Date : " + formattedDate + ")";
//    // jsono
//     //jsonObj["fee"] =  ui->lineEdit_total->text()+ " (Fees Date : " + formattedDate + ")";

//     // 🔹 Convert to JSON and send PATCH request
//     QJsonDocument jsonDoc(jsonObj);
//     QByteArray jsonData = jsonDoc.toJson(QJsonDocument::Compact);

//     QNetworkReply* reply = networkManager->sendCustomRequest(request, "PATCH", jsonData);
//     connect(reply, &QNetworkReply::finished, this, [=]() {
//         if (reply->error() == QNetworkReply::NoError) {
//             qDebug() << "✅ Fees updated successfully for student:" << studentKey;
//             on_pushButton_Fees_clicked();  // refresh UI
//         } else {
//             qDebug() << "❌ Firebase update error:" << reply->errorString();
//         }
//         reply->deleteLater();
//     });
// }

void MainWindow::on_pushButton_fess_save_clicked()
{

    ui->lineEdit_total_moth->setText(QString::number(ui->comboBox_fees_moth->currentIndex()-1));
    // 🔹 Check if localId exists
    if (localId.isEmpty()) {
        qDebug() << "❌ localId missing!";
        return;
    }

    // 🔹 Get student key from input field
    QString studentKey = ui->fetchStudentData->text().trimmed();
    if (studentKey.isEmpty()) {
        qDebug() << "❌ Student key is empty!";
        return;
    }

    // 🔹 Get month and month index
    QString mont = ui->comboBox_fees_moth->currentText();
    int monthIndex = ui->comboBox_fees_moth->currentIndex();

    // Month mapping
    QStringList monthNames = {
        "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };
    QString monthName = (monthIndex >= 0 && monthIndex < monthNames.size())
                            ? monthNames[monthIndex]
                            : "Unknown";

    // 🔹 Read fees info from UI
    int monthFee = ui->lineEdit_fees_total_yeas_fess->text().toInt(); // monthly fee
    int totalMonths = ui->lineEdit_total_moth->text().toInt();        // total months
    int examFee = ui->lineEdit_exam_fees->text().toInt();             // exam fee

    int totalFees = (monthFee * totalMonths) + examFee;               // total calculation

    // Update total line edit
    ui->lineEdit_total->setText(QString::number(totalFees));

    qDebug() << "Saving fees info for student:" << studentKey;
    qDebug() << "Month:" << monthName
             << "Monthly Fee:" << monthFee
             << "Total Months:" << totalMonths
             << "Exam Fee:" << examFee
             << "Total Fee:" << totalFees;

    // 🔹 Prepare Firebase URL
    QString firebaseUrl = QString(
                              "https://task-62ac9-default-rtdb.firebaseio.com/users/%1/students/%2.json"
                              ).arg(localId, studentKey);

    // 🔹 Proper QNetworkRequest usage
    QNetworkRequest request;
    request.setUrl(QUrl(firebaseUrl));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    updateClock();  // your existing function to get formattedDate

    qDebug()<<"ui->lineEdit_total_moth->text();ui->lineEdit_total_moth->text();ui->lineEdit_total_moth->text(); : "<<ui->lineEdit_total_moth->text();

    int months = ui->lineEdit_total_moth->text().toInt();
    months += 1;
    // 🔹 JSON object with fees fields
    // ui->comboBox_fees_moth->setCurrentIndex(months);

    ui->lineEdit_total_moth->setText(QString::number(ui->comboBox_fees_moth->currentIndex()));
    QJsonObject jsonObj;
    jsonObj["Month_Index"]  = mont;
    jsonObj["Month_Fee"]    = ui->lineEdit_fees_total_yeas_fess->text();
    jsonObj["Total_Month"]  =  QString::number(months);
    jsonObj["ex_fess"]      = ui->lineEdit_exam_fees->text();
    jsonObj["fee"]          = ui->lineEdit_total->text() +  " (Fees Date : " + formattedDate + ")";

    // 🔹 Convert to JSON and send PATCH request
    QJsonDocument jsonDoc(jsonObj);
    QByteArray jsonData = jsonDoc.toJson(QJsonDocument::Compact);

    QNetworkReply* reply = networkManager->sendCustomRequest(request, "PATCH", jsonData);
    connect(reply, &QNetworkReply::finished, this, [=]() {
        if (reply->error() == QNetworkReply::NoError) {
            qDebug() << "✅ Fees updated successfully for student:" << studentKey;
            on_pushButton_Fees_clicked();  // refresh UI
        } else {
            qDebug() << "❌ Firebase update error:" << reply->errorString();
        }
        reply->deleteLater();
    });
}
#include <QStandardItemModel>
void MainWindow::on_pushButton_setting_clicked()
{
    ui->stackedWidget_4->setCurrentIndex(5);
    ui->window_status->setText("Settings");
}


void MainWindow::on_pushButton_all_delete_clicked()
{
    // 🔴 Confirmation dialog
    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "Confirm Delete",
        "⚠️ Are you sure you want to delete ALL students?\n\n"
        "This action is PERMANENT and cannot be undone!",
        QMessageBox::Yes | QMessageBox::No
        );

    if(reply != QMessageBox::Yes)
    {
        ui->statusbar->showMessage("❎ Delete cancelled", 2000);
        return;
    }

    // ✅ If Yes → delete all
    deleteAllStudents();
    ui->tableWidget_Students->clear();
    QStandardItemModel* model = qobject_cast<QStandardItemModel*>(ui->listView->model());
    if(model){
        model->clear(); // removes all items
    }
    fetchStudentDataUI();
}


void MainWindow::on_pushButton_Update_clicked()
{

    ui->stackedWidget_4->setCurrentIndex(6);
    ui->window_status->setText("Data Update");
    QString vslue = ui->fetchStudentData->text();
    UpdatesearchStudentData(vslue);



}





void MainWindow::UpdatesearchStudentData(QString studentKey)
{
    if(studentKey.isEmpty()){
        qDebug() << "❌ studentKey खाली है! search नहीं हो सकता।";
        statusBar()->showMessage("❌ Student key empty", 3000);
        return;
    }

    if(localId.isEmpty()){
        qDebug() << "❌ localId खाली है! user context नहीं मिला।";
        statusBar()->showMessage("❌ User not logged in", 3000);
        return;
    }

    qDebug() << "🔍 Search by studentKey:" << studentKey;
    qDebug() << "👤 Under localId:" << localId;

    // 🔹 Firebase URL
    QString firebaseUrl = QString(
                              "https://task-62ac9-default-rtdb.firebaseio.com/users/%1/students/%2.json"
                              ).arg(localId, studentKey);

    QNetworkRequest request{ QUrl(firebaseUrl) };
    QNetworkReply* reply = networkManager->get(request);

    connect(reply, &QNetworkReply::finished, this, [=]() {

        // ❌ Network error
        if(reply->error() != QNetworkReply::NoError){
            qDebug() << "❌ Error fetching student:" << reply->errorString();
            statusBar()->showMessage("❌ Network error while fetching student", 4000);
            reply->deleteLater();
            return;
        }

        QByteArray responseData = reply->readAll();
        qDebug() << "✅ Student fetched successfully";
        statusBar()->showMessage("✅ Student found successfully", 3000);

        // ============================
        // 🧱 Ensure frame_15 layout
        // ============================
        if(!ui->frame_15->layout()){
            QVBoxLayout *frameLayout = new QVBoxLayout(ui->frame_15);
            frameLayout->setSpacing(10);
            frameLayout->setContentsMargins(10,10,10,10);
            ui->frame_15->setLayout(frameLayout);
        }

        // ============================
        // 🧹 Clear old UI
        // ============================
        QLayout *layout = ui->frame_15->layout();
        if(layout){
            QLayoutItem *item;
            while((item = layout->takeAt(0)) != nullptr){
                if(item->widget())
                    item->widget()->deleteLater();
                delete item;
            }
        }

        // ============================
        // 📦 Parse JSON
        // ============================
        QJsonDocument doc = QJsonDocument::fromJson(responseData);

        if(doc.isNull() || !doc.isObject()){
            qDebug() << "❌ Invalid JSON / student not found";
            statusBar()->showMessage("❌ Student not found", 4000);
            reply->deleteLater();
            return;
        }

        QJsonObject student = doc.object();

        // ============================
        // 📋 Fields
        // ============================
        QList<QPair<QString, QString>> fields = {
            {"Admission",     student["Admission"].toString()},
            {"Full_name",     student["Full_name"].toString()},
            {"Branch",        student["Branch"].toString()},
            {"Phone",         student["Phone"].toString()},
            {"Date_of_Birth", student["Date_of_Birth"].toString()},
            {"Gender",        student["Gender"].toString()},
            {"Email",         student["Email"].toString()},
            {"Father",        student["Father"].toString()},
            {"Mother",        student["Mother"].toString()},
            {"Month_Index",   student["Month_Index"].toString()},
            {"Month_Fee",     student["Month_Fee"].toString()},
            {"Total_Month",   student["Total_Month"].toString()},
            {"fee",           student["fee"].toString()}
        };

        int hideLast = 4;   // last 4 hide

        for(int i = 0; i < fields.size() - hideLast; ++i){

            const auto &f = fields[i];

            QWidget *rowWidget = new QWidget(ui->frame_15);
            QHBoxLayout *rowLayout = new QHBoxLayout(rowWidget);
            rowLayout->setContentsMargins(0,0,0,0);
            rowLayout->setSpacing(10);

            QLabel *label = new QLabel(f.first, rowWidget);
            label->setFixedWidth(130);
            label->setStyleSheet(R"(
                QLabel {
                    border: none;
                    background: transparent;
                    color: white;
                }
            )");

            QLineEdit *lineEdit = new QLineEdit(rowWidget);
            lineEdit->setText(f.second);

            QPushButton *editBtn = new QPushButton("Edit", rowWidget);
            editBtn->setFixedWidth(60);

            QPushButton *saveBtn = new QPushButton("Save", rowWidget);
            saveBtn->setFixedWidth(60);
            saveBtn->setEnabled(false);

            // 🔒 Admission never editable
            if(f.first == "Admission"){
                lineEdit->setReadOnly(true);
                editBtn->setEnabled(false);
                saveBtn->setEnabled(false);
            }
            else{
                lineEdit->setReadOnly(true);

                // ✏ Edit
                connect(editBtn, &QPushButton::clicked, this, [=]() {
                    lineEdit->setReadOnly(false);
                    saveBtn->setEnabled(true);
                });

                // 💾 Save → Firebase PATCH
                connect(saveBtn, &QPushButton::clicked, this, [=]() {

                    QString newValue = lineEdit->text();

                    QString updateUrl = QString(
                                            "https://task-62ac9-default-rtdb.firebaseio.com/users/%1/students/%2.json"
                                            ).arg(localId, studentKey);

                    QNetworkRequest updateRequest{ QUrl(updateUrl) };
                    updateRequest.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

                    QJsonObject updateObj;
                    updateObj[f.first] = newValue;

                    QJsonDocument updateDoc(updateObj);
                    QByteArray jsonData = updateDoc.toJson(QJsonDocument::Compact);

                    QNetworkReply *updateReply = networkManager->sendCustomRequest(
                        updateRequest, "PATCH", jsonData
                        );

                    connect(updateReply, &QNetworkReply::finished, this, [=]() {

                        if(updateReply->error() == QNetworkReply::NoError){
                            qDebug() << "✅ Firebase Updated:"
                                     << studentKey << f.first << "=" << newValue;
                            statusBar()->showMessage("✅ Data updated successfully", 3000);
                        } else {
                            qDebug() << "❌ Firebase Update Error:"
                                     << updateReply->errorString();
                            statusBar()->showMessage("❌ Update failed", 4000);
                        }

                        lineEdit->setReadOnly(true);
                        saveBtn->setEnabled(false);
                        updateReply->deleteLater();
                    });
                });
            }

            rowLayout->addWidget(label);
            rowLayout->addWidget(lineEdit);
            rowLayout->addWidget(editBtn);
            rowLayout->addWidget(saveBtn);

            ui->frame_15->layout()->addWidget(rowWidget);
        }

        // ============================
        // 👁 Ensure visible
        // ============================
        ui->frame_15->setVisible(true);
        ui->frame_15->update();
        ui->frame_15->raise();

        reply->deleteLater();
    });
}
