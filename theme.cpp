#include "theme.h"

Theme::Theme() {}



// bool Theme::nativeEvent(const QByteArray &eventType, void *message, long *result)
// {
// #ifdef Q_OS_WIN
//     MSG* msg = static_cast<MSG*>(message);

//     if (msg->message == WM_SETTINGCHANGE) {
//         QString themePath = QString::fromWCharArray(msg->lParam);

//         if (themePath.contains("Personalize", Qt::CaseInsensitive)) {
//             bool dark = Theme::isWindowsDarkMode();
//             qDebug() << "System theme changed. Dark mode =" << dark;
//         }
//     }
// #endif
//     return false;
// }







bool Theme::isWindowsDarkMode()
{
#ifdef Q_OS_WIN
    QSettings settings(
        "HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        QSettings::NativeFormat);
    int value = settings.value("AppsUseLightTheme", 1).toInt();
    // 0 = Dark, 1 = Light
    return value == 0;
#else
    return false;
#endif
}









void Theme::applyThemeWithStyleSheet(QWidget *w, int themenumber)
{
    bool dark = isWindowsDarkMode();
    if(themenumber==0)
    {
        dark=0;
    }
    else if(themenumber == 1)
    {
        dark=1;
    }
    else if(themenumber == 2)
    {
        bool dark = isWindowsDarkMode();
        qDebug()<<"dark : dark : "<<dark;

    }

    QString style;
    if (dark) {
        style = R"(
            QWidget {
                background-color: #202020;
                color: #ffffff;
            }
            QGroupBox {
                background-color: #2a2a2a;
                border: 1px solid #444444;
                border-radius: 6px;
                margin-top: 6px;
            }
            QGroupBox::title {
                subcontrol-origin: margin;
                subcontrol-position: top left;
                padding: 2px 8px;
                color: #ffffff;
            }
           .dark-mode .icon {
               color: #fff; /* Dark mode */
            }
            QFrame {
                background-color: #2a2a2a;
                border: 1px solid #444444;
                border-radius: 4px;
            }
            QStackedWidget {
                border: none;
                background-color: transparent;
            }
            QRadioButton
            {
                qproperty-iconSize: 24px 24px;
                qproperty-iconSpacing: 7;   /* 🔹 gap control */
                padding: 6px 12px;
                text-align: left;
                background-color: #2d2d2d;
                color: #ffffff;
                border: none;
                padding: 6px 10px;
                border-radius: 4px;
            }

            QRadioButton:pressed {
                background-color: #555555;
            }
            QRadioButton:checked {
                background-color: #3399ff;   /* 🔹 Dark mode selected color */
                color: #ffffff;
                font-weight: bold;

            }
            QPushButton {
                qproperty-iconSize: 24px 24px;
                qproperty-iconSpacing: 7;   /* 🔹 gap control */
                padding: 6px 12px;
                text-align: left;
                background: transparent;
                color: #ffffff;

                padding: 6px 10px;
                border-radius: 4px;
            }

            QPushButton:pressed {
                background-color: #555555;
            }
            QPushButton:disabled {
                background-color: #444444;
                color: #888888;
            }
            QPushButton:checked {
                background-color: #3399ff;   /* 🔹 Dark mode selected color */
                color: #ffffff;
                font-weight: bold;
                border-radius: 6px;

            }
            QPushButton:hover {
              background-color: #2A3441;
            }



            QLineEdit {
                background-color: #2d2d2d;
                color: #ffffff;
                border: 1px solid #555555;
                border-radius: 4px;
                padding: 4px;
            }
            QListView {
                background-color: #2a2a2a;
                border: 1px solid #444444;
                border-radius: 6px;
                margin-top: 6px;
            }
            QListView::item:selected {
                background-color: #3a3a3a;
                color: #ffffff;
            }
        )";
    } else {
        style = R"(
            QWidget {
                background-color: #f3f3f3;
                color: #000000;
            }
            QGroupBox {
                background-color: #ffffff;
                border: 1px solid #cccccc;
                border-radius: 6px;
                margin-top: 6px;
            }
            QGroupBox::title {
                subcontrol-origin: margin;
                subcontrol-position: top left;
                padding: 2px 8px;
                color: #000000;
            }
          .icon {
                color: #000; /* Light mode */
        }
            QFrame {
                background-color: #ffffff;
                border: 1px solid #cccccc;
                border-radius: 4px;
            }
            QStackedWidget {
                border: none;
                background-color: transparent;
            }
            QLineEdit {
                background-color: #ffffff;
                color: #000000;
                border: 1px solid #cccccc;
                border-radius: 4px;
                padding: 4px;
            }
            QListView {
                background-color: #ffffff;
                color: #000000;
                border: 1px solid #cccccc;
            }
            QListView::item:selected {
                background-color: #cce4ff;
                color: #000000;
            }
            QPushButton {
             qproperty-iconSize: 24px 24px;
              qproperty-iconSpacing: 7;   /* 🔹 gap control */
             padding: 6px 12px;
            text-align: left;
             background-color: #ffffff;
            color: #000000;
             border: 1px solid #cccccc;
                border-radius: 4px;
            }

            QPushButton:hover {
                background-color: #e6f0fa;
                 color: black;
            }
            QPushButton:pressed {
                background-color: #d0e6ff;
            }
            QPushButton:disabled {
                background-color: #f0f0f0;
                color: #888888;
            }
            QPushButton:checked {
                background-color: #2a2a2a;   /* 🔹 Light mode selected color */
                color: #ffffff;
                font-weight: bold;
            }



            QRadioButton {
             qproperty-iconSize: 24px 24px;
              qproperty-iconSpacing: 7;   /* 🔹 gap control */
             padding: 6px 12px;
            text-align: left;
             background-color: #ffffff;
            color: ;
             border: 1px solid #cccccc;
                border-radius: 4px;
            }

            QRadioButton:hover {
                background-color: #e6f0fa;
            }
            QRadioButton:pressed {
                background-color: #d0e6ff;
            }
            QRadioButton:disabled {
                background-color: #f0f0f0;
                color: #888888;
            }
            QRadioButton:checked {
                background-color: #2a2a2a;   /* 🔹 Light mode selected color */
                color: #000000;
                font-weight: bold;
            }











        )";
    }

    w->setStyleSheet(style);
}



QString helpText = R"(
<h2 style="text-align: center; text-decoration: underline;">Welcome to iModem!</h2>

<h3>Configuration</h3>
<ul>
  <li><b>IP Address:</b> Enter the device's IP address.<br>Example: 192.168.4.210</li>
  <li><b>Port:</b> Specify the port number for communication.<br>Example: 8080</li>
  <li><b>Select Channel:</b> Choose between Channel One or Channel Two.<br>Determines communication channel.</li>
  <li><b>No. of Devices:</b> Indicate number of devices to connect.<br>Example: 1</li>
  <li><b>Source Call Sign:</b> Example: 12345-1</li>
  <li><b>Destination Call Sign:</b> Example: ABCDE-2</li>
  <li><b>Encryption:</b>
    <ul>
      <li>None: No encryption.</li>
      <li>XOR: Basic encryption.</li>
      <li>AES 256 PSK: Secure with pre-shared key.</li>
      <li>AES 256 Hex Key: Secure with hex key.</li>
    </ul>
  </li>
</ul>

<h3>Buttons</h3>
<ul>
  <li><b>Connect and Configure:</b> Apply settings & connect.</li>
  <li><b>Load:</b> Load saved configuration.</li>
  <li><b>Save:</b> Save current settings.</li>
  <li><b>Apply:</b> Apply changes.</li>
  <li><b>Default:</b> Reset to default.</li>
</ul>

<h3>Messaging</h3>
<p>Displays chat history with timestamps and input field for new messages.</p>

<h3>File Transfer</h3>
<ul>
  <li><b>Sending Status:</b> Shows file name, size & progress.</li>
  <li><b>Receiving Status:</b> Same details for incoming files.</li>
  <li><b>Browse / Send File:</b> Select & send files.</li>
</ul>

<h4>Tips</h4>
<ul>
  <li>Ensure network connectivity before file transfer.</li>
  <li>Monitor progress bars.</li>
</ul>

<h3>Settings</h3>
<ul>
  <li><b>Theme Selection:</b> Light / Dark / System default.</li>
  <li><b>Chat Management:</b> Export chat as TXT, CSV, PDF.</li>
  <li><b>Backup & Recovery:</b> Save or restore chats.</li>
  <li><b>Sound Settings:</b> Sound ON/OFF.</li>
  <li><b>Reset Option:</b> Reset to default.</li>
  <li><b>Button Text Visibility:</b> Hide button text.</li>
  <li><b>Shortcut Option:</b> Configure shortcuts.</li>
</ul>

<h3>Log Out</h3>
<p>Sign out of the application.</p>
)";


QString  Theme::helpTxt()
{
    return helpText;
}
