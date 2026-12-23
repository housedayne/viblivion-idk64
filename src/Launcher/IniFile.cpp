// Reads and edits Oblivion.ini in place.
#include "IniFile.h"
#include "Platform.h"

#include <cstdio>
#include <fstream>
#include <iterator>
#ifdef _WIN32
#include <io.h>
static int SyncFile(FILE* apFile) { return _commit(_fileno(apFile)); }
#else
#include <unistd.h>
static int SyncFile(FILE* apFile) { return fsync(fileno(apFile)); }
#endif

namespace fs = std::filesystem;

static const size_t kNone = (size_t)-1;

static std::string Trim(const std::string& akText)
{
    size_t uiFirst = akText.find_first_not_of(" \t");
    if (uiFirst == std::string::npos)
        return std::string();
    return akText.substr(uiFirst, akText.find_last_not_of(" \t") - uiFirst + 1);
}

// The name in "[name]", or false for any other line.
static bool SectionName(const std::string& akLine, std::string& arName)
{
    std::string kLine = Trim(akLine);
    size_t uiEnd = kLine.find(']');
    if (kLine.empty() || kLine[0] != '[' || uiEnd == std::string::npos)
        return false;
    arName = Trim(kLine.substr(1, uiEnd - 1));
    return true;
}

bool IniFile::Load(const fs::path& akPath)
{
    kLines.clear();
    bCrLf = true;
    bLastLineEnds = true;
    std::ifstream kFile(akPath, std::ios::binary);
    if (!kFile)
        return false;
    std::string kText((std::istreambuf_iterator<char>(kFile)), std::istreambuf_iterator<char>());
    size_t uiFirstEnd = kText.find('\n');
    bCrLf = uiFirstEnd == std::string::npos || (uiFirstEnd && kText[uiFirstEnd - 1] == '\r');
    bLastLineEnds = kText.empty() || kText.back() == '\n';
    for (size_t i = 0; i < kText.size();)
    {
        size_t uiEnd = kText.find('\n', i);
        if (uiEnd == std::string::npos)
            uiEnd = kText.size();
        std::string kLine = kText.substr(i, uiEnd - i);
        if (bCrLf && !kLine.empty() && kLine.back() == '\r')
            kLine.pop_back();
        kLines.push_back(kLine);
        i = uiEnd + 1;
    }
    return true;
}

bool IniFile::Save(const fs::path& akPath, std::string& arError) const
{
    std::error_code ec;
    fs::path kTarget = fs::exists(akPath, ec) ? fs::canonical(akPath, ec) : akPath; // keep a symbolic link a link
    if (fs::exists(kTarget, ec) && !plat::IsWritable(kTarget))
    {
        arError = kTarget.filename().string() + " is read-only, so nothing was changed";
        return false;
    }
    fs::path kTemp = kTarget;
    kTemp += ".tmp";
    FILE* pFile = fopen(kTemp.string().c_str(), "wb");
    if (!pFile)
    {
        arError = "Can't write to " + kTarget.parent_path().string();
        return false;
    }
    std::string kText;
    for (size_t i = 0; i < kLines.size(); ++i)
    {
        kText += kLines[i];
        if (i + 1 < kLines.size() || bLastLineEnds)
            kText += bCrLf ? "\r\n" : "\n";
    }
    bool bOk = fwrite(kText.data(), 1, kText.size(), pFile) == kText.size();
    bOk = !fflush(pFile) && !SyncFile(pFile) && bOk;
    bOk = !fclose(pFile) && bOk;
    if (bOk)
    {
        fs::file_status kStatus = fs::status(kTarget, ec);
        if (fs::exists(kStatus))
            fs::permissions(kTemp, kStatus.permissions(), ec);
        fs::rename(kTemp, kTarget, ec);
        bOk = !ec;
    }
    if (!bOk)
    {
        fs::remove(kTemp, ec);
        arError = "Couldn't save " + kTarget.string();
    }
    return bOk;
}

// The key's line, or kNone; arSectionEnd is then where the section's last entry ends, or kNone without the section.
size_t IniFile::Find(const char* apSection, const char* apKey, size_t& arSectionEnd) const
{
    arSectionEnd = kNone;
    bool bInside = false;
    int iSections = 0; // a repeated section counts too, but new keys go into the first
    std::string kName;
    for (size_t i = 0; i < kLines.size(); ++i)
    {
        if (SectionName(kLines[i], kName))
        {
            bInside = !plat::CompareNoCase(kName.c_str(), apSection);
            if (bInside && !iSections++)
                arSectionEnd = i + 1;
            continue;
        }
        std::string kLine = Trim(kLines[i]);
        if (!bInside || kLine.empty())
            continue;
        if (iSections == 1)
            arSectionEnd = i + 1;
        size_t uiEquals = kLine.find('=');
        if (kLine[0] != ';' && uiEquals != std::string::npos &&
            !plat::CompareNoCase(Trim(kLine.substr(0, uiEquals)).c_str(), apKey))
            return i;
    }
    return kNone;
}

bool IniFile::Get(const char* apSection, const char* apKey, std::string& arValue) const
{
    size_t uiEnd, uiLine = Find(apSection, apKey, uiEnd);
    if (uiLine == kNone)
        return false;
    arValue = Trim(kLines[uiLine].substr(kLines[uiLine].find('=') + 1));
    return true;
}

void IniFile::Set(const char* apSection, const char* apKey, const std::string& akValue)
{
    size_t uiEnd, uiLine = Find(apSection, apKey, uiEnd);
    if (uiLine != kNone)
    {
        kLines[uiLine].replace(kLines[uiLine].find('=') + 1, std::string::npos, akValue);
        return;
    }
    if (uiEnd == kNone)
    {
        kLines.push_back(std::string("[") + apSection + "]");
        uiEnd = kLines.size();
        bLastLineEnds = true;
    }
    kLines.insert(kLines.begin() + uiEnd, std::string(apKey) + "=" + akValue);
}
