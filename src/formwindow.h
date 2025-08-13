#pragma once
#include <QWidget>
#include <QLineEdit>
#include <QTextEdit>
#include <QFrame>
#include <QtGlobal>
#include <QtCharts/QChartView>

// QtCharts namespace may not be available in all builds

class FormWindow : public QWidget {
    Q_OBJECT
public:
    explicit FormWindow(QWidget *parent = nullptr);

private slots:
    void simular();
    void limpar();

private:
    // Campos
    QLineEdit *txtPorosidade;
    QLineEdit *txtPermeabilidade;
    QLineEdit *txtArea;
    QLineEdit *txtEspessura;
    QLineEdit *txtViscosidade;
    QLineEdit *txtSaturacaoAgua;
    QLineEdit *txtVazaoInicial;
    QLineEdit *txtFatorDeclinio;

    QTextEdit *txtResultados;
    QChartView *chartView;
};
