#include "janela.h"
#include "formwindow.h"
#include <QPushButton>
#include <QVBoxLayout>
#include <QMenuBar>
#include <QMenu>
#include <QWidget>

Janela::Janela(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Exemplo Qt + CMake 🖥️");

    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(centralWidget);

    QPushButton *botao = new QPushButton("Abrir Formulário", this);
    layout->addWidget(botao);

    connect(botao, &QPushButton::clicked, this, []() {
        auto *form = new FormWindow();
        form->show();
    });

    centralWidget->setLayout(layout);
    setCentralWidget(centralWidget);

    criarMenu();
}

void Janela::criarMenu() {
    QMenu *menuArquivo = menuBar()->addMenu("Arquivo");

    QAction *acaoSair = new QAction("Sair", this);
    connect(acaoSair, &QAction::triggered, this, &QMainWindow::close);

    menuArquivo->addAction(acaoSair);
}
