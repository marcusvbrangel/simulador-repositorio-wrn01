
# MeuProjetoQt

Projeto exemplo Qt C++ com Qt Widgets e Qt Charts.

## Build

```bash

rm -rf build

mkdir build
cd build
cmake ..
cmake --build .

```

## Execução

```bash
./meu_projeto_qt
```

## Tecnologias

- C++17
- Qt Widgets e Charts
- CMake




rm -rf build
mkdir build
cd build
cmake ..
cmake --build .




./meu_projeto_qt



---------------------------------------------------------

Ótimo — a build concluiu com sucesso!
Para executar pelo terminal:
``` bash
./build/simulador_reservatorio
```
Dicas rápidas:
- Se estiver no diretório build, rode:
``` bash
./simulador_reservatorio
```
- No CLion: crie/ajuste a configuração de execução (Run/Debug) para o alvo “simulador_reservatorio”. Defina o Working Directory como o diretório de build, se necessário.

Possíveis ajustes em ambiente Linux:
- Caso apareça erro do plugin de plataforma “xcb” em runtime, instale dependências:
``` bash
sudo apt update
sudo apt install -y libxcb-xinerama0 libxcb1 libx11-xcb1 libxcb-render0 libxcb-shape0 libxcb-xfixes0
```
Quer que eu crie uma configuração de execução (ou um script run.sh) para facilitar?




---------------------------------------------------------












