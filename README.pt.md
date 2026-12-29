# Radar Font

Uma letra de radar para o EuroScope.

[English](README.md) · **Português** · [Descarregar](https://github.com/pmlgdfp/Radar-Font/releases/latest) · [Manual em PDF](manual/Radar-Font-Manual-PT.pdf)

![Downloads](https://img.shields.io/github/downloads/pmlgdfp/Radar-Font/total?label=downloads)

![Radar Font](images/font-aircraft.gif)

*Um avião a passar no radar, com a letra ao dobro do tamanho.*

## Instalar e usar, em resumo

1. Descarrega [`Radar-Font-Quick.exe`](https://github.com/pmlgdfp/Radar-Font/releases/latest/download/Radar-Font-Quick.exe), fecha o EuroScope e dá-lhe dois cliques. Ele instala tudo sozinho.
2. Quando disser **Feito**, a letra nova já está em uso: abre o EuroScope. Se te pedir para reiniciar o computador, usa **Reiniciar** e não **Encerrar**.
3. Abre o radar e olha para um zero: não pode ter traço no meio.

Também há o instalador normal, o `.zip` e os ficheiros soltos: está tudo em [Instalar](#instalar).

## Introdução

### O que é

A **Radar Font** é uma letra de radar: direita, fina e com o zero sem traço, para se ler bem em tamanho pequeno.

### Para que serve

- Etiquetas e listas mais fáceis de ler.
- Usar a mesma letra noutros programas.

### O que é preciso

- O EuroScope 3.2 (Windows) com o pacote da tua vACC a funcionar.

## Instalar

### O que há para descarregar

Está tudo na página do projeto, nos [Releases](https://github.com/pmlgdfp/Radar-Font/releases/latest). Escolhe **um** destes ficheiros:

| Ficheiro | Para que serve |
|---|---|
| [`Radar-Font-Quick.exe`](https://github.com/pmlgdfp/Radar-Font/releases/latest/download/Radar-Font-Quick.exe) | Rápido. Dois cliques e fica pronto: encontra o EuroScope e instala, sem perguntar nada. |
| [`Radar-Font-Setup.exe`](https://github.com/pmlgdfp/Radar-Font/releases/latest/download/Radar-Font-Setup.exe) | Normal. Instalador em que escolhes a pasta. |
| [`Radar-Font.zip`](https://github.com/pmlgdfp/Radar-Font/releases/latest/download/Radar-Font.zip) | Tudo numa pasta, com este manual e as licenças. |
| [`EuroScope.ttf`](https://github.com/pmlgdfp/Radar-Font/releases/latest/download/EuroScope.ttf) | A letra com o nome que o EuroScope usa. Substitui a dele. |
| [`Radar-Font.ttf`](https://github.com/pmlgdfp/Radar-Font/releases/latest/download/Radar-Font.ttf) | A mesma letra, com nome próprio, para outros programas. |
| [`Radar-Font.woff2`](https://github.com/pmlgdfp/Radar-Font/releases/latest/download/Radar-Font.woff2) | Para páginas da internet. |
| [`Radar-Font.bdf`](https://github.com/pmlgdfp/Radar-Font/releases/latest/download/Radar-Font.bdf) | Para programas que usam letras de pontos. |

### Rápido

1. Fecha o EuroScope.
2. Dá dois cliques em **Radar-Font-Quick.exe** e aceita o pedido de permissão do Windows. Se o Windows disser «O Windows protegeu o PC», clica em **Mais informações** e depois em **Executar mesmo assim**: o programa não tem uma assinatura paga.
3. Quando disser **Feito**, a letra nova já está em uso: abre o EuroScope. Se te pedir para reiniciar o computador, usa **Reiniciar** e não **Encerrar**.

### Normal e à mão

1. Fecha o EuroScope.
2. Abre **Radar-Font-Setup.exe**. Ou, à mão: botão direito em **EuroScope.ttf** (não no Radar-Font.ttf) > **Instalar para todos os utilizadores**.
3. Se o Windows perguntar se queres substituir a letra que já existe, carrega em **Sim**.
4. Reinicia o computador (**Reiniciar**, não **Encerrar**) e abre o EuroScope.

### Tirar

Em **Definições** > **Personalização** > **Tipos de letra**, apaga a letra. Ao reinstalares o EuroScope volta a original.

## No radar

### O avião com a etiqueta, de perto

![O avião com a etiqueta, de perto](images/font-label-numbered.png)

### Vários voos no radar

![Vários voos no radar](images/font-radar-numbered.png)

### Todas as letras

![Todas as letras](images/z-font-numbered.png)

### O que diz a etiqueta

| O que se vê | Significado |
|---|---|
| **TAP1943** | Indicativo do voo. |
| **A21N** | Tipo de avião. |
| **095** | Nível a que está agora, em centenas de pés. |
| Seta | Para cima está a subir, para baixo está a descer. |
| **340** | Nível autorizado. |
| **N215** | Velocidade, em nós. |
| **ADORO** | Ponto seguinte. |
| **19** | Velocidade indicada, em dezenas de nós. |
| Círculo, pontos e linha | O avião, por onde passou e onde vai estar daqui a dois minutos. |

## Passo a passo

### Ver se ficou

1. Abre o radar e olha para um zero: não pode ter traço no meio.
2. Se as etiquetas não mudarem, usa também o projeto **Radar-Labels**.

## Se algo correr mal

| Problema | O que fazer |
|---|---|
| A letra não mudou. | Abre outra vez o **Radar-Font-Quick.exe**: no fim diz se a letra nova está em uso. Se a instalaste à mão, tem de ser o **EuroScope.ttf**, para todos os utilizadores; o **Radar-Font.ttf** é para outros programas e o EuroScope não o usa. |
| O Windows não deixa abrir o ficheiro. | Botão direito no ficheiro > **Propriedades** > visto em **Desbloquear** > **OK**. |

Se nada disto resolver, abre um **Issue** na página do projeto (https://github.com/pmlgdfp/Radar-Font/issues).

## Código

Os ficheiros da letra estão em [`font`](font). O `Radar-Font.bdf` tem os pontos de cada letra e abre-se em qualquer editor de letras.

Os instaladores estão em [`installer`](installer) (NSIS). O [`plugon.cpp`](installer/plugon.cpp) é o que liga os plugins nos perfis do EuroScope.

O [`fontset.cpp`](installer/fontset.cpp) é o que instala a letra e confirma que é a que o Windows usa.

## Licença

SIL Open Font License 1.1: [LICENSE](LICENSE). O trabalho de outras pessoas está em [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md). Só para simulação de voo.
