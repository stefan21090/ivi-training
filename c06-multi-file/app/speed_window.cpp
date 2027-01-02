#include <QApplication>
#include <QLabel>
#include <QVBoxLayout>
#include <QWidget>
#include <QTimer>

#include <iostream>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("Cruscotto");
    window.resize(400, 200);

    // mette gli elementi in colonna dentro la finestra
    auto* layout = new QVBoxLayout(&window);

    int speed_kmh=0, updates=0;

    auto* speedLabel = new QLabel("Velocita: 0 km/h");
    layout->addWidget(speedLabel);

    auto* updatesLabel = new QLabel("Aggiornamenti: 0");
    layout->addWidget(updatesLabel);

    auto* timer = new QTimer(&window);
    QObject::connect(timer, &QTimer::timeout, [&speed_kmh, &updates, timer, speedLabel, updatesLabel]() {
        speed_kmh+=10;
        updates++;
        speedLabel->setText(QString("Velocita: %1 km/h").arg(speed_kmh));
        updatesLabel->setText(QString("Aggiornamenti: %1").arg(updates));
        if(speed_kmh == 50){
            timer->stop();
        }
    });
    timer->start(500);

    window.show();

    std::cout << "Finestra aperta\n";
    int result = app.exec();
    std::cout << "Finestra chiusa\n";
    return result;
}
