# MeuProjetoQt — Documentação para desenvolvedores

> Versão: 1.0

Esta documentação foi escrita para **dar a um novo desenvolvedor tudo o que ele precisa** para baixar, compilar, executar e estender o projeto `MeuProjetoQt`. Está em **Português (pt-BR)** e cobre dependências, build com CMake, uso do Qt (Qt5/Qt6), troubleshooting e dicas de desenvolvimento.

---

# Sumário

1. Visão geral do projeto
2. Estrutura do repositório
3. Tecnologias e dependências
4. Requisitos mínimos (software)
5. Instalação das dependências (passo-a-passo)

   * Ubuntu / Debian
   * Fedora
   * macOS
   * Windows
6. Como o CMake funciona neste projeto (explicação do `CMakeLists.txt`)
7. Build — passo-a-passo (CLI)
8. Build com Qt Creator
9. Executar / Debug
10. Uso do projeto (o que cada janela faz)
11. Como estender o projeto (adicionar arquivos, módulos, etc.)
12. Salvar / carregar parâmetros, exportar CSV/PDF/PNG (onde estão as funções)
13. Dicas de troubleshooting comuns
14. Boas práticas, estilo de código e contribuição
15. Recursos adicionais

---

# 1. Visão geral do projeto

`MeuProjetoQt` é um aplicativo de demonstração em C++ usando **Qt Widgets** e **Qt Charts**. É um utilitário de simulação de produção para reservatórios onde o usuário pode:

* Inserir parâmetros do reservatório (porosidade, permeabilidade, área, espessura, viscosidade, saturação, vazão inicial e fator de declínio).
* Escolher tipo(s) de declínio: **Exponencial**, **Hiperbólico** e **Harmônico**.
* Simular produção ao longo do tempo (ajustando anos e passo).
* Visualizar múltiplas séries no mesmo gráfico (comparação entre modelos).
* Hover nos pontos do gráfico para ver tooltips.
* Zoom (roda do mouse) e pan (arrastar com botão esquerdo) no gráfico.
* Salvar gráfico em **PNG**/**PDF** (ao salvar o gráfico, gera automaticamente um CSV com os dados).
* Salvar/carregar conjuntos de parâmetros em **JSON**.

O objetivo é ser um exemplo funcional e uma base para quem quer construir aplicações científicas/engenheiras com Qt e CMake.

---

# 2. Estrutura do repositório

```
meu_projeto_qt/
├── CMakeLists.txt
├── README.md
├── src/
│   ├── main.cpp
│   ├── janela.h
│   ├── janela.cpp
│   ├── formwindow.h
│   └── formwindow.cpp
└── build/   # gerado localmente ao rodar cmake
```

* `main.cpp`: inicializa QApplication e abre a janela principal.
* `janela.*`: janela principal (botão que abre o formulário avançado).
* `formwindow.*`: toda a lógica do formulário, simulação, plotting, salvar/abrir.
* `CMakeLists.txt`: configuração do CMake (detecta Qt6 ou Qt5 e linka Charts + Widgets).

---

# 3. Tecnologias e dependências

**Linguagem**: C++ (padrão C++17)

**Frameworks / Bibliotecas principais**:

* **Qt Widgets** — criação de interfaces (QApplication, QMainWindow, QWidget, QPushButton, QLineEdit, QTextEdit, etc.).
* **Qt Charts** — charts/plot (`QChart`, `QLineSeries`, `QChartView`).
* **Qt Core / Qt Gui** — funcionalidades básicas (JSON, arquivos, painter, QPixmap, QPdfWriter).

**Ferramentas**:

* **CMake** (>= 3.10 recomendado)
* **Compilador**: g++ / clang++ (Linux/macOS) ou MSVC / MinGW (Windows)
* **Qt**: Qt5 (ex: 5.12+) ou Qt6 (ex: 6.2+). O projeto detecta Qt6 e, se não achar, tenta Qt5.

**Pacotes de desenvolvimento (nomes genéricos)**:

* Qt Widgets dev (qtbase5-dev / qt6-base-dev)
* Qt Charts dev (libqt5charts5-dev / libqt6charts6-dev)
* cmake, build-essential / make / ninja

---

# 4. Requisitos mínimos (software)

* CMake >= 3.10 (recomendado 3.15+)
* Qt5.12+ ou Qt6.2+
* Compilador C++ compatível com C++17
* Para Linux: `build-essential` (gcc/g++), `cmake` e os pacotes `qt*-dev` e `libqt*charts*-dev`.

---

# 5. Instalação das dependências (passo-a-passo)

Abaixo estão instruções rápidas para os sistemas mais comuns.

## Ubuntu / Debian (apt)

**Qt6 (recomendado se disponível no seu SO)**

```bash
sudo apt update
sudo apt install -y cmake build-essential qt6-base-dev libqt6charts6-dev
```

**Qt5** (se preferir Qt5):

```bash
sudo apt update
sudo apt install -y cmake build-essential qtbase5-dev libqt5charts5-dev
```

> Observação: nomes de pacotes podem variar entre versões e distribuições. Em distribuições antigas alguns pacotes podem não existir (ex.: `libqt6charts6-dev` só em repositórios mais novos). Use `apt search qt6 charts` para confirmar.

## Fedora (dnf)

```bash
sudo dnf install -y cmake gcc-c++ qt5-qtbase-devel qt5-qtcharts-devel
# ou para Qt6 (se disponível): qt6-qtbase-devel qt6-qtcharts-devel
```

## macOS

Opções:

1. **Qt Installer (recomendado)** — baixe o instalador oficial em [https://www.qt.io/download](https://www.qt.io/download) e instale o kit (Qt6 ou Qt5). Depois aponte `CMAKE_PREFIX_PATH` para a root do Qt.

2. **Homebrew** (pode instalar `qt` mas nem sempre traz Charts prontos):

```bash
brew install qt
# anote `$(brew --prefix qt)` para usar como CMAKE_PREFIX_PATH
```

## Windows

1. Baixe e instale o **Qt Online Installer** ([https://www.qt.io/download](https://www.qt.io/download)). Escolha uma versão (Qt6 ou Qt5) e o kit (MSVC ou MinGW).
2. Instale CMake ([https://cmake.org/download/](https://cmake.org/download/)) e um compilador (MSVC via Visual Studio ou MinGW).
3. No CMake, você pode apontar `CMAKE_PREFIX_PATH` para a pasta onde o Qt está instalado (ex.: `C:\Qt\6.5.0\msvc2019_64\lib\cmake`).

### Exemplo de CMAKE\_PREFIX\_PATH (Windows)

```powershell
cmake -S . -B build -D CMAKE_PREFIX_PATH="C:/Qt/6.5.0/msvc2019_64/lib/cmake"
```

---

# 6. Como o CMake funciona neste projeto (explicando o `CMakeLists.txt`)

Trechos importantes do `CMakeLists.txt` e o que fazem:

```cmake
find_package(Qt6 COMPONENTS Widgets Charts QUIET)
if(Qt6_FOUND)
    set(QT_LIBS Qt6::Widgets Qt6::Charts)
else()
    find_package(Qt5 COMPONENTS Widgets Charts REQUIRED)
    set(QT_LIBS Qt5::Widgets Qt5::Charts)
endif()

add_executable(meu_projeto_qt ${SOURCES} ${HEADERS})
target_link_libraries(meu_projeto_qt ${QT_LIBS})
```

* `find_package(Qt6 COMPONENTS Widgets Charts QUIET)`: tenta localizar Qt6. Se for encontrado usamos `Qt6::Widgets` e `Qt6::Charts`.
* Se Qt6 não for encontrado, ele procura Qt5. Isso permite compatibilidade com ambos.
* `target_link_libraries(... ${QT_LIBS})` faz o link com os módulos do Qt necessários (e ativa automoc/automoc/autorcc quando apropriado).

**Dicas**:

* Se o `find_package` não encontra Qt no sistema (por exemplo quando o Qt foi instalado via instalador em Windows), indique `-DCMAKE_PREFIX_PATH` apontando para a pasta `lib/cmake` do Qt.
* Use geradores como `Ninja` ou `Unix Makefiles`, dependendo do ambiente.

---

# 7. Build — passo-a-passo (CLI)

Assumindo que você já tem Qt e CMake instalados e as variáveis corretas configuradas:

```bash
# criar pasta build (fora da src) e gerar os arquivos de build
mkdir -p build
cd build
cmake ..
# ou para gerar com especificações (Release)
# cmake -S . -B build -DCMAKE_BUILD_TYPE=Release

# compilar
cmake --build . --config Release

# executar
# Linux/macOS
./meu_projeto_qt
# Windows
meu_projeto_qt.exe
```

### Se o CMake não encontra o Qt

Forneça `CMAKE_PREFIX_PATH`:

```bash
cmake -S . -B build -D CMAKE_PREFIX_PATH="/opt/Qt/6.5.0/gcc_64/lib/cmake"
```

No Windows use caminho como `C:/Qt/6.5.0/msvc2019_64/lib/cmake`.

### Usando Ninja

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

---

# 8. Build com Qt Creator

1. Abra **Qt Creator**.
2. `File` → `Open File or Project` e selecione o `CMakeLists.txt` na raiz do repositório.
3. Escolha o *kit* (Qt version, compilador) fornecido pelo Qt Creator.
4. Configure e clique em **Run / Build**.

Se o Qt Creator não encontrar o módulo `Charts`, configure `CMake` → `CMake Configuration` → adicione `CMAKE_PREFIX_PATH` apontando para a instalação do Qt.

---

# 9. Executar / Debug

* Rodar na linha de comando: `./meu_projeto_qt` (ou `meu_projeto_qt.exe` no Windows).
* Debug: use o Debugger do Qt Creator ou execute o binário com `gdb`/`lldb` dependendo do compilador.
* Logs: o projeto usa `QMessageBox::information` / `qDebug` para mensagens simples; o console também recebe algumas mensagens (quando executado a partir do terminal).

**Problema comum**: erro "Could not find or load the Qt platform plugin "xcb"" no Linux — geralmente falta dependência do sistema (libxcb). Solução: instalar os pacotes de plataforma do sistema (`libxcb-*`) ou rodar `ldd` no plugin para ver bibliotecas faltantes.

---

# 10. Uso do projeto (o que cada janela faz)

* **Janela principal (Janela)**: botão "Abrir Formulário" que instancia `FormWindow`.
* **FormWindow**: formulário com campos para parâmetros do reservatório, seleção de curvas, campos `Anos` e `Passo`, botão **Simular** que:

   * calcula as séries selecionadas (Exponencial/Hiperbólico/Harmônico),
   * popula a área de resultados (texto/tabulado),
   * desenha as séries no gráfico (Qt Charts),
   * habilita tooltips por hover em pontos, e zoom/pan.
* Botões adicionais:

   * **Salvar Gráfico (PNG)** — salva PNG + CSV automático.
   * **Exportar Gráfico (PDF)** — salva PDF + CSV automático.
   * **Salvar/Carregar Parâmetros (JSON)** — salva as entradas do formulário em JSON para reuso.
   * **Exportar resultados como CSV** — salva CSV manualmente.

---

# 11. Como estender o projeto (adicionar arquivos, módulos, etc.)

## Adicionar novo `.cpp` / `.h`

1. Crie o arquivo em `src/`.
2. Edite `CMakeLists.txt` e adicione o novo arquivo na lista `set(SOURCES ...)` (ou inclua via `file(GLOB_RECURSE ...)`, embora listar explicitamente seja preferível).
3. Re-rodar `cmake` (se estiver no build dir use `cmake ..` novamente) e recompile.

Exemplo:

```cmake
set(SOURCES
    src/main.cpp
    src/janela.cpp
    src/formwindow.cpp
    src/meu_novo.cpp   # <-- adicione aqui
)
```

## Adicionar novo módulo Qt (ex.: QtNetwork)

1. Atualize `find_package` para incluir o componente:

```cmake
find_package(Qt6 COMPONENTS Widgets Charts Network QUIET)
# ou para Qt5
find_package(Qt5 COMPONENTS Widgets Charts Network REQUIRED)
```

2. Adicione `Qt6::Network` (ou `Qt5::Network`) em `target_link_libraries`.

## Sobre `Q_OBJECT` e `moc`

* Se sua classe usa `Q_OBJECT`, coloque o `*.h` corretamente no seu target (CMake `add_executable` com as fontes) — o CMake com `find_package(QtX ...)` ativa `AUTOMOC` e cuidará do `moc` automaticamente.
* Evite macros `Q_OBJECT` em classes que não precisam delas.

---

# 12. Salvar / carregar parâmetros, exportar CSV/PDF/PNG (onde estão as funções)

Tudo está implementado em `formwindow.cpp`:

* `simular()` — faz a simulação e popula `m_tableData` + `txtResultados` + séries do gráfico.
* `salvarPNG()` / `salvarPDF()` — geram PNG/PDF do `chartView` e chamam `salvarCSV()` (que gera CSV) automaticamente.
* `salvarParametrosJSON()` / `carregarParametrosJSON()` — salvam e carregam o `QJsonObject` com os campos do formulário.
* `exportarCSVManualmente()` — salva CSV onde o usuário preferir.

Formato CSV: primeira coluna tempo (anos), colunas seguintes cada série selecionada.

---

# 13. Dicas de troubleshooting comuns

**1) CMake não encontra Qt / Charts**

* Solução: aponte `CMAKE_PREFIX_PATH` para a pasta `lib/cmake` do Qt.

   * Linux/macOS:

     ```bash
     cmake -S . -B build -D CMAKE_PREFIX_PATH="/opt/Qt/6.5.0/gcc_64/lib/cmake"
     ```
   * Windows (PowerShell):

     ```powershell
     cmake -S . -B build -D CMAKE_PREFIX_PATH="C:/Qt/6.5.0/msvc2019_64/lib/cmake"
     ```

**2) Erros em tempo de execução sobre plataforma plugin (ex: xcb)**

* No Linux: instale dependências do sistema (`libxcb`, `libx11-xcb`, etc.) e certifique-se que as bibliotecas do Qt sejam compatíveis com seu sistema.
* Rode o binário no terminal e veja mensagens adicionais.

**3) Undefined references ao linkar Qt**

* Verifique se `target_link_libraries` está recebendo os componentes corretos (Widgets, Charts).
* Confirme se linka para `Qt6::Charts` quando usando Qt6.

**4) `moc` não sendo executado (Q\_OBJECT issues)**

* Certifique-se que o arquivo header contendo `Q_OBJECT` está listado nas fontes do target e que `find_package` do Qt foi usado (o CMake habilita `AUTOMOC` automaticamente).

**5) Gráfico vazio/sem pontos**

* Verifique se a simulação populou `QLineSeries` com pontos (ex.: checar intervalos e passo). Use prints (`qDebug()`) para depurar.

---

# 14. Boas práticas, estilo de código e contribuição

* Mantenha o padrão **C++17** (usamos `set(CMAKE_CXX_STANDARD 17)` no CMake).
* Favor listar explicitamente os arquivos fonte no `CMakeLists.txt` (evita builds inconsistentes e facilita revisão de PR).
* Use `Q_OBJECT` apenas quando necessário.
* Para novas funcionalidades GUI, preferir separar lógica (cálculo) da apresentação — facilite testes unitários extraindo classes não-GUI.
* Documente mudanças no `README.md` e crie PRs pequenos para revisão.

**Sugestão de ferramentas**:

* `clang-format` para estilo C++ (configurar `.clang-format`).
* `cppcheck` para análise estática.
* `ctest` para testes (pode adicionar com `enable_testing()` + `add_test()` no CMake).

---

# 15. Recursos adicionais

* Documentação Qt: [https://doc.qt.io](https://doc.qt.io)
* Documentação Qt Charts: [https://doc.qt.io/qt-6/qtcharts-module.html](https://doc.qt.io/qt-6/qtcharts-module.html) (ou equivalente Qt5)
* CMake docs: [https://cmake.org/documentation](https://cmake.org/documentation)

---

# Checklist rápido para um novo desenvolvedor

1. Clonar repo.
2. Instalar Qt (Qt6 recomendado) + Charts + ferramentas (cmake, compilador).
3. Rodar `mkdir build && cd build && cmake .. && cmake --build .`.
4. Executar `./meu_projeto_qt`.
5. Abrir `FormWindow` e testar simulação e salvar CSV/PNG/PDF.

---

Se quiser, eu:

* Posso gerar um `build.sh` e um `build.bat` para automatizar a detecção do Qt e rodar `cmake` + build.
* Posso adicionar `CMakePresets.json` (útil para CI e para facilitar integração com Qt Creator).
* Posso preparar um `.clang-format` e um guia de contribuições (CONTRIBUTING.md).

Quer que eu gere `build.sh` e `CMakePresets.json` agora?
