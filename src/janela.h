#pragma once
#include <QMainWindow>

class Janela : public QMainWindow {
    Q_OBJECT
public:
    Janela(QWidget *parent = nullptr);

private:
    void criarMenu();
};
