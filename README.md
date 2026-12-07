# MenuStandalone

<p>
  <img alt="C++" src="https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white">
  <img alt="Windows" src="https://img.shields.io/badge/Windows-x64-0078D6?style=for-the-badge&logo=windows&logoColor=white">
  <img alt="MinGW" src="https://img.shields.io/badge/MinGW--w64-static%20build-8B1A1A?style=for-the-badge&logo=gnu&logoColor=white">
</p>

<p align="center">
  <img src="docs/screenshot.png" alt="MenuStandalone - aba Aim" width="700">
</p>

Interface de menu pronta para uso e para revenda. Desenho 100% por software, janela em
camada com transparência real por pixel, tipografia rasterizada em 2x e reduzida.

**Não é cheat.** Não abre processo, não lê memória, não escreve nada fora do próprio
buffer. Roda sozinho, sem jogo instalado.

---

## Sumário

- [O que é](#o-que-é)
- [O que não é](#o-que-não-é)
- [Interface](#interface)
- [Recursos](#recursos)
- [Teclas](#teclas)
- [Baixar](#baixar)
- [Como compilar](#como-compilar)
- [Estrutura](#estrutura)
- [Configuração](#configuração)
- [Personalização](#personalização)
- [Notas técnicas](#notas-técnicas)
- [Licença](#licença)

---

## O que é

Uma base de UI completa, compilável e independente, para quem quer vender ou integrar
um menu sem escrever a camada visual do zero.

- Janela `WS_EX_LAYERED` com `UpdateLayeredWindow` — alfa por pixel, sem artefato de borda
- Loop de 1 ms, FPS real medido no cabeçalho
- Texto por GDI em supersampling 2x (sem serrilhado de bitmap, sem DirectWrite)
- Fontes **Inter** empacotadas em `assets/` (fallback automático para Segoe UI)
- Estado dos controles salvo em ini próprio, separado de qualquer outro projeto

## O que não é

| Não tem | Por quê |
|---|---|
| Leitura de processo / offsets | fora do escopo: isto é a camada visual |
| Aimbot, ESP, trigger, radar | idem |
| Injeção, DLL, hook | idem |
| Dependência de jogo | abre e funciona com a área de trabalho limpa |

O `Settings.h` guarda apenas números (sliders, cores, teclas). Nada consome esses
valores além do próprio menu.

## Interface

| Aba | Conteúdo |
|---|---|
| **Assistência** | sliders de resposta, toggles, captura de tecla de ativação |
| **Visuais** | caixa, preenchimento, barras, esqueleto, nome, arma, distância |
| **Diversos** | indicadores, preferências gerais |
| **Mundo** | radar e elementos de cena |
| **Perfis** | presets de um clique |
| **Config** | tema de acento, idioma PT/EN, teclas de abrir, fechar e pânico |

Componentes presentes: cards com agrupamento, toggle arredondado animado, slider com
valor, dropdown, captura de tecla, color picker HSV com saturação e matiz, chip de
status, sidebar com abas, scrollbar própria e scroll capturado só com o menu aberto.

## Recursos

- **Arrastar** pela barra de título, posição salva no ini
- **Scroll** do mouse só é capturado enquanto o menu está aberto — fechado, o processo
  não encosta em nenhum caminho de mouse
- **Clique através** quando fechado (`WS_EX_TRANSPARENT`), sem roubar foco do que está atrás
- **Panic key** configurável encerra o processo
- **Tema** com quatro acentos e opacidade de painel
- **PT/EN** em um toggle, sem recarregar

## Teclas

| Tecla | Ação |
|---|---|
| `F11` | abre / fecha o menu |
| `END` | encerra o programa |
| Botão esquerdo | opera os controles |
| Arrastar no topo | move a janela |

Todas as teclas de abrir, fechar e pânico são rebindáveis em **Config**.

## Baixar

O binário já compilado está versionado na raiz do repo:

```text
MenuStandalone.exe      ~3,2 MB, estático, sem DLL de runtime
```

Baixa o exe e a pasta `assets/` para o mesmo diretório, e roda. Nada mais.

## Como compilar

Guia completo, com Visual Studio e MinGW passo a passo: **[BUILD.md](BUILD.md)**

Resumo com CMake (gera para VS ou MinGW):

```bash
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

Resumo com MinGW direto:

```bat
build.bat
```

Ou na mão:

```bash
g++ -std=c++17 -O2 -DUNICODE -D_UNICODE -mwindows -static \
    -static-libgcc -static-libstdc++ \
    main.cpp -o MenuStandalone.exe \
    -luser32 -lgdi32 -lwinmm -lshell32
```

Saída: `MenuStandalone.exe`, estático, sem DLL extra ao lado.

No MSVC: cria um projeto **Windows Desktop (x64)**, adiciona os quatro arquivos,
define `UNICODE` / `_UNICODE` e linka `user32.lib gdi32.lib winmm.lib shell32.lib`.

## Estrutura

```text
MenuStandalone/
├─ main.cpp        loop, FPS, abertura automática do menu
├─ Menu.h          toda a interface (abas, cards, controles, picker)
├─ Settings.h      estado + save/load do ini
├─ Overlay.h       layered window, buffer RGBA, clique através
├─ assets/
│  ├─ Inter-Regular.ttf
│  ├─ Inter-Semibold.ttf
│  └─ Inter-Display.ttf
├─ build.bat
└─ README.md
```

## Configuração

```text
%APPDATA%\MenuStandalone\settings.ini
```

Caminho próprio: abrir esta demo não encosta na configuração de nenhum outro projeto.

## Personalização

O ponto de entrada do desenho é `Menu::Draw()`. As cores saem de funções curtas
(`Accent()`, `Shell()`, `Panel()`, `Ink()`, `Muted()`), então trocar a paleta é editar
seis funções. Para adicionar um controle, use os helpers privados `Tgl`, `Sld`, `Drp`,
`Key`, `Act`, `Col` dentro de `BuildRows()`.

## Notas técnicas

- Buffer `RGBA` **premultiplicado** — todo `Color()` já aplica o alfa nos canais
- Texto: `CreateDIBSection` + GDI em 2x, redução por média de caixa
- Reafirmação de `topmost` a cada 60 frames, não a cada frame (evita reordenar z-order)
- `SetProcessDPIAware` + `timeBeginPeriod(1)` no arranque
- Uma única thread, sem allocação por frame no caminho de desenho

## Licença

Uso comercial do binário e da base permitido ao comprador. Redistribuição do código
como produto próprio não.

<p align="center">
  <sub>Built by Olivia - https://discord.gg/ojailbreaks</sub>
</p>
