#ifndef THEME_H
#define THEME_H

#include <QApplication>
#include <QMainWindow>
#include <QAbstractNativeEventFilter>
#include <QPalette>
#include <QSettings>
#include <windows.h>


class Theme
{
public:
    Theme();
public:
    bool isWindowsDarkMode();
    void applyThemeWithStyleSheet(QWidget *w,int themenumber);
    void applySystemTheme(QWidget *w);
    void applyThemeWithStyleSheet();

    QString helpTxt();
};

#endif // THEME_H
