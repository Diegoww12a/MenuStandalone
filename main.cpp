// Menu standalone - demo de UI para venda.
// Sem cheat: nao abre processo, nao le memoria, nao escreve angulo.
// So janela em camada + o menu desenhando no buffer.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <mmsystem.h>
#include <cstdio>
#include "Settings.h"
#include "Menu.h"
#include "Overlay.h"

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int)
{
    SetProcessDPIAware();
    timeBeginPeriod(1);

    Settings::Load();

    Overlay overlay;
    if (!overlay.Create(instance))
        return 1;

    Menu menu;
    menu.SetBuffer(overlay.Pixels(), overlay.Width(), overlay.Height());
    // demo: abre já visível, sem depender de jogo nem de tecla
    menu.SetOpen(true);
    bool lastOpen = menu.IsOpen();
    overlay.SetMenuInteractive(lastOpen);

    LARGE_INTEGER freq{};
    QueryPerformanceFrequency(&freq);
    LARGE_INTEGER last{};
    QueryPerformanceCounter(&last);
    float fps = 60.0f;

    while (overlay.Update())
    {
        menu.AddWheel(overlay.ConsumeWheelDelta());
        menu.UpdateInput();

        if (menu.ShouldPanic())
            break;

        const bool open = menu.IsOpen();
        if (open != lastOpen)
        {
            overlay.SetMenuInteractive(open);
            lastOpen = open;
        }

        LARGE_INTEGER now{};
        QueryPerformanceCounter(&now);
        const double dt = freq.QuadPart ? (double)(now.QuadPart - last.QuadPart) / (double)freq.QuadPart : 0.016;
        last = now;
        if (dt > 0.0 && dt < 0.5)
            fps += ((float)(1.0 / dt) - fps) * 0.06f;
        menu.SetFps(fps);

        // fechado: nao desenha. Um frame extra depois de fechar limpa a tela.
        static int clearFrames = 0;
        if (!open && !lastOpen)
        {
            if (clearFrames <= 0)
            {
                Sleep(8);
                continue;
            }
            --clearFrames;
        }
        else
        {
            clearFrames = 2;
        }

        overlay.BeginFrame();
        menu.Draw();
        overlay.Present();

        Sleep(1);
    }

    overlay.Destroy();
    timeEndPeriod(1);
    return 0;
}
