// Reads and edits Oblivion.ini in place: every line the launcher does not change stays byte for byte as it was.
#pragma once

#include <filesystem>
#include <string>
#include <vector>

class IniFile
{
public:
    bool Load(const std::filesystem::path& akPath);
    // Writes a new file beside the old one, then swaps it in, so a crash or a full disk cannot leave half an ini.
    bool Save(const std::filesystem::path& akPath, std::string& arError) const;

    // The first match wins and names ignore case, as in the game's own reader.
    bool Get(const char* apSection, const char* apKey, std::string& arValue) const;
    void Set(const char* apSection, const char* apKey, const std::string& akValue);

private:
    size_t Find(const char* apSection, const char* apKey, size_t& arSectionEnd) const;

    std::vector<std::string> kLines; // without their line ends
    bool bCrLf = true;
    bool bLastLineEnds = true;
};
