#pragma once
#include <string>

bool PK2PayloadCrypto_ShouldDecrypt(const std::string& path);
void PK2PayloadCrypto_DecryptBuffer(char* buffer, int length);
void PK2PayloadCrypto_Initialize();
