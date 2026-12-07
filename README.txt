MENU STANDALONE - demo de interface
==================================

O que e isto
------------
Somente a interface (menu) do projeto, sem nada de jogo. Nao abre processo,
nao le memoria, nao altera angulo, nao precisa de CS2 instalado nem aberto.
E uma janela em camada que desenha o menu por cima da area de trabalho.

Como abrir
----------
Duplo clique em MenuStandalone.exe.
O menu abre ja visivel ao iniciar.

Teclas
  F11   abre / fecha o menu
  END   encerra o programa
  Botao esquerdo do mouse: opera os controles do menu
  Arrasta pela barra de titulo para mover

Conteudo
--------
  Menu.h        interface completa (abas, cards, toggles, sliders, picker,
                captura de tecla, tema, idioma PT/EN)
  Settings.h    estado dos controles + save/load do ini
  Overlay.h     janela em camada (layered window) sem dependencia externa
  main.cpp      loop de 1ms, fps real no cabecalho
  assets\       fontes Inter (Regular, Semibold, Display)
  build.bat     compila com MinGW-w64 (g++)

Como compilar
-------------
Requer MinGW-w64 x64 (recomendo o do MSYS2, pacote mingw-w64-ucrt-x86_64-gcc).
Caminho padrao do build.bat: C:\msys64\ucrt64\bin

  build.bat
  -> gera MenuStandalone.exe (estatico, sem DLL extra)

Se o teu g++ estiver em outro lugar, edita a linha "set PATH=" do build.bat.

Configuracao salva
------------------
%APPDATA%\MenuStandalone\settings.ini
Nao encosta na configuracao de outros projetos.

Personalizacao rapida
---------------------
  Aba Config -> tema (acento), idioma (PT/EN), teclas de abrir/fechar/panico
  Abas: Assistencia, Visuais, Diversos, Mundo, Perfis, Config

Notas de venda
--------------
  - Todo o desenho e por software (buffer RGBA premultiplicado + GDI para
    rasterizar texto em 2x e reduzir), sem Direct2D, sem ImGui.
  - Overlay usa UpdateLayeredWindow: transparencia real por pixel.
  - Uma unica dependencia de plataforma: user32, gdi32, winmm, shell32.
  - Compila em MinGW; tambem compila no MSVC (precisa ajustar /SUBSYSTEM:
    WINDOWS e linkar user32.lib gdi32.lib winmm.lib shell32.lib).

Estrutura
---------
  MenuStandalone\
    main.cpp
    Menu.h
    Settings.h
    Overlay.h
    build.bat
    MenuStandalone.exe
    assets\
      Inter-Regular.ttf
      Inter-Semibold.ttf
      Inter-Display.ttf

Built by Olivia - https://discord.gg/ojailbreaks
