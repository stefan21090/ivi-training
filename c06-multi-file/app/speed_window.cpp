#include "frame_queue.h"
#include "speed_signal.h"

#include <chrono>
#include <functional>
#include <thread>

#include <QApplication>
#include <QLabel>
#include <QVBoxLayout>
#include <QWidget>
#include <QTimer>

#include <iostream>

void receiveSpeed(FrameQueue& queue){
    for(int i = 1; i < 6; ++i){
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        CanFrame frame{0x100, 0, {}};
        writeSpeed(frame, i*10);
        queue.push(frame);
    }
    queue.close();
}

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("Cruscotto");
    window.resize(400, 200);

    // mette gli elementi in colonna dentro la finestra
    auto* layout = new QVBoxLayout(&window);

    int updates=0;
    FrameQueue queue;
    std::thread receiver(receiveSpeed, std::ref(queue));

    auto* speedLabel = new QLabel("Velocita: 0 km/h");
    layout->addWidget(speedLabel);

    auto* updatesLabel = new QLabel("Aggiornamenti: 0");
    layout->addWidget(updatesLabel);

    auto* timer = new QTimer(&window);
    QObject::connect(timer, &QTimer::timeout, [&queue, &updates, speedLabel, updatesLabel]() {
        CanFrame frame{0, 0, {}};
        while(queue.tryPop(frame)){
            updates++;
            speedLabel->setText(QString("Velocita: %1 km/h").arg(readSpeed(frame)));
            updatesLabel->setText(QString("Aggiornamenti: %1").arg(updates));
        }
    });
    timer->start(33);

    window.show();

    std::cout << "Finestra aperta\n";
    int result = app.exec();
    receiver.join();
    std::cout << "Finestra chiusa\n";
    return result;
}
