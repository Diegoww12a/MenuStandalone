# Como compilar

Três caminhos que dão o mesmo `MenuStandalone.exe`. Escolhe um.

| Caminho | Quando usar | Tempo |
|---|---|---|
| [CMake](#cmake-recomendado) | Visual Studio ou MinGW com um comando só | ~1 min |
| [MinGW direto](#mingw-w64-sem-cmake) | quer o exe estático sem depender de nada | ~30 s |
| [Visual Studio na mão](#visual-studio-na-mão) | já vive no VS e quer projeto nativo | ~3 min |

Arquivos que entram no build, sempre os mesmos quatro:

```text
main.cpp  Menu.h  Settings.h  Overlay.h
```

`assets/` não compila — só precisa estar ao lado do exe na execução.

---

## CMake (recomendado)

O `CMakeLists.txt` na raiz já configura tudo: subsistema Windows, `UNICODE`,
C++17, e as quatro libs.

### Visual Studio

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
# saída: build\Release\MenuStandalone.exe
```

### MinGW (MSYS2)

```powershell
cmake -S . -B build-mingw -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build-mingw
# saída: build-mingw\MenuStandalone.exe
```

> Se o CMake não achar o compilador, entra no shell do MSYS2 (`UCRT64`) antes de
> rodar o comando, ou passa o caminho:
> `-DCMAKE_CXX_COMPILER=C:/msys64/ucrt64/bin/g++.exe`

---

## MinGW-w64 sem CMake

### 1. Instalar o toolchain

**Opção A — MSYS2 (recomendado)**

1. Baixa o instalador em <https://www.msys2.org/> e instala em `C:\msys64`
2. Abre **MSYS2 UCRT64** e roda:

```bash
pacman -Syu
pacman -S --needed mingw-w64-ucrt-x86_64-gcc
```

**Opção B — WinLibs** (portável, sem MSYS2)

Baixa o pacote `x86_64-...-ucrt-...-gcc-...zip` em <https://winlibs.com/> e extrai
em `C:\mingw64`. O `g++.exe` fica em `C:\mingw64\bin`.

### 2. Compilar

```bat
build.bat
```

O `build.bat` já faz:

```bat
set PATH=C:\msys64\ucrt64\bin;%PATH%
g++.exe -std=c++17 -O2 -DUNICODE -D_UNICODE -mwindows -static ^
  -static-libgcc -static-libstdc++ ^
  main.cpp -o MenuStandalone.exe ^
  -luser32 -lgdi32 -lwinmm -lshell32
```

Se o teu g++ estiver em outro lugar, edita a linha `set PATH=` no começo do arquivo.

### 3. O que cada flag faz

| Flag | Efeito |
|---|---|
| `-std=c++17` | linguagem exigida pelo menu |
| `-O2` | otimização; o desenho é por software, sem ela pesa |
| `-DUNICODE -D_UNICODE` | API Win32 em `wchar_t` |
| `-mwindows` | subsistema GUI, sem console piscando |
| `-static -static-libgcc -static-libstdc++` | exe vive sozinho, sem DLL de runtime |
| `-luser32 -lgdi32` | janela, DIB, GDI |
| `-lwinmm` | `timeBeginPeriod` |
| `-lshell32` | resolução de caminho do exe |

---

## Visual Studio na mão

Funciona em **VS 2019/2022** com a carga *Desenvolvimento para desktop com C++*.

### 1. Criar o projeto

1. **Arquivo → Novo → Projeto → Windows Desktop Application** (C++)
2. Nome: `MenuStandalone`, plataforma **x64**
3. Em *Solution Explorer*, apaga o `.cpp` que o VS gerou
4. **Botão direito em Source Files → Adicionar → Item existente**: `main.cpp`
5. **Botão direito em Header Files → Adicionar → Item existente**: `Menu.h`, `Settings.h`, `Overlay.h`
6. Copia a pasta `assets\` para o diretório do projeto (mesma pasta do `.vcxproj`)

### 2. Propriedades do projeto (Alt+Enter)

Configuração: **Todas as configurações** · Plataforma: **x64**

| Aba | Item | Valor |
|---|---|---|
| Avançado | Conjunto de caracteres | Usar conjunto de caracteres **Unicode** |
| Avançado | Linguagem C++ | Padrão ISO **C++17** |
| C/C++ → Geral | SDL checks | **Não** |
| C/C++ → Otimização | Otimização | **Máxima otimização (/O2)** |
| C/C++ → Código-fonte | Modo de runtime | **/MT** (multi-thread) |
| Vinculador → Sistema | Subsistema | **Windows (/SUBSYSTEM:WINDOWS)** |
| Vinculador → Entrada | Ponto de entrada | deixa **vazio** |
| Vinculador → Entrada | Entrada adicional | `user32.lib;gdi32.lib;winmm.lib;shell32.lib;` |
| Vinculador → Manifesto | Gerar manifesto | **Não** (evita DPI duplicado) |

> `/MT` é o equivalente ao `-static` do MinGW: o exe não pede `vcruntime140.dll`.

### 3. Compilar

**Build → Compilar solução** (`Ctrl+Shift+B`).

Saída em `x64\Release\MenuStandalone.exe`. Copia `assets\` para a mesma pasta do
exe se ele não estiver na raiz do projeto.

---

## Conferir se o build está bom

```powershell
# tamanho esperado: ~3,2 MB (estático)
(Get-Item .\MenuStandalone.exe).Length

# não deve listar dependência de DLL de runtime
dumpbin /dependents .\MenuStandalone.exe
```

Rode o exe: o menu deve abrir já visível, sem jogo nenhum aberto.
`F11` fecha e abre, `END` encerra.

## Erros comuns

| Mensagem | Causa | Saída |
|---|---|---|
| `undefined reference to 'WinMain'` | faltou `-mwindows` ou o subsistema está Console | adiciona `-mwindows` / troca o subsistema |
| `cannot open source file "Menu.h"` | arquivo fora do include path | compila da raiz do projeto |
| `LNK2019: timeBeginPeriod` | faltou `winmm.lib` / `-lwinmm` | linka a lib |
| texto serrilhado / fonte estranha | `assets\` fora da pasta do exe | copia `assets\` para o lado do exe |
| janela abre e não desenha nada | faltou `SetBuffer` ou `assets` ausente | usa o `main.cpp` do repo |

---

<p align="center">
  <sub>Built by Olivia - https://discord.gg/ojailbreaks</sub>
</p>
