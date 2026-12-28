#include<QPushButton>
#include<QFileDialog>
#include<QScreen>
#include<QTimer>
#include<QDateTime>
#include<QShortcut>
#include<QDebug>

class SsHandler{

public:

    SsHandler(QWidget *mainWindow,QPushButton *button) : mainWindow(mainWindow),ssButton(button)
    {

    }

    void startSSSession()
    {
        saveDirectory = QFileDialog::getExistingDirectory(mainWindow,"Choose Directory","");

        if(!saveDirectory.isEmpty())
        {
            QShortcut *shortcut = new QShortcut(QKeySequence("T"),mainWindow);
            QObject::connect(shortcut,&QShortcut::activated,[=](){
                takeScreenshotAfterMinimizing();
            });

            ssButton->setText("Press 'T' to Take Screenshot");
            ssButton->setEnabled(false);

        }
    }

private:

    QWidget *mainWindow;
    QPushButton *ssButton;
    QString saveDirectory;

    void takeScreenshotAfterMinimizing()
    {
        mainWindow->showMinimized();

        QTimer::singleShot(500,[=]()
        {
            QScreen *screen = QGuiApplication::primaryScreen();
            if(!screen)
                return;

            QPixmap screenshot = screen->grabWindow(0);
            QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
            QString filePath = saveDirectory +"/Screenshot" + timestamp + ".png";
            if(screenshot.save(filePath))
                qDebug()<<"Screenshot saved to:"<<filePath;
            else
                qDebug()<<"Failed to save the screenshot.";

            mainWindow->showNormal();

        });
    }
};