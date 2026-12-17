// Instala el arreglo: copia obs-streamelements-core.dll/.pdb (junto a este
// .exe) encima de SE.Live, guardando antes el original.
// SE.Live se instala en ProgramData desde la versión 26.12; antes, en la
// carpeta de OBS. OBS 33 mira primero la nueva, así que se actualiza cada una
// que exista. "plugins\\...\\bin\\64bit" es solo para OBS 32: no se toca.
// Con /S no muestra ventanas (para probarlo automáticamente).
#include <windows.h>
#include <shlobj.h>
#include <tlhelp32.h>
#include <wchar.h>

#define TITLE L"SE.Live arreglado"

static BOOL silent;

static void msg(const wchar_t *text, UINT icon)
{
	if (silent)
		return;
	MessageBoxW(NULL, text, TITLE, MB_OK | icon);
}

static BOOL obs_running(void)
{
	PROCESSENTRY32W pe = {sizeof(pe)};
	HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	BOOL found = FALSE;
	if (snap == INVALID_HANDLE_VALUE)
		return FALSE;
	for (BOOL ok = Process32FirstW(snap, &pe); ok && !found;
	     ok = Process32NextW(snap, &pe))
		found = _wcsicmp(pe.szExeFile, L"obs64.exe") == 0;
	CloseHandle(snap);
	return found;
}

static BOOL exists(const wchar_t *path)
{
	return GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES;
}

int WINAPI wWinMain(HINSTANCE h, HINSTANCE p, PWSTR cmd, int show)
{
	const wchar_t *dll = L"obs-streamelements-core.dll";
	const wchar_t *files[] = {dll, L"obs-streamelements-core.pdb"};
	wchar_t obs[MAX_PATH] = L"C:\\Program Files\\obs-studio";
	wchar_t data[MAX_PATH] = L"C:\\ProgramData";
	wchar_t here[MAX_PATH], dirs[3][MAX_PATH], src[MAX_PATH],
		dst[MAX_PATH], bak[MAX_PATH];
	DWORD size = sizeof(obs);
	int found = 0;

	silent = wcscmp(cmd, L"/S") == 0;

	// La carpeta de OBS la guarda su instalador en el registro.
	RegGetValueW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\OBS Studio", NULL,
		     RRF_RT_REG_SZ, NULL, obs, &size);
	SHGetFolderPathW(NULL, CSIDL_COMMON_APPDATA, NULL, 0, data);

	swprintf(dirs[0], MAX_PATH,
		 L"%ls\\obs-studio\\plugins\\obs-streamelements-core", data);
	swprintf(dirs[1], MAX_PATH, L"%ls\\plugins\\obs-streamelements-core",
		 obs);
	swprintf(dirs[2], MAX_PATH, L"%ls\\obs-plugins\\64bit", obs);

	for (int d = 0; d < 3; d++) {
		swprintf(dst, MAX_PATH, L"%ls\\%ls", dirs[d], dll);
		found += exists(dst);
	}

	if (!found) {
		msg(L"No encuentro SE.Live instalado en OBS.\n\n"
		    L"Instala primero SE.Live oficial y vuelve a abrir este programa.",
		    MB_ICONERROR);
		return 1;
	}

	while (obs_running())
		if (silent ||
		    MessageBoxW(NULL,
				L"OBS está abierto.\n\nCiérralo y pulsa «Reintentar».",
				TITLE, MB_RETRYCANCEL | MB_ICONWARNING) !=
			    IDRETRY)
			return 1;

	GetModuleFileNameW(NULL, here, MAX_PATH);
	*wcsrchr(here, L'\\') = 0;

	for (int d = 0; d < 3; d++) {
		swprintf(dst, MAX_PATH, L"%ls\\%ls", dirs[d], dll);
		if (!exists(dst))
			continue;

		// Copia de seguridad del original, solo si aún no hay una.
		swprintf(bak, MAX_PATH, L"%ls.bak", dst);
		CopyFileW(dst, bak, TRUE);

		for (int i = 0; i < 2; i++) {
			swprintf(src, MAX_PATH, L"%ls\\%ls", here, files[i]);
			swprintf(dst, MAX_PATH, L"%ls\\%ls", dirs[d], files[i]);
			if (!CopyFileW(src, dst, FALSE)) {
				wchar_t text[MAX_PATH * 2];
				swprintf(text, MAX_PATH * 2,
					 L"No he podido copiar:\n%ls\n\n"
					 L"Comprueba que el zip está descomprimido y que "
					 L"este programa está en la misma carpeta que el .dll.",
					 src);
				msg(text, MB_ICONERROR);
				return 1;
			}
		}
	}

	msg(L"¡Arreglo instalado!\n\nYa puedes abrir OBS.", MB_ICONINFORMATION);
	return 0;
}
