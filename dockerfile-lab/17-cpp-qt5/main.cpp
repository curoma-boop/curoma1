#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("Qt5 Application in Docker — Тимур");
    window.resize(460, 220);
    window.setStyleSheet("background-color: #1e293b; color: #f8fafc;");

    QVBoxLayout *layout = new QVBoxLayout(&window);
    layout->setContentsMargins(24, 24, 24, 24);
    layout->setSpacing(14);

    QLabel *title = new QLabel("Привет из Qt5 в Docker!");
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet("font-size: 20px; font-weight: bold; color: #38bdf8;");

    QLabel *info = new QLabel(QString("Версия Qt: %1 | Выполнил: Тимур").arg(qVersion()));
    info->setAlignment(Qt::AlignCenter);
    info->setStyleSheet("font-size: 14px; color: #cbd5e1;");

    QPushButton *btn = new QPushButton("Закрыть");
    btn->setStyleSheet("background-color: #0284c7; color: white; padding: 8px 16px; border-radius: 6px; font-size: 14px;");
    QObject::connect(btn, &QPushButton::clicked, &app, &QApplication::quit);

    layout->addWidget(title);
    layout->addWidget(info);
    layout->addWidget(btn);

    window.show();
    return app.exec();
}
