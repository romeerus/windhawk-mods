// ==WindhawkMod==
// @id              traductor-es-es
// @name            Traductor de interfaz a español de España
// @description     Sustituye dentro de las aplicaciones los textos de interfaz en inglés por su traducción al español de España
// @version         1.0.0
// @author          TraductorApps
// @include         notepad.exe
// @compilerOptions -luser32 -lgdi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Traductor de interfaz a español de España

Traduce dentro de la propia aplicación los textos de interfaz (menús, botones,
etiquetas, pestañas, cabeceras, títulos de ventana) que coincidan con el
diccionario incluido o con tus palabras adicionales.

- Solo se traducen coincidencias exactas (sin distinguir mayúsculas), así que el
  texto que ya está en español, el contenido de documentos y los cuadros de
  edición no se tocan.
- Para añadir palabras, usa la lista de ajustes con el formato `original=traducción`,
  por ejemplo `Settings=Configuración`.
- Para aplicarlo a más programas, añade sus ejecutables en la pestaña
  "Avanzado" del mod, en "Lista de procesos personalizada" (uno por línea).
- Funciona en programas que usan GDI/Win32 (la mayoría de los clásicos).
  No afecta a programas que dibujan con su propio motor (Electron, Qt moderno, WPF...).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- customWords: [""]
  $name: Palabras o frases adicionales
  $description: "Formato: original=traducción (por ejemplo: Settings=Configuración). Una entrada por elemento."
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <uxtheme.h>

#include <string>
#include <unordered_map>

// ----------------------------------------------------------------------------
// Diccionario inglés -> español de España
// ----------------------------------------------------------------------------
struct Par { const wchar_t* en; const wchar_t* es; };

static const Par kBuiltIn[] = {
    {L"OK", L"Aceptar"}, {L"Cancel", L"Cancelar"}, {L"Yes", L"Sí"}, {L"No", L"No"},
    {L"Apply", L"Aplicar"}, {L"Close", L"Cerrar"}, {L"Save", L"Guardar"},
    {L"Save as", L"Guardar como"}, {L"Open", L"Abrir"}, {L"New", L"Nuevo"},
    {L"Delete", L"Eliminar"}, {L"Remove", L"Quitar"}, {L"Add", L"Añadir"},
    {L"Edit", L"Editar"}, {L"Copy", L"Copiar"}, {L"Cut", L"Cortar"}, {L"Paste", L"Pegar"},
    {L"Undo", L"Deshacer"}, {L"Redo", L"Rehacer"}, {L"Select all", L"Seleccionar todo"},
    {L"Select", L"Seleccionar"}, {L"Find", L"Buscar"}, {L"Find next", L"Buscar siguiente"},
    {L"Replace", L"Reemplazar"}, {L"Search", L"Buscar"}, {L"File", L"Archivo"},
    {L"View", L"Ver"}, {L"Tools", L"Herramientas"}, {L"Window", L"Ventana"},
    {L"Help", L"Ayuda"}, {L"About", L"Acerca de"}, {L"Settings", L"Configuración"},
    {L"Options", L"Opciones"}, {L"Preferences", L"Preferencias"}, {L"Exit", L"Salir"},
    {L"Quit", L"Salir"}, {L"Print", L"Imprimir"}, {L"Page setup", L"Configurar página"},
    {L"Import", L"Importar"}, {L"Export", L"Exportar"}, {L"Next", L"Siguiente"},
    {L"Back", L"Atrás"}, {L"Previous", L"Anterior"}, {L"Finish", L"Finalizar"},
    {L"Retry", L"Reintentar"}, {L"Ignore", L"Omitir"}, {L"Abort", L"Anular"},
    {L"Continue", L"Continuar"}, {L"Browse", L"Examinar"}, {L"Refresh", L"Actualizar"},
    {L"Reload", L"Recargar"}, {L"Update", L"Actualizar"}, {L"Install", L"Instalar"},
    {L"Uninstall", L"Desinstalar"}, {L"Download", L"Descargar"}, {L"Upload", L"Subir"},
    {L"Login", L"Iniciar sesión"}, {L"Log in", L"Iniciar sesión"},
    {L"Sign in", L"Iniciar sesión"}, {L"Log out", L"Cerrar sesión"},
    {L"Sign out", L"Cerrar sesión"}, {L"Username", L"Nombre de usuario"},
    {L"Password", L"Contraseña"}, {L"Email", L"Correo electrónico"}, {L"Name", L"Nombre"},
    {L"Language", L"Idioma"}, {L"General", L"General"}, {L"Advanced", L"Avanzado"},
    {L"Home", L"Inicio"}, {L"Start", L"Iniciar"}, {L"Stop", L"Detener"},
    {L"Pause", L"Pausar"}, {L"Play", L"Reproducir"}, {L"Enable", L"Activar"},
    {L"Enabled", L"Activado"}, {L"Disable", L"Desactivar"}, {L"Disabled", L"Desactivado"},
    {L"On", L"Activado"}, {L"Off", L"Desactivado"}, {L"Yes to all", L"Sí a todo"},
    {L"No to all", L"No a todo"}, {L"Don't save", L"No guardar"}, {L"Send", L"Enviar"},
    {L"Reply", L"Responder"}, {L"Share", L"Compartir"}, {L"Properties", L"Propiedades"},
    {L"Details", L"Detalles"}, {L"Error", L"Error"}, {L"Warning", L"Advertencia"},
    {L"Information", L"Información"}, {L"Loading", L"Cargando"},
    {L"Please wait", L"Espere, por favor"}, {L"Learn more", L"Más información"},
    {L"Accept", L"Aceptar"}, {L"Decline", L"Rechazar"}, {L"I agree", L"Acepto"},
    {L"Submit", L"Enviar"}, {L"Reset", L"Restablecer"}, {L"Clear", L"Borrar"},
    {L"Done", L"Hecho"}, {L"Dismiss", L"Descartar"}, {L"Folder", L"Carpeta"},
    {L"Recent", L"Recientes"}, {L"Recent files", L"Archivos recientes"},
    {L"Favorites", L"Favoritos"}, {L"History", L"Historial"}, {L"Bookmarks", L"Marcadores"},
    {L"Downloads", L"Descargas"}, {L"Notifications", L"Notificaciones"},
    {L"Account", L"Cuenta"}, {L"Profile", L"Perfil"}, {L"Security", L"Seguridad"},
    {L"Privacy", L"Privacidad"}, {L"Appearance", L"Apariencia"}, {L"Theme", L"Tema"},
    {L"Zoom in", L"Acercar"}, {L"Zoom out", L"Alejar"}, {L"Full screen", L"Pantalla completa"},
    {L"Minimize", L"Minimizar"}, {L"Maximize", L"Maximizar"}, {L"Restore", L"Restaurar"},
    {L"Untitled", L"Sin título"}, {L"New document", L"Documento nuevo"},
    {L"Format", L"Formato"}, {L"Font", L"Fuente"}, {L"Word wrap", L"Ajuste de línea"},
    {L"Status bar", L"Barra de estado"}, {L"Go to", L"Ir a"}, {L"Time/Date", L"Fecha y hora"},
    {L"Match case", L"Coincidir mayúsculas y minúsculas"}, {L"Direction", L"Dirección"},
    {L"Up", L"Arriba"}, {L"Down", L"Abajo"}, {L"Rename", L"Cambiar nombre"},
    {L"Move", L"Mover"}, {L"Size", L"Tamaño"}, {L"Type", L"Tipo"}, {L"Date", L"Fecha"},
    {L"Description", L"Descripción"}, {L"Location", L"Ubicación"}, {L"Version", L"Versión"},
    {L"Status", L"Estado"}, {L"Result", L"Resultado"}, {L"Results", L"Resultados"},
    {L"Preview", L"Vista previa"}, {L"Tab", L"Pestaña"}, {L"Tabs", L"Pestañas"},
    {L"Color", L"Color"}, {L"Colors", L"Colores"}, {L"Select color", L"Seleccionar color"},
    {L"Transparent", L"Transparente"}, {L"Default", L"Predeterminado"},
    {L"Custom", L"Personalizado"}, {L"All", L"Todo"}, {L"None", L"Ninguno"},
    {L"Always on top", L"Siempre visible"}, {L"Show", L"Mostrar"}, {L"Hide", L"Ocultar"},
};

static std::unordered_map<std::wstring, std::wstring> g_dict;
static SRWLOCK g_lock = SRWLOCK_INIT;

static std::wstring Lower(std::wstring s) {
    if (!s.empty()) CharLowerBuffW(&s[0], (DWORD)s.size());
    return s;
}

static std::wstring Trim(const std::wstring& s) {
    size_t a = 0, b = s.size();
    while (a < b && iswspace(s[a])) a++;
    while (b > a && iswspace(s[b - 1])) b--;
    return s.substr(a, b - a);
}

static void LoadDictionary() {
    std::unordered_map<std::wstring, std::wstring> d;
    for (const Par& p : kBuiltIn) d[Lower(p.en)] = p.es;

    for (int i = 0;; i++) {
        PCWSTR raw = Wh_GetStringSetting(L"customWords[%d]", i);
        std::wstring entry = raw ? raw : L"";
        Wh_FreeStringSetting(raw);
        if (entry.empty()) break;
        size_t eq = entry.find(L'=');
        if (eq == std::wstring::npos || eq == 0) continue;
        std::wstring key = Lower(Trim(entry.substr(0, eq)));
        std::wstring val = Trim(entry.substr(eq + 1));
        if (!key.empty() && !val.empty()) d[key] = val;
    }

    AcquireSRWLockExclusive(&g_lock);
    g_dict.swap(d);
    ReleaseSRWLockExclusive(&g_lock);
}

// ----------------------------------------------------------------------------
// Lógica de traducción
// ----------------------------------------------------------------------------
static bool GetText(LPCWSTR p, int cch, std::wstring& out, int maxLen = 200) {
    if (!p) return false;
    if (cch < 0) {
        int n = 0;
        while (n <= maxLen && p[n]) n++;
        if (n > maxLen) return false;
        out.assign(p, n);
    } else {
        if (cch == 0 || cch > maxLen) return false;
        out.assign(p, cch);
    }
    return true;
}

// Traduce una cadena si coincide con el diccionario. Respeta espacios, puntuación final
// ("...", ":") y el carácter de acceso rápido '&'.
static bool TranslateText(std::wstring& s) {
    if (s.empty() || s.size() > 120) return false;

    size_t a = 0, b = s.size();
    while (a < b && iswspace(s[a])) a++;
    while (b > a && (iswspace(s[b - 1]) || s[b - 1] == L'.' || s[b - 1] == 0x2026 ||
                     s[b - 1] == L':' || s[b - 1] == L'!' || s[b - 1] == L'?'))
        b--;
    if (a >= b) return false;

    std::wstring key;
    bool amp = false;
    for (size_t i = a; i < b; i++) {
        if (s[i] == L'&' && i + 1 < b && iswalnum(s[i + 1]) && (i == a || !iswalnum(s[i - 1]))) {
            amp = true;
            continue;
        }
        key.push_back(s[i]);
    }
    key = Lower(key);

    std::wstring value;
    bool found = false;
    AcquireSRWLockShared(&g_lock);
    auto it = g_dict.find(key);
    if (it != g_dict.end()) {
        value = it->second;
        found = true;
    }
    ReleaseSRWLockShared(&g_lock);
    if (!found) return false;

    if (amp) {
        for (size_t i = 0; i < value.size(); i++) {
            if (iswalnum(value[i])) {
                value.insert(i, 1, L'&');
                break;
            }
        }
    }
    s = s.substr(0, a) + value + s.substr(b);
    return true;
}

// Para títulos de ventana: prueba la cadena completa y, si no, cada segmento separado por " - ", " – ", " — " o " | ".
static bool TranslateTitle(std::wstring& s) {
    if (TranslateText(s)) return true;

    static const wchar_t* seps[] = {L" - ", L" \x2013 ", L" \x2014 ", L" | "};
    std::wstring result;
    bool changed = false;
    size_t pos = 0;
    while (pos <= s.size()) {
        size_t next = std::wstring::npos;
        size_t sepLen = 0;
        for (const wchar_t* sep : seps) {
            size_t f = s.find(sep, pos);
            if (f != std::wstring::npos && f < next) {
                next = f;
                sepLen = wcslen(sep);
            }
        }
        std::wstring seg = (next == std::wstring::npos) ? s.substr(pos) : s.substr(pos, next - pos);
        if (TranslateText(seg)) changed = true;
        result += seg;
        if (next == std::wstring::npos) break;
        result += s.substr(next, sepLen);
        pos = next + sepLen;
    }
    if (changed) s = result;
    return changed;
}

static bool IsEditClassName(const wchar_t* cls) {
    std::wstring l = Lower(cls);
    return l.find(L"edit") != std::wstring::npos || l.find(L"scintilla") != std::wstring::npos;
}

static bool IsEditWindow(HWND h) {
    wchar_t cls[64];
    if (!h || !GetClassNameW(h, cls, ARRAYSIZE(cls))) return false;
    return IsEditClassName(cls);
}

// ----------------------------------------------------------------------------
// Menús: se traducen al cargarlos, asignarlos o mostrarlos
// ----------------------------------------------------------------------------
static void TranslateMenu(HMENU menu, int depth = 0) {
    if (!menu || depth > 8) return;
    int n = GetMenuItemCount(menu);
    if (n <= 0 || n > 500) return;

    for (int i = 0; i < n; i++) {
        wchar_t buf[512];
        MENUITEMINFOW mii = {};
        mii.cbSize = sizeof(mii);
        mii.fMask = MIIM_FTYPE | MIIM_STRING | MIIM_SUBMENU;
        mii.dwTypeData = buf;
        mii.cch = ARRAYSIZE(buf) - 1;
        if (!GetMenuItemInfoW(menu, i, TRUE, &mii)) continue;

        if (mii.hSubMenu) TranslateMenu(mii.hSubMenu, depth + 1);
        if (mii.fType & (MFT_SEPARATOR | MFT_OWNERDRAW | MFT_BITMAP)) continue;
        if (mii.cch == 0) continue;

        std::wstring text(buf, mii.cch);
        size_t tab = text.find(L'\t');  // "&Guardar\tCtrl+S": el atajo no se traduce
        std::wstring left = (tab == std::wstring::npos) ? text : text.substr(0, tab);
        std::wstring right = (tab == std::wstring::npos) ? L"" : text.substr(tab);
        if (!TranslateText(left)) continue;

        std::wstring nuevo = left + right;
        MENUITEMINFOW set = {};
        set.cbSize = sizeof(set);
        set.fMask = MIIM_STRING;
        set.dwTypeData = (LPWSTR)nuevo.c_str();
        SetMenuItemInfoW(menu, i, TRUE, &set);
    }
}

// ----------------------------------------------------------------------------
// Hooks
// ----------------------------------------------------------------------------
using SetWindowTextW_t = BOOL(WINAPI*)(HWND, LPCWSTR);
static SetWindowTextW_t SetWindowTextW_Original;
BOOL WINAPI SetWindowTextW_Hook(HWND hwnd, LPCWSTR text) {
    std::wstring s;
    if (text && !IsEditWindow(hwnd) && GetText(text, -1, s, 500) && TranslateTitle(s))
        return SetWindowTextW_Original(hwnd, s.c_str());
    return SetWindowTextW_Original(hwnd, text);
}

using SetDlgItemTextW_t = BOOL(WINAPI*)(HWND, int, LPCWSTR);
static SetDlgItemTextW_t SetDlgItemTextW_Original;
BOOL WINAPI SetDlgItemTextW_Hook(HWND dlg, int id, LPCWSTR text) {
    std::wstring s;
    if (text && !IsEditWindow(GetDlgItem(dlg, id)) && GetText(text, -1, s) && TranslateText(s))
        return SetDlgItemTextW_Original(dlg, id, s.c_str());
    return SetDlgItemTextW_Original(dlg, id, text);
}

using CreateWindowExW_t = HWND(WINAPI*)(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int, HWND, HMENU, HINSTANCE, LPVOID);
static CreateWindowExW_t CreateWindowExW_Original;
HWND WINAPI CreateWindowExW_Hook(DWORD ex, LPCWSTR cls, LPCWSTR name, DWORD style, int x, int y,
                                 int w, int h, HWND parent, HMENU menu, HINSTANCE inst, LPVOID param) {
    std::wstring s;
    if (name && !IS_INTRESOURCE(name) && !(cls && !IS_INTRESOURCE(cls) && IsEditClassName(cls)) &&
        GetText(name, -1, s, 500) && TranslateTitle(s))
        return CreateWindowExW_Original(ex, cls, s.c_str(), style, x, y, w, h, parent, menu, inst, param);
    return CreateWindowExW_Original(ex, cls, name, style, x, y, w, h, parent, menu, inst, param);
}

using DrawTextW_t = int(WINAPI*)(HDC, LPCWSTR, int, LPRECT, UINT);
static DrawTextW_t DrawTextW_Original;
int WINAPI DrawTextW_Hook(HDC hdc, LPCWSTR text, int cch, LPRECT rc, UINT fmt) {
    std::wstring s;
    if (!(fmt & DT_MODIFYSTRING) && GetText(text, cch, s) && TranslateText(s))
        return DrawTextW_Original(hdc, s.c_str(), (int)s.size(), rc, fmt);
    return DrawTextW_Original(hdc, text, cch, rc, fmt);
}

using DrawTextExW_t = int(WINAPI*)(HDC, LPWSTR, int, LPRECT, UINT, LPDRAWTEXTPARAMS);
static DrawTextExW_t DrawTextExW_Original;
int WINAPI DrawTextExW_Hook(HDC hdc, LPWSTR text, int cch, LPRECT rc, UINT fmt, LPDRAWTEXTPARAMS p) {
    std::wstring s;
    if (!(fmt & DT_MODIFYSTRING) && GetText(text, cch, s) && TranslateText(s))
        return DrawTextExW_Original(hdc, (LPWSTR)s.c_str(), (int)s.size(), rc, fmt, p);
    return DrawTextExW_Original(hdc, text, cch, rc, fmt, p);
}

using TextOutW_t = BOOL(WINAPI*)(HDC, int, int, LPCWSTR, int);
static TextOutW_t TextOutW_Original;
BOOL WINAPI TextOutW_Hook(HDC hdc, int x, int y, LPCWSTR text, int c) {
    std::wstring s;
    if (c > 0 && GetText(text, c, s) && TranslateText(s))
        return TextOutW_Original(hdc, x, y, s.c_str(), (int)s.size());
    return TextOutW_Original(hdc, x, y, text, c);
}

using ExtTextOutW_t = BOOL(WINAPI*)(HDC, int, int, UINT, const RECT*, LPCWSTR, UINT, const INT*);
static ExtTextOutW_t ExtTextOutW_Original;
BOOL WINAPI ExtTextOutW_Hook(HDC hdc, int x, int y, UINT options, const RECT* rc, LPCWSTR text, UINT c, const INT* dx) {
    std::wstring s;
    if (c > 0 && !(options & ETO_GLYPH_INDEX) && GetText(text, (int)c, s) && TranslateText(s))
        return ExtTextOutW_Original(hdc, x, y, options & ~ETO_PDY, rc, s.c_str(), (UINT)s.size(), nullptr);
    return ExtTextOutW_Original(hdc, x, y, options, rc, text, c, dx);
}

using DrawThemeText_t = HRESULT(WINAPI*)(HTHEME, HDC, int, int, LPCWSTR, int, DWORD, DWORD, LPCRECT);
static DrawThemeText_t DrawThemeText_Original;
HRESULT WINAPI DrawThemeText_Hook(HTHEME th, HDC hdc, int part, int state, LPCWSTR text, int cch,
                                  DWORD flags, DWORD flags2, LPCRECT rc) {
    std::wstring s;
    if (GetText(text, cch, s) && TranslateText(s))
        return DrawThemeText_Original(th, hdc, part, state, s.c_str(), (int)s.size(), flags, flags2, rc);
    return DrawThemeText_Original(th, hdc, part, state, text, cch, flags, flags2, rc);
}

using DrawThemeTextEx_t = HRESULT(WINAPI*)(HTHEME, HDC, int, int, LPCWSTR, int, DWORD, LPRECT, const DTTOPTS*);
static DrawThemeTextEx_t DrawThemeTextEx_Original;
HRESULT WINAPI DrawThemeTextEx_Hook(HTHEME th, HDC hdc, int part, int state, LPCWSTR text, int cch,
                                    DWORD flags, LPRECT rc, const DTTOPTS* opt) {
    std::wstring s;
    if (GetText(text, cch, s) && TranslateText(s))
        return DrawThemeTextEx_Original(th, hdc, part, state, s.c_str(), (int)s.size(), flags, rc, opt);
    return DrawThemeTextEx_Original(th, hdc, part, state, text, cch, flags, rc, opt);
}

using LoadStringW_t = int(WINAPI*)(HINSTANCE, UINT, LPWSTR, int);
static LoadStringW_t LoadStringW_Original;
int WINAPI LoadStringW_Hook(HINSTANCE inst, UINT id, LPWSTR buf, int max) {
    int len = LoadStringW_Original(inst, id, buf, max);
    if (len > 0 && buf && max > 0) {
        std::wstring s(buf, len);
        if (TranslateText(s) && (int)s.size() < max) {
            wmemcpy(buf, s.c_str(), s.size() + 1);
            return (int)s.size();
        }
    }
    return len;
}

using TrackPopupMenu_t = BOOL(WINAPI*)(HMENU, UINT, int, int, int, HWND, const RECT*);
static TrackPopupMenu_t TrackPopupMenu_Original;
BOOL WINAPI TrackPopupMenu_Hook(HMENU m, UINT f, int x, int y, int r, HWND h, const RECT* rc) {
    TranslateMenu(m);
    return TrackPopupMenu_Original(m, f, x, y, r, h, rc);
}

using TrackPopupMenuEx_t = BOOL(WINAPI*)(HMENU, UINT, int, int, HWND, LPTPMPARAMS);
static TrackPopupMenuEx_t TrackPopupMenuEx_Original;
BOOL WINAPI TrackPopupMenuEx_Hook(HMENU m, UINT f, int x, int y, HWND h, LPTPMPARAMS p) {
    TranslateMenu(m);
    return TrackPopupMenuEx_Original(m, f, x, y, h, p);
}

using SetMenu_t = BOOL(WINAPI*)(HWND, HMENU);
static SetMenu_t SetMenu_Original;
BOOL WINAPI SetMenu_Hook(HWND h, HMENU m) {
    TranslateMenu(m);
    return SetMenu_Original(h, m);
}

using LoadMenuW_t = HMENU(WINAPI*)(HINSTANCE, LPCWSTR);
static LoadMenuW_t LoadMenuW_Original;
HMENU WINAPI LoadMenuW_Hook(HINSTANCE inst, LPCWSTR name) {
    HMENU m = LoadMenuW_Original(inst, name);
    TranslateMenu(m);
    return m;
}

using LoadMenuIndirectW_t = HMENU(WINAPI*)(const MENUTEMPLATEW*);
static LoadMenuIndirectW_t LoadMenuIndirectW_Original;
HMENU WINAPI LoadMenuIndirectW_Hook(const MENUTEMPLATEW* t) {
    HMENU m = LoadMenuIndirectW_Original(t);
    TranslateMenu(m);
    return m;
}

// ----------------------------------------------------------------------------
// Inicio y ajustes
// ----------------------------------------------------------------------------
#define HOOK(fn) Wh_SetFunctionHook((void*)fn, (void*)fn##_Hook, (void**)&fn##_Original)

BOOL Wh_ModInit() {
    LoadDictionary();

    HOOK(SetWindowTextW);
    HOOK(SetDlgItemTextW);
    HOOK(CreateWindowExW);
    HOOK(DrawTextW);
    HOOK(DrawTextExW);
    HOOK(TextOutW);
    HOOK(ExtTextOutW);
    HOOK(LoadStringW);
    HOOK(TrackPopupMenu);
    HOOK(TrackPopupMenuEx);
    HOOK(SetMenu);
    HOOK(LoadMenuW);
    HOOK(LoadMenuIndirectW);

    if (HMODULE ux = LoadLibraryW(L"uxtheme.dll")) {
        if (void* p = (void*)GetProcAddress(ux, "DrawThemeText"))
            Wh_SetFunctionHook(p, (void*)DrawThemeText_Hook, (void**)&DrawThemeText_Original);
        if (void* p = (void*)GetProcAddress(ux, "DrawThemeTextEx"))
            Wh_SetFunctionHook(p, (void*)DrawThemeTextEx_Hook, (void**)&DrawThemeTextEx_Original);
    }
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadDictionary();
}

void Wh_ModUninit() {
}