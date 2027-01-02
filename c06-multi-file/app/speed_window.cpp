#include <QApplication>
#include <QLabel>
#include <QVBoxLayout>
#include <QWidget>

#include <iostream>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("Cruscotto");
    window.resize(400, 200);

    // mette gli elementi in colonna dentro la finestra
    auto* layout = new QVBoxLayout(&window);

    auto* speedLabel = new QLabel("Velocita: 0 km/h");
    layout->addWidget(speedLabel);

    auto* updatesLabel = new QLabel("Aggiornamenti: 0");
    layout->addWidget(updatesLabel);

    window.show();

    std::cout << "Finestra aperta\n";
    int result = app.exec();
    std::cout << "Finestra chiusa\n";
    return result;
}
