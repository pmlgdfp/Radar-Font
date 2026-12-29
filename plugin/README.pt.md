# Radar Font em plugin

[English](README.md) · **Português**

O `Radar-Font.dll` põe a letra do radar em todo o EuroScope sem instalar nada no Windows. O código está todo em [`radar_font.cpp`](radar_font.cpp).

## O que faz

1. Carrega a letra, que vem dentro da .dll, só para este EuroScope. Tem um nome só dela, `Radar Font ES`.
2. Quando o EuroScope, o TopSky ou o Ground Radar pedem ao Windows a letra `EuroScope`, recebem esta. As outras letras ficam como estavam.
3. Ao desligá-lo, fica tudo como antes. Não muda nenhum ficheiro nem nada no registo do Windows.

## Compilar

1. Python 3 com `pip install ziglang`.
2. O ficheiro `EuroScopePlugIn.h` (ficheiros de desenvolvimento de plugins do EuroScope) na pasta `plugin/inc`.
3. `bash plugin/build.sh`

O `font.h` é o `EuroScope.ttf` em números, o `rt.cpp` tem as funções básicas que costumam vir com o compilador, o `win32.h` as declarações do Windows e a pasta `lib` a lista das funções usadas.
