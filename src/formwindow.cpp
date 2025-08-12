#include "formwindow.h"
#include <QVBoxLayout>
#include <QGroupBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QTextEdit>
#include <QFrame>

FormWindow::FormWindow(QWidget *parent) : QWidget(parent) {
    setWindowTitle("Propriedades do Reservatório e Fluidos");
    resize(800, 600);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // Grupo de propriedades
    QGroupBox *group = new QGroupBox("Propriedades do Reservatório e Fluidos");
    QFormLayout *formLayout = new QFormLayout();

    formLayout->addRow("Porosidade (0-1):", new QLineEdit("0.25"));
    formLayout->addRow("Permeabilidade (mD):", new QLineEdit("100"));
    formLayout->addRow("Área (acres):", new QLineEdit("640"));
    formLayout->addRow("Espessura (pés):", new QLineEdit("50"));
    formLayout->addRow("Viscosidade (cP):", new QLineEdit("2.0"));
    formLayout->addRow("Sat. de Água Inicial (0-1):", new QLineEdit("0.2"));
    formLayout->addRow("Vazão Inicial (bbl/dia):", new QLineEdit("1000"));
    formLayout->addRow("Fator de Declínio (1/ano):", new QLineEdit("0.1"));

    group->setLayout(formLayout);

    // Botão de simulação
    QPushButton *btnSimular = new QPushButton("Simular");

    // Área de resultados
    QLabel *lblResultados = new QLabel("Resultados:");
    QTextEdit *txtResultados = new QTextEdit();
    txtResultados->setReadOnly(true);

    // Área de gráfico (placeholder)
    QFrame *chartArea = new QFrame();
    chartArea->setFixedHeight(300);
    chartArea->setStyleSheet("background-color: white; border: 1px solid gray;");

    mainLayout->addWidget(group);
    mainLayout->addWidget(btnSimular);
    mainLayout->addWidget(lblResultados);
    mainLayout->addWidget(txtResultados);
    mainLayout->addWidget(chartArea);

    setLayout(mainLayout);
}
