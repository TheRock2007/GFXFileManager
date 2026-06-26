#include "PK2PayloadCrypto.h"
#include <algorithm>
#include <cstring>
#include <Shlwapi.h>
#pragma comment(lib, "shlwapi.lib")

#include "EncKeyDef.h"
#include "FilenameLists.h"

static bool g_initialized = false;

static std::string NormalizePath(const std::string& input)
{
    std::string s = input;
    std::replace(s.begin(), s.end(), '/', '\\');
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return (char)tolower(c); });
    return s;
}

void PK2PayloadCrypto_Initialize()
{
    if (g_initialized)
        return;
    InitializeNonEncryptedFiles();
    InitializeEncryptedFiles();
    g_initialized = true;
}

bool PK2PayloadCrypto_ShouldDecrypt(const std::string& path)
{
    (void)path;
    PK2PayloadCrypto_Initialize();
    // Disable payload decryption here. The current XOR/table logic is not Joymax-compatible
    // for this client and corrupts file contents, which leads to "File Load Fail" at runtime.
    return false;
}

void PK2PayloadCrypto_DecryptBuffer(char* buffer, int length)
{
    if (!buffer || length <= 0)
        return;

    for (int i = 0; i < length; ++i)
    {
        unsigned char temp = DECRYPTION_TABLE[static_cast<unsigned char>(buffer[i])];
        buffer[i] = static_cast<char>(temp ^ ENC_DEC_XOR_KEY);
    }
}
