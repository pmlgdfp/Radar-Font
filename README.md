# Radar Font

A radar font for EuroScope.

**English** · [Português](README.pt.md) · [Download](https://github.com/pmlgdfp/Radar-Font/releases/latest) · [Manual in PDF](manual/Radar-Font-Manual-EN.pdf)

![Downloads](https://img.shields.io/github/downloads/pmlgdfp/Radar-Font/total?label=downloads)

![Radar Font](images/font-aircraft.gif)

*An aircraft passing on the radar, with the letters at twice their size.*

## Install and use, in short

1. Download [`Radar-Font-Quick.exe`](https://github.com/pmlgdfp/Radar-Font/releases/latest/download/Radar-Font-Quick.exe), close EuroScope and double-click it. It installs everything by itself.
2. When it says **Done**, open EuroScope. If the font does not change, restart the computer.
3. Open the radar and look at a zero: it must not have a line inside.

There is also the normal installer, the `.zip` and the single files: see [Installation](#installation).

## Introduction

### What it is

**Radar Font** is a radar font: upright, thin and with a plain zero, easy to read in small sizes.

### What it is for

- Labels and lists that are easier to read.
- Use the same font in other programs.

### What you need

- EuroScope 3.2 (Windows) with the package of your vACC working.

## Installation

### What there is to download

Everything is on the project page, in [Releases](https://github.com/pmlgdfp/Radar-Font/releases/latest). Choose **one** of these files:

| File | What it is for |
|---|---|
| [`Radar-Font-Quick.exe`](https://github.com/pmlgdfp/Radar-Font/releases/latest/download/Radar-Font-Quick.exe) | Quick. Double-click it and it is done: it finds EuroScope and installs, with no questions. |
| [`Radar-Font-Setup.exe`](https://github.com/pmlgdfp/Radar-Font/releases/latest/download/Radar-Font-Setup.exe) | Normal. Installer where you choose the folder. |
| [`Radar-Font.zip`](https://github.com/pmlgdfp/Radar-Font/releases/latest/download/Radar-Font.zip) | Everything in a folder, with this manual and the licences. |
| [`EuroScope.ttf`](https://github.com/pmlgdfp/Radar-Font/releases/latest/download/EuroScope.ttf) | The font with the name used by EuroScope. It replaces the original one. |
| [`Radar-Font.ttf`](https://github.com/pmlgdfp/Radar-Font/releases/latest/download/Radar-Font.ttf) | The same font, with its own name, for other programs. |
| [`Radar-Font.woff2`](https://github.com/pmlgdfp/Radar-Font/releases/latest/download/Radar-Font.woff2) | For web pages. |
| [`Radar-Font.bdf`](https://github.com/pmlgdfp/Radar-Font/releases/latest/download/Radar-Font.bdf) | For programs that use bitmap fonts. |

### The quick way

1. Close EuroScope.
2. Double-click **Radar-Font-Quick.exe** and accept the permission request of Windows. If Windows says “Windows protected your PC”, click **More info** and then **Run anyway**: the program does not have a paid signature.
3. When it says **Done**, open EuroScope. If the font does not change, restart the computer.

### The normal way and by hand

1. Close EuroScope.
2. Open **Radar-Font-Setup.exe**. Or, by hand: right-click **EuroScope.ttf** > **Install for all users**.
3. If Windows asks whether to replace the existing font, press **Yes**.
4. Open EuroScope. If the font does not change, restart the computer.

### Removing

In **Settings** > **Personalization** > **Fonts**, delete the font. Installing EuroScope again brings back the original one.

## On the radar

### The aircraft with its label, up close

![The aircraft with its label, up close](images/font-label-numbered.png)

### Several flights on the radar

![Several flights on the radar](images/font-radar-numbered.png)

### All the letters

![All the letters](images/z-font-numbered.png)

### What the label says

| What you see | Meaning |
|---|---|
| **TAP1943** | Callsign of the flight. |
| **A21N** | Aircraft type. |
| **095** | Present level, in hundreds of feet. |
| Arrow | Up is climbing, down is descending. |
| **340** | Cleared level. |
| **N215** | Speed, in knots. |
| **ADORO** | Next point. |
| **19** | Indicated airspeed, in tens of knots. |
| Circle, dots and line | The aircraft, where it has been and where it will be in two minutes. |

## Step by step

### Checking it

1. Open the radar and look at a zero: it must not have a line inside.
2. If the labels do not change, also use the project **Radar-Labels**.

## If something goes wrong

| Problem | What to do |
|---|---|
| Windows does not let you open the file. | Right-click the file > **Properties** > tick **Unblock** > **OK**. |

If none of this helps, open an **Issue** on the project page (https://github.com/pmlgdfp/Radar-Font/issues).

## Source code

The font files are in [`font`](font). `Radar-Font.bdf` has the dots of each letter and opens in any font editor.

The installers are in [`installer`](installer) (NSIS). [`plugon.cpp`](installer/plugon.cpp) is what switches the plug-ins on in the EuroScope profiles.

## Licence

SIL Open Font License 1.1: [LICENSE](LICENSE). The work of other people is in [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md). For flight simulation only.
