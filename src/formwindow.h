#pragma once
#include <QWidget>
#include <QLineEdit>
#include <QTextEdit>
#include <QFrame>
#include <QComboBox>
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
    void onTipoDeclinioChanged();
    void salvarGraficoPNG();
    void exportarGraficoPDF();

private:
    enum TipoDeclinio {
        EXPONENCIAL = 0,
        HIPERBOLICO = 1,
        HARMONICO = 2
    };
    
    // Campos originais
    QLineEdit *txtPorosidade;
    QLineEdit *txtPermeabilidade;
    QLineEdit *txtArea;
    QLineEdit *txtEspessura;
    QLineEdit *txtViscosidade;
    QLineEdit *txtSaturacaoAgua;
    QLineEdit *txtVazaoInicial;
    QLineEdit *txtFatorDeclinio;
    
    // Novos campos para multi-declínio
    QComboBox *cmbTipoDeclinio;
    QLineEdit *txtParametroB;

    QTextEdit *txtResultados;
    QChartView *chartView;
    
    // Métodos auxiliares para cálculo
    double calcularDeclinioExponencial(double qi, double Di, double t);
    double calcularDeclinioHiperbolico(double qi, double Di, double b, double t);
    double calcularDeclinioHarmonico(double qi, double Di, double t);
};
