// port 8801: the launcher's updater, what sho_launcher.cpp calls (sho_launcher_update.cpp)
#pragma once

#include <atomic>
#include <filesystem>
#include <string>

struct ShoUpdateRelease
{
    std::string tag, title, page; // tag_name, name, html_url
    std::string assetUrl;         // the game zip's browser_download_url ("" = the release has none by that name)
    std::string assetDigest;      // "sha256:..." when GitHub gave one
    long long assetSize = 0;
};

bool shoUpdateFetchLatest(const std::string &repo, const std::string &assetName, ShoUpdateRelease &r, std::string &why);
bool shoUpdateDownload(const std::string &url, const std::filesystem::path &to, std::atomic<long long> &got, std::atomic<long long> &total,
                       std::atomic<bool> &cancel, std::string &why);
bool shoUpdateCheckFile(const std::filesystem::path &file, long long size, const std::string &digest, std::string &why);
bool shoUpdateInstall(const std::filesystem::path &zip, const std::filesystem::path &gameDir, const std::string &oldVersion, int &done, std::string &why);
bool shoUpdateStartLauncher(const std::filesystem::path &exe, std::string &why);
void shoUpdateOpenPage(const std::string &url);
// port 8809: each platform updates from its own release file, never another platform's:
//   Windows                         SHO_Native_Port_Windows.zip      (the game folder's files swapped in)
//   Linux, run from the AppImage    SHO_Native_Port_Linux.AppImage   (the AppImage file itself replaced)
//   Linux, run from a game folder   SHO_Native_Port_Linux.tar.xz     (the game folder's files swapped in)
// A name with more after it works too (SHO_Native_Port_Linux_Beta_0.91.tar.xz), as long as the ending is the same
std::string shoUpdateAssetName();
std::filesystem::path shoUpdateAppImage(); // the AppImage this launcher was started from ("" = none)
// where the download goes: beside the AppImage for an AppImage (so it can be renamed into place), else updates/
std::filesystem::path shoUpdateDownloadPath(const std::filesystem::path &gameDir, const std::string &assetName);
// port 8803: a folder standing in for GitHub (update.ini test_source=, for testing the updater without a release):
// its latest.json is read as GitHub's answer and a download address that isn't https:// is a file in that folder.
// Empty = GitHub (the default)
void shoUpdateSetTestSource(const std::filesystem::path &folder);
