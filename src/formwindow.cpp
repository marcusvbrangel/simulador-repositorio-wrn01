#include "formwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFormLayout>
#include <QPushButton>
#include <QLabel>
#include <QPainter>
#include <QScrollArea>
#include <QComboBox>
#include <QFileDialog>
#include <QMessageBox>
#include <QPixmap>
#include <QPdfWriter>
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
    
    // Novos campos para multi-declínio
    cmbTipoDeclinio = new QComboBox();
    cmbTipoDeclinio->addItem("Exponencial");
    cmbTipoDeclinio->addItem("Hiperbólico");
    cmbTipoDeclinio->addItem("Harmônico");
    cmbTipoDeclinio->setMaximumWidth(larguraReduzida);
    connect(cmbTipoDeclinio, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &FormWindow::onTipoDeclinioChanged);
    formLayout->addRow("Tipo de Declínio:", cmbTipoDeclinio);
    
    txtParametroB = new QLineEdit("1.5");
    txtParametroB->setMaximumWidth(larguraReduzida);
    txtParametroB->setEnabled(false); // Inicialmente desabilitado
    formLayout->addRow("Parâmetro 'b' (Hiperbólico):", txtParametroB);

    group->setLayout(formLayout);

    // Botões de ação principais
    QPushButton *btnSimular = new QPushButton("Simular");
    btnSimular->setFixedWidth(150);
    connect(btnSimular, &QPushButton::clicked, this, &FormWindow::simular);
    
    QPushButton *btnLimpar = new QPushButton("Limpar");
    btnLimpar->setFixedWidth(150);
    connect(btnLimpar, &QPushButton::clicked, this, &FormWindow::limpar);
    
    QPushButton *btnSair = new QPushButton("Sair");
    btnSair->setFixedWidth(150);
    connect(btnSair, &QPushButton::clicked, this, &QWidget::close);
    
    // Botões de exportação
    QPushButton *btnSalvarPNG = new QPushButton("Salvar PNG");
    btnSalvarPNG->setFixedWidth(150);
    connect(btnSalvarPNG, &QPushButton::clicked, this, &FormWindow::salvarGraficoPNG);
    
    QPushButton *btnExportarPDF = new QPushButton("Exportar PDF");
    btnExportarPDF->setFixedWidth(150);
    connect(btnExportarPDF, &QPushButton::clicked, this, &FormWindow::exportarGraficoPDF);
    
    QHBoxLayout *botoesLayout = new QHBoxLayout();
    botoesLayout->addWidget(btnSimular);
    botoesLayout->addWidget(btnLimpar);
    botoesLayout->addWidget(btnSair);
    botoesLayout->addStretch();
    
    QHBoxLayout *exportLayout = new QHBoxLayout();
    exportLayout->addWidget(btnSalvarPNG);
    exportLayout->addWidget(btnExportarPDF);
    exportLayout->addStretch();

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
    mainLayout->addLayout(exportLayout);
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
    double qi = txtVazaoInicial->text().toDouble();
    double Di = txtFatorDeclinio->text().toDouble();
    double b = txtParametroB->text().toDouble();
    int anos = 10;

    // Criar três séries para comparação
    auto *seriesExponencial = new QLineSeries();
    auto *seriesHiperbolico = new QLineSeries();
    auto *seriesHarmonico = new QLineSeries();
    
    seriesExponencial->setName("Exponencial");
    seriesHiperbolico->setName("Hiperbólico (b=" + QString::number(b, 'f', 1) + ")");
    seriesHarmonico->setName("Harmônico");

    txtResultados->clear();
    txtResultados->append("Ano\tExponencial\tHiperbólico\tHarmônico");

    for (int t = 0; t <= anos; ++t) {
        double qtExp = calcularDeclinioExponencial(qi, Di, t);
        double qtHip = calcularDeclinioHiperbolico(qi, Di, b, t);
        double qtHar = calcularDeclinioHarmonico(qi, Di, t);
        
        seriesExponencial->append(t, qtExp);
        seriesHiperbolico->append(t, qtHip);
        seriesHarmonico->append(t, qtHar);
        
        txtResultados->append(QString::number(t) + "\t" + 
                            QString::number(qtExp, 'f', 2) + "\t" +
                            QString::number(qtHip, 'f', 2) + "\t" +
                            QString::number(qtHar, 'f', 2));
    }

    auto *chart = new QChart();
    chart->addSeries(seriesExponencial);
    chart->addSeries(seriesHiperbolico);
    chart->addSeries(seriesHarmonico);
    chart->setTitle("Comparação de Curvas de Declínio");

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
    
    seriesExponencial->attachAxis(axisX);
    seriesExponencial->attachAxis(axisY);
    seriesHiperbolico->attachAxis(axisX);
    seriesHiperbolico->attachAxis(axisY);
    seriesHarmonico->attachAxis(axisX);
    seriesHarmonico->attachAxis(axisY);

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
    cmbTipoDeclinio->setCurrentIndex(0); // Exponencial
    txtParametroB->setText("1.5");
    txtParametroB->setEnabled(false);
    txtResultados->clear();
    auto *emptyChart = new QChart();
    emptyChart->setTitle("Curva de Produção");
    chartView->setChart(emptyChart);
}

void FormWindow::onTipoDeclinioChanged() {
    int index = cmbTipoDeclinio->currentIndex();
    // Habilitar parâmetro 'b' apenas para declínio hiperbólico (index 1)
    txtParametroB->setEnabled(index == 1);
}

double FormWindow::calcularDeclinioExponencial(double qi, double Di, double t) {
    return qi * std::exp(-Di * t);
}

double FormWindow::calcularDeclinioHiperbolico(double qi, double Di, double b, double t) {
    return qi / std::pow(1 + b * Di * t, 1.0 / b);
}

double FormWindow::calcularDeclinioHarmonico(double qi, double Di, double t) {
    return qi / (1 + Di * t);
}

void FormWindow::salvarGraficoPNG() {
    QString fileName = QFileDialog::getSaveFileName(this, 
        "Salvar Gráfico como PNG", 
        "grafico_declinio.png", 
        "Arquivos PNG (*.png)");
    
    if (!fileName.isEmpty()) {
        QPixmap pixmap = chartView->grab();
        if (pixmap.save(fileName, "PNG")) {
            QMessageBox::information(this, "Sucesso", "Gráfico salvo como PNG com sucesso!");
        } else {
            QMessageBox::warning(this, "Erro", "Falha ao salvar o gráfico como PNG.");
        }
    }
}

void FormWindow::exportarGraficoPDF() {
    QString fileName = QFileDialog::getSaveFileName(this, 
        "Exportar Gráfico como PDF", 
        "grafico_declinio.pdf", 
        "Arquivos PDF (*.pdf)");
    
    if (!fileName.isEmpty()) {
        QPdfWriter pdfWriter(fileName);
        pdfWriter.setPageSize(QPageSize::A4);
        pdfWriter.setPageMargins(QMarginsF(20, 20, 20, 20), QPageLayout::Millimeter);
        
        QPainter painter(&pdfWriter);
        
        // Renderizar o gráfico no PDF
        chartView->render(&painter);
        
        painter.end();
        QMessageBox::information(this, "Sucesso", "Gráfico exportado como PDF com sucesso!");
    }
}
