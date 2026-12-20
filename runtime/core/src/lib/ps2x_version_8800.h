// port 8800: the game's version ("Beta 0.85"), one place for it, and the update note.
//
// The version is the one line of core/VERSION.txt. CMake reads it and hands it to sho.exe and launcher.exe as
// SHO_GAME_VERSION (and to Explorer's Properties > Details as the product version). A new number = that one line.
//
// The launcher (port 8801) asks GitHub for the newest release when it opens and writes what it found to
// update_note.txt beside sho.exe. The game never goes online: its main menu (port 8802) reads that note and shows
// "update available" when the note's release is newer than the game itself.
//
// Version numbers: the first run of digits and dots in the text ("Beta 0.85" -> 0.85, tag "v0.86" -> 0.86). The
// part after the first dot is read as decimals, as a person reads it: 0.9 is newer than 0.85, 1.0 newer than both.
// Anything after a second dot counts as a whole number (0.85.1 is newer than 0.85).
#pragma once

#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#if __has_include("sho_version_8800.h")
#include "sho_version_8800.h" // (made by CMake from core/VERSION.txt)
#endif
#ifndef SHO_GAME_VERSION
#define SHO_GAME_VERSION "unknown"
#endif
#ifndef SHO_UPDATE_REPO
#define SHO_UPDATE_REPO "JawsoTW/Silent-Hill-Origins-Native-Port"
#endif
#ifndef SHO_UPDATE_ASSET
#define SHO_UPDATE_ASSET "SHO_Native_Port_Windows.zip"
#endif

namespace sho8800
{
    // port 8805: TESTING ONLY - the launcher can pretend to be an older version (update.ini test_version=), so
    // Update now can be tried against a real release; the game never sets it
    inline std::string &versionOverride()
    {
        static std::string pretend;
        return pretend;
    }
    inline const char *version()
    {
        const std::string &pretend = versionOverride();
        return pretend.empty() ? SHO_GAME_VERSION : pretend.c_str();
    }

    // the number in a version text, as its parts ("0.85" -> "0", "85"); empty = no number in it
    inline std::vector<std::string> versionParts(const std::string &text)
    {
        std::vector<std::string> parts;
        size_t i = 0;
        while (i < text.size() && !std::isdigit(static_cast<unsigned char>(text[i])))
            ++i;
        std::string cur;
        for (; i < text.size(); ++i)
        {
            const char c = text[i];
            if (std::isdigit(static_cast<unsigned char>(c)))
                cur += c;
            else if (c == '.' && !cur.empty() && i + 1 < text.size() && std::isdigit(static_cast<unsigned char>(text[i + 1])))
            {
                parts.push_back(cur);
                cur.clear();
            }
            else
                break;
        }
        if (!cur.empty())
            parts.push_back(cur);
        return parts;
    }

    // port 8809: letters right after the number ("0.90a" -> "a", "Beta 0.90" -> ""), lower case
    inline std::string versionLetters(const std::string &text)
    {
        size_t i = 0;
        while (i < text.size() && !std::isdigit(static_cast<unsigned char>(text[i])))
            ++i;
        while (i < text.size() && (std::isdigit(static_cast<unsigned char>(text[i])) ||
                                   (text[i] == '.' && i + 1 < text.size() && std::isdigit(static_cast<unsigned char>(text[i + 1])))))
            ++i;
        std::string out;
        while (i < text.size() && std::isalpha(static_cast<unsigned char>(text[i])))
            out += static_cast<char>(std::tolower(static_cast<unsigned char>(text[i++])));
        return out;
    }

    // 1 when a is newer than b, -1 older, 0 the same; -2 when either has no number (then nothing is said).
    // Port 8809: with the same number, letters after it count: 0.90 < 0.90a < 0.90b
    inline int versionCompare(const std::string &a, const std::string &b)
    {
        const std::vector<std::string> pa = versionParts(a), pb = versionParts(b);
        if (pa.empty() || pb.empty())
            return -2;
        const size_t n = pa.size() > pb.size() ? pa.size() : pb.size();
        for (size_t k = 0; k < n; ++k)
        {
            std::string x = k < pa.size() ? pa[k] : "0", y = k < pb.size() ? pb[k] : "0";
            if (k == 1) // decimals: 0.9 = 0.90 > 0.85
            {
                while (x.size() < y.size())
                    x += '0';
                while (y.size() < x.size())
                    y += '0';
            }
            else // whole numbers: leading zeros don't count
            {
                x.erase(0, std::min(x.find_first_not_of('0'), x.size() - 1));
                y.erase(0, std::min(y.find_first_not_of('0'), y.size() - 1));
                if (x.size() != y.size())
                    return x.size() > y.size() ? 1 : -1;
            }
            if (x != y)
                return x > y ? 1 : -1;
        }
        const std::string la = versionLetters(a), lb = versionLetters(b); // port 8809
        if (la != lb)
            return la.size() != lb.size() ? (la.size() > lb.size() ? 1 : -1) : (la > lb ? 1 : -1);
        return 0;
    }

    // update_note.txt (beside sho.exe), written by the launcher: key=value lines
    //   latest=v0.86        the newest release's tag ("" = updates not checked: CHECK FOR UPDATES OFF)
    //   title=Beta 0.86     its title on GitHub
    //   checked=1765400000  when (seconds since 1970)
    struct Note
    {
        std::string latest, title;
        long long checked = 0;
    };
    inline const char *kNoteFile = "update_note.txt";

    inline bool readNote(const std::filesystem::path &file, Note &n)
    {
        std::ifstream in(file, std::ios::binary);
        if (!in)
            return false;
        std::string line;
        while (std::getline(in, line))
        {
            if (!line.empty() && line.back() == '\r')
                line.pop_back();
            const size_t eq = line.find('=');
            if (eq == std::string::npos)
                continue;
            const std::string k = line.substr(0, eq), v = line.substr(eq + 1);
            if (k == "latest")
                n.latest = v;
            else if (k == "title")
                n.title = v;
            else if (k == "checked")
                n.checked = std::atoll(v.c_str());
        }
        return true;
    }

    // a release as shown: its title when that has the same number as its tag, else the tag without a leading v
    // ("v0.87" -> "0.87")
    inline std::string shownName(const std::string &tag, const std::string &title)
    {
        if (!title.empty() && versionCompare(title, tag) == 0 && title.size() <= 40)
            return title;
        if (tag.size() > 1 && (tag[0] == 'v' || tag[0] == 'V') && std::isdigit(static_cast<unsigned char>(tag[1])))
            return tag.substr(1);
        return tag;
    }

    // the text to show for a newer release ("" = none newer than this game)
    inline std::string newerThanThis(const Note &n)
    {
        if (n.latest.empty() || versionCompare(n.latest, version()) != 1)
            return std::string();
        return shownName(n.latest, n.title);
    }
}
