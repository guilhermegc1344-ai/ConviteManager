#include <windows.h>
#include <shellapi.h>
#include <string>
#include <vector>

struct Contato
{
    std::wstring nome;
    std::wstring contato;
    std::wstring status;
};

std::vector<Contato> contatos;

HWND hLink = nullptr;
HWND hNome = nullptr;
HWND hContato = nullptr;
HWND hLista = nullptr;

HFONT fonteNormal = nullptr;
HFONT fonteTitulo = nullptr;

LRESULT CALLBACK WindowProc(
    HWND hwnd,
    UINT mensagem,
    WPARAM wParam,
    LPARAM lParam
);

void CriarInterface(HWND hwnd);
void MostrarDashboard(HWND hwnd);
void MostrarConvite(HWND hwnd);
void MostrarContatos(HWND hwnd);
void AdicionarContato(HWND hwnd);

void CriarBotao(
    HWND parent,
    const wchar_t* texto,
    int x,
    int y,
    int largura,
    int id
)
{
    HWND botao = CreateWindowW(
        L"BUTTON",
        texto,
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        x,
        y,
        largura,
        40,
        parent,
        (HMENU)(INT_PTR)id,
        GetModuleHandleW(nullptr),
        nullptr
    );

    SendMessageW(
        botao,
        WM_SETFONT,
        (WPARAM)fonteNormal,
        TRUE
    );
}

HWND CriarTexto(
    HWND parent,
    const wchar_t* texto,
    int x,
    int y,
    int largura,
    int altura
)
{
    HWND campo = CreateWindowW(
        L"EDIT",
        texto,
        WS_VISIBLE | WS_CHILD | WS_BORDER,
        x,
        y,
        largura,
        altura,
        parent,
        nullptr,
        GetModuleHandleW(nullptr),
        nullptr
    );

    SendMessageW(
        campo,
        WM_SETFONT,
        (WPARAM)fonteNormal,
        TRUE
    );

    return campo;
}

void LimparArea(HWND hwnd)
{
    HWND filho = GetWindow(hwnd, GW_CHILD);

    while (filho)
    {
        HWND proximo = GetWindow(
            filho,
            GW_HWNDNEXT
        );

        DestroyWindow(filho);

        filho = proximo;
    }

    CriarInterface(hwnd);
}

void CriarInterface(HWND hwnd)
{
    fonteNormal = CreateFontW(
        18,
        0,
        0,
        0,
        FW_NORMAL,
        FALSE,
        FALSE,
        FALSE,
        DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY,
        DEFAULT_PITCH,
        L"Segoe UI"
    );

    fonteTitulo = CreateFontW(
        30,
        0,
        0,
        0,
        FW_BOLD,
        FALSE,
        FALSE,
        FALSE,
        DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY,
        DEFAULT_PITCH,
        L"Segoe UI"
    );

    CriarBotao(
        hwnd,
        L"Dashboard",
        20,
        30,
        150,
        40,
        1
    );

    CriarBotao(
        hwnd,
        L"Meu Convite",
        20,
        85,
        150,
        40,
        2
    );

    CriarBotao(
        hwnd,
        L"Contatos",
        20,
        140,
        150,
        40,
        3
    );

    CriarBotao(
        hwnd,
        L"Adicionar",
        20,
        195,
        150,
        40,
        4
    );

    MostrarDashboard(hwnd);
}

void MostrarDashboard(HWND hwnd)
{
    CreateWindowW(
        L"STATIC",
        L"CONVITE MANAGER",
        WS_VISIBLE | WS_CHILD,
        220,
        50,
        500,
        50,
        hwnd,
        nullptr,
        GetModuleHandleW(nullptr),
        nullptr
    );

    CreateWindowW(
        L"STATIC",
        L"Gerencie seus convites reais de forma simples.",
        WS_VISIBLE | WS_CHILD,
        220,
        115,
        500,
        30,
        hwnd,
        nullptr,
        GetModuleHandleW(nullptr),
        nullptr
    );

    CreateWindowW(
        L"STATIC",
        L"Escolha uma opção no menu ao lado.",
        WS_VISIBLE | WS_CHILD,
        220,
        170,
        500,
        30,
        hwnd,
        nullptr,
        GetModuleHandleW(nullptr),
        nullptr
    );
}

void MostrarConvite(HWND hwnd)
{
    LimparArea(hwnd);

    CreateWindowW(
        L"STATIC",
        L"MEU CONVITE",
        WS_VISIBLE | WS_CHILD,
        220,
        40,
        400,
        40,
        hwnd,
        nullptr,
        GetModuleHandleW(nullptr),
        nullptr
    );

    hLink = CriarTexto(
        hwnd,
        L"",
        220,
        100,
        500,
        35
    );

    CriarBotao(
        hwnd,
        L"Copiar",
        220,
        155,
        120,
        40,
        10
    );

    CriarBotao(
        hwnd,
        L"Abrir",
        350,
        155,
        120,
        40,
        11
    );
}

void MostrarContatos(HWND hwnd)
{
    LimparArea(hwnd);

    CreateWindowW(
        L"STATIC",
        L"CONTATOS",
        WS_VISIBLE | WS_CHILD,
        220,
        40,
        400,
        40,
        hwnd,
        nullptr,
        GetModuleHandleW(nullptr),
        nullptr
    );

    hLista = CreateWindowW(
        L"LISTBOX",
        L"",
        WS_VISIBLE | WS_CHILD | WS_BORDER,
        220,
        100,
        600,
        350,
        hwnd,
        nullptr,
        GetModuleHandleW(nullptr),
        nullptr
    );

    for (const auto& contato : contatos)
    {
        std::wstring linha =
            contato.nome +
            L" | " +
            contato.contato +
            L" | " +
            contato.status;

        SendMessageW(
            hLista,
            LB_ADDSTRING,
            0,
            (LPARAM)linha.c_str()
        );
    }
}

void AdicionarContato(HWND hwnd)
{
    LimparArea(hwnd);

    CreateWindowW(
        L"STATIC",
        L"ADICIONAR CONTATO",
        WS_VISIBLE | WS_CHILD,
        220,
        40,
        400,
        40,
        hwnd,
        nullptr,
        GetModuleHandleW(nullptr),
        nullptr
    );

    CreateWindowW(
        L"STATIC",
        L"Nome:",
        WS_VISIBLE | WS_CHILD,
        220,
        100,
        100,
        25,
        hwnd,
        nullptr,
        GetModuleHandleW(nullptr),
        nullptr
    );

    hNome = CriarTexto(
        hwnd,
        L"",
        220,
        125,
        400,
        35
    );

    CreateWindowW(
        L"STATIC",
        L"Contato:",
        WS_VISIBLE | WS_CHILD,
        220,
        180,
        100,
        25,
        hwnd,
        nullptr,
        GetModuleHandleW(nullptr),
        nullptr
    );

    hContato = CriarTexto(
        hwnd,
        L"",
        220,
        205,
        400,
        35
    );

    CriarBotao(
        hwnd,
        L"Salvar",
        220,
        270,
        150,
        40,
        20
    );
}

LRESULT CALLBACK WindowProc(
    HWND hwnd,
    UINT mensagem,
    WPARAM wParam,
    LPARAM lParam
)
{
    switch (mensagem)
    {
        case WM_COMMAND:
        {
            int id = LOWORD(wParam);

            switch (id)
            {
                case 1:
                    MostrarDashboard(hwnd);
                    break;

                case 2:
                    MostrarConvite(hwnd);
                    break;

                case 3:
                    MostrarContatos(hwnd);
                    break;

                case 4:
                    AdicionarContato(hwnd);
                    break;

                case 10:
                {
                    if (!hLink)
                        break;

                    wchar_t texto[1024]{};

                    GetWindowTextW(
                        hLink,
                        texto,
                        1024
                    );

                    if (wcslen(texto) == 0)
                        break;

                    if (OpenClipboard(hwnd))
                    {
                        EmptyClipboard();

                        size_t tamanho =
                            (wcslen(texto) + 1)
                            * sizeof(wchar_t);

                        HGLOBAL memoria =
                            GlobalAlloc(
                                GMEM_MOVEABLE,
                                tamanho
                            );

                        if (memoria)
                        {
                            void* destino =
                                GlobalLock(memoria);

                            memcpy(
                                destino,
                                texto,
                                tamanho
                            );

                            GlobalUnlock(memoria);

                            SetClipboardData(
                                CF_UNICODETEXT,
                                memoria
                            );
                        }

                        CloseClipboard();
                    }

                    break;
                }

                case 11:
                {
                    if (!hLink)
                        break;

                    wchar_t texto[1024]{};

                    GetWindowTextW(
                        hLink,
                        texto,
                        1024
                    );

                    if (wcslen(texto) > 0)
                    {
                        ShellExecuteW(
                            nullptr,
                            L"open",
                            texto,
                            nullptr,
                            nullptr,
                            SW_SHOWNORMAL
                        );
                    }

                    break;
                }

                case 20:
                {
                    if (!hNome || !hContato)
                        break;

                    wchar_t nome[256]{};
                    wchar_t contato[256]{};

                    GetWindowTextW(
                        hNome,
                        nome,
                        256
                    );

                    GetWindowTextW(
                        hContato,
                        contato,
                        256
                    );

                    if (wcslen(nome) == 0)
                    {
                        MessageBoxW(
                            hwnd,
                            L"Digite o nome.",
                            L"Convite Manager",
                            MB_OK | MB_ICONWARNING
                        );

                        break;
                    }

                    contatos.push_back(
                        {
                            nome,
                            contato,
                            L"Pendente"
                        }
                    );

                    MostrarContatos(hwnd);

                    break;
                }
            }

            break;
        }

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProcW(
        hwnd,
        mensagem,
        wParam,
        lParam
    );
}

int WINAPI wWinMain(
    HINSTANCE hInstance,
    HINSTANCE,
    PWSTR,
    int nCmdShow
)
{
    const wchar_t CLASS_NAME[] =
        L"ConviteManagerWindow";

    WNDCLASSW wc{};

    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursorW(
        nullptr,
        IDC_ARROW
    );

    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"Convite Manager",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        900,
        600,
        nullptr,
        nullptr,
        hInstance,
        nullptr
    );

    if (!hwnd)
        return 0;

    ShowWindow(
        hwnd,
        nCmdShow
    );

    UpdateWindow(hwnd);

    CriarInterface(hwnd);

    MSG msg{};

    while (GetMessageW(
        &msg,
        nullptr,
        0,
        0))
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return 0;
}
