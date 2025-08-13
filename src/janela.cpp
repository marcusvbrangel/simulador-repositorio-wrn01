#include "janela.h"
#include "formwindow.h"
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QWidget>

Janela::Janela(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("Simulador de Reservatório");
    // largura / altura
    // resize(600, 200);
    setFixedSize(1100, 900);

    QWidget *centralWidget = new QWidget(this);
    auto *layout = new QVBoxLayout(centralWidget);

    // Layout horizontal para posicionar botão à esquerda no topo
    auto *topLayout = new QHBoxLayout();
    auto *botao = new QPushButton("Abrir Formulário", this);
    botao->setFixedWidth(144); // Aumentado em 20% (120 + 20% = 144)
    topLayout->addWidget(botao);
    topLayout->addStretch(); // Empurra o botão para a esquerda
    
    layout->addLayout(topLayout);
    layout->addStretch(); // Empurra todo o conteúdo para o topo

    // Abre o formulário; usa 'this' como pai e libera memória ao fechar
    connect(botao, &QPushButton::clicked, this, [this]() {
        auto *form = new FormWindow(this);
        form->setAttribute(Qt::WA_DeleteOnClose, true);
        form->show();
    });

    centralWidget->setLayout(layout);
    setCentralWidget(centralWidget);
}
