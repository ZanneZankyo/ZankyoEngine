#include "WindowsUtils.h"
#include "WindowsIncludes.h"

std::wstring WindowsUtils::strToWStr(const std::string& str)
{
    if (!str.empty())
    {
        int wStrSize = MultiByteToWideChar(CP_UTF8, 0, str.data(), static_cast<int>(str.size()), nullptr, 0);
        std::wstring wStr(wStrSize, 0);
        MultiByteToWideChar(CP_UTF8, 0, str.data(), static_cast<int>(str.size()), wStr.data(), wStrSize);
        return wStr;
    }
    return std::wstring();
}
