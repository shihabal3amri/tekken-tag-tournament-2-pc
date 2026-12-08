#pragma once
#include <cstdlib>
#include <string>

// Where the game keeps what it writes (saves, settings.ini, servers.ini, the log, net\ and community\), with a trailing
// backslash. Started by RecompLauncher: RECOMPLAUNCHER_DATA, the game's {data} folder (the launcher passes it to the
// game and to the setup step, so the setup's shader pass gets it too). Otherwise %LOCALAPPDATA%\TTT2Recomp\, as
// before. Empty when neither is set: each caller keeps its own fallback for that.
inline std::wstring UserDataDir()
{
    if (const wchar_t* data = _wgetenv(L"RECOMPLAUNCHER_DATA"); data && *data)
    {
        std::wstring dir(data);
        if (dir.back() != L'\\' && dir.back() != L'/') dir += L'\\';
        return dir;
    }
    const wchar_t* local = _wgetenv(L"LOCALAPPDATA");
    return local && *local ? std::wstring(local) + L"\\TTT2Recomp\\" : std::wstring();
}

// The same for the callers that build their paths as narrow (ANSI code page) strings.
inline std::string UserDataDirA()
{
    if (const char* data = std::getenv("RECOMPLAUNCHER_DATA"); data && *data)
    {
        std::string dir(data);
        if (dir.back() != '\\' && dir.back() != '/') dir += '\\';
        return dir;
    }
    const char* local = std::getenv("LOCALAPPDATA");
    return local && *local ? std::string(local) + "\\TTT2Recomp\\" : std::string();
}

// The folder the shader cache goes in, with a trailing backslash: {data}\cache\ under RecompLauncher (its backups and
// cloud saves leave cache folders out), otherwise %LOCALAPPDATA%\TTT2Recomp\ as before.
inline std::string UserCacheDirA()
{
    const char* data = std::getenv("RECOMPLAUNCHER_DATA");
    return data && *data ? UserDataDirA() + "cache\\" : UserDataDirA();
}
