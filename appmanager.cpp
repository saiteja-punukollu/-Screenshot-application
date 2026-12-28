#include<QMainWindow>
#include<QWidget>
#include<QVBoxLayout>
#include<QLabel>
#include<QPushButton>
#include"takess.cpp"

class AppManager{

public:

    AppManager()
    {
        setupUI();
    }

    void showWindow()
    {
        mainWindow->show();
    }


private:

    QMainWindow *mainWindow;
    QWidget *centralWidget;
    QVBoxLayout *mainLayout;
    QLabel *titleLabel;
    QPushButton *ssButton;

    void setupUI()
    {

        mainWindow = new QMainWindow;
        mainWindow->setWindowTitle("My Application");
        mainWindow->resize(400,300);


        centralWidget = new QWidget(mainWindow);
        mainLayout = new QVBoxLayout;


        titleLabel = new QLabel("Screenshot Application");
        titleLabel->setAlignment(Qt::AlignCenter);
        titleLabel->setStyleSheet("font-size:24px;color:blue");
        mainLayout->addWidget(titleLabel);

        ssButton = new QPushButton("Take Screenshot");
        ssButton->setStyleSheet("font-size:15px;color:white;background-color:green");
        mainLayout->addWidget(ssButton);

        QObject::connect(ssButton,&QPushButton::clicked,[=]()
        {
            SsHandler *handler = new SsHandler(mainWindow,ssButton);
            handler->startSSSession();

        });

        centralWidget->setLayout(mainLayout);
        centralWidget->setStyleSheet("color: black; background-color: white;");
        mainWindow->setCentralWidget(centralWidget);
    }
};