#include "formwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFormLayout>
#include <QPushButton>
#include <QLabel>
#include <QPainter>
#include <QScrollArea>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QValueAxis>
#include <QtCharts/QLineSeries>
#include <cmath>

// Qt6 uses QtCharts namespace - no using declaration needed

FormWindow::FormWindow(QWidget *parent) : QWidget(parent) {
    setWindowTitle("Propriedades do Reservatório e Fluidos");
    resize(1100, 900);

    // Layout principal da janela
    QVBoxLayout *windowLayout = new QVBoxLayout(this);
    
    // Área de rolagem
    QScrollArea *scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    
    // Widget de conteúdo dentro da scroll area
    QWidget *contentWidget = new QWidget();
    QVBoxLayout *mainLayout = new QVBoxLayout(contentWidget);

    // Descrição do cálculo
    QLabel *lblDescricao = new QLabel("Calculo da estimativa do OOIP (Oil Originally In Place — volume original de óleo no reservatório) por um balanço volumétrico simples");
    lblDescricao->setWordWrap(true);
    lblDescricao->setStyleSheet("QLabel { font-weight: bold; color: #2c3e50; margin: 10px; padding: 10px; background-color: #ecf0f1; border-radius: 5px; }");
    mainLayout->addWidget(lblDescricao);

    // Grupo de propriedades
    QGroupBox *group = new QGroupBox("Propriedades do Reservatório e Fluidos");
    QFormLayout *formLayout = new QFormLayout();

    txtPorosidade      = new QLineEdit("0.25");
    txtPermeabilidade  = new QLineEdit("100");
    txtArea            = new QLineEdit("640");
    txtEspessura       = new QLineEdit("50");
    txtViscosidade     = new QLineEdit("2.0");
    txtSaturacaoAgua   = new QLineEdit("0.2");
    txtVazaoInicial    = new QLineEdit("1000");
    txtFatorDeclinio   = new QLineEdit("0.1");

    // Reduzir largura das caixas de texto para 1/3 do tamanho
    int larguraReduzida = 120; // Aproximadamente 1/3 da largura padrão
    txtPorosidade->setMaximumWidth(larguraReduzida);
    txtPermeabilidade->setMaximumWidth(larguraReduzida);
    txtArea->setMaximumWidth(larguraReduzida);
    txtEspessura->setMaximumWidth(larguraReduzida);
    txtViscosidade->setMaximumWidth(larguraReduzida);
    txtSaturacaoAgua->setMaximumWidth(larguraReduzida);
    txtVazaoInicial->setMaximumWidth(larguraReduzida);
    txtFatorDeclinio->setMaximumWidth(larguraReduzida);

    formLayout->addRow("Porosidade (0-1):", txtPorosidade);
    formLayout->addRow("Permeabilidade (mD):", txtPermeabilidade);
    formLayout->addRow("Área (acres):", txtArea);
    formLayout->addRow("Espessura (pés):", txtEspessura);
    formLayout->addRow("Viscosidade (cP):", txtViscosidade);
    formLayout->addRow("Sat. de Água Inicial (0-1):", txtSaturacaoAgua);
    formLayout->addRow("Vazão Inicial (bbl/dia):", txtVazaoInicial);
    formLayout->addRow("Fator de Declínio (1/ano):", txtFatorDeclinio);

    group->setLayout(formLayout);

    // Botões de ação
    QPushButton *btnSimular = new QPushButton("Simular");
    btnSimular->setFixedWidth(150);
    connect(btnSimular, &QPushButton::clicked, this, &FormWindow::simular);
    
    QPushButton *btnLimpar = new QPushButton("Limpar");
    btnLimpar->setFixedWidth(150);
    connect(btnLimpar, &QPushButton::clicked, this, &FormWindow::limpar);
    
    QPushButton *btnSair = new QPushButton("Sair");
    btnSair->setFixedWidth(150);
    connect(btnSair, &QPushButton::clicked, this, &QWidget::close);
    
    QHBoxLayout *botoesLayout = new QHBoxLayout();
    botoesLayout->addWidget(btnSimular);
    botoesLayout->addWidget(btnLimpar);
    botoesLayout->addWidget(btnSair);
    botoesLayout->addStretch();

    // Área de resultados
    QLabel *lblResultados = new QLabel("Resultados:");
    txtResultados = new QTextEdit();
    txtResultados->setReadOnly(true);
    txtResultados->setMinimumHeight(150);

    // Área de gráfico
    chartView = new QChartView();
    chartView->setMinimumHeight(400);
    chartView->setRenderHint(QPainter::Antialiasing);

    mainLayout->addWidget(group);
    mainLayout->addLayout(botoesLayout);
    mainLayout->addWidget(lblResultados);
    mainLayout->addWidget(txtResultados);
    mainLayout->addWidget(chartView);

    // Configurar o conteúdo na scroll area
    contentWidget->setLayout(mainLayout);
    scrollArea->setWidget(contentWidget);
    
    // Adicionar scroll area ao layout da janela
    windowLayout->addWidget(scrollArea);
    setLayout(windowLayout);
}

void FormWindow::simular() {
    double qi   = txtVazaoInicial->text().toDouble();
    double Di   = txtFatorDeclinio->text().toDouble();
    int anos    = 10; // simular 10 anos

    auto *series = new QLineSeries();
    series->setName("Produção (bbl/dia)");

    txtResultados->clear();
    txtResultados->append("Ano\tProdução (bbl/dia)");

    for (int t = 0; t <= anos; ++t) {
        double qt = qi * std::exp(-Di * t); // Declínio exponencial simples
        series->append(t, qt);
        txtResultados->append(QString::number(t) + "\t" + QString::number(qt, 'f', 2));
    }

    auto *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Curva de Produção");

    auto *axisX = new QValueAxis();
    axisX->setTitleText("Ano");
    axisX->setLabelFormat("%d");
    axisX->setRange(0, anos);
    axisX->setTickCount(anos + 1);

    auto *axisY = new QValueAxis();
    axisY->setTitleText("Produção (bbl/dia)");
    axisY->setLabelFormat("%.0f");

    chart->addAxis(axisX, Qt::AlignBottom);
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisX);
    series->attachAxis(axisY);

    chartView->setChart(chart);
}

void FormWindow::limpar() {
    txtPorosidade->setText("0.25");
    txtPermeabilidade->setText("100");
    txtArea->setText("640");
    txtEspessura->setText("50");
    txtViscosidade->setText("2.0");
    txtSaturacaoAgua->setText("0.2");
    txtVazaoInicial->setText("1000");
    txtFatorDeclinio->setText("0.1");
    txtResultados->clear();
    auto *emptyChart = new QChart();
    emptyChart->setTitle("Curva de Produção");
    chartView->setChart(emptyChart);
}
