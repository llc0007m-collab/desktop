#include "Storage.h"
#include <shlobj.h>
#include <fstream>
#include <nlohmann/json.hpp>

namespace dio {

using nlohmann::json;

static std::string ToUtf8(const std::wstring& ws) {
    if (ws.empty()) return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, ws.data(),
        static_cast<int>(ws.size()), nullptr, 0, nullptr, nullptr);
    std::string s(n, 0);
    WideCharToMultiByte(CP_UTF8, 0, ws.data(),
        static_cast<int>(ws.size()), s.data(), n, nullptr, nullptr);
    return s;
}

static std::wstring ToWide(const std::string& s) {
    if (s.empty()) return {};
    int n = MultiByteToWideChar(CP_UTF8, 0, s.data(),
        static_cast<int>(s.size()), nullptr, 0);
    std::wstring w(n, 0);
    MultiByteToWideChar(CP_UTF8, 0, s.data(),
        static_cast<int>(s.size()), w.data(), n);
    return w;
}

std::filesystem::path DefaultLayoutPath() {
    PWSTR p = nullptr;
    std::filesystem::path out;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_RoamingAppData, 0, nullptr, &p))) {
        out = std::filesystem::path(p) / L"DesktopIconOverlay";
        CoTaskMemFree(p);
        std::error_code ec;
        std::filesystem::create_directories(out, ec);
        out /= L"layout.json";
    }
    return out;
}

bool LoadLayout(const std::filesystem::path& p, Layout& out) {
    std::ifstream f(p);
    if (!f) return false;
    json j;
    try { f >> j; } catch (...) { return false; }

    for (auto& jg : j.value("groups", json::array())) {
        Group g;
        g.id = jg.value("id", std::string{});
        g.title = ToWide(jg.value("title", std::string{}));
        g.collapsed = jg.value("collapsed", false);
        g.order = jg.value("order", 0);
        out.groups.push_back(std::move(g));
    }
    for (auto& jr : j.value("rules", json::array())) {
        Rule r;
        r.id = jr.value("id", std::string{});
        r.groupId = jr.value("groupId", std::string{});
        for (auto& e : jr.value("extMatches", json::array()))
            r.extMatches.push_back(ToWide(e.get<std::string>()));
        for (auto& s : jr.value("pathContains", json::array()))
            r.pathContains.push_back(ToWide(s.get<std::string>()));
        out.rules.push_back(std::move(r));
    }
    for (auto& ji : j.value("icons", json::array())) {
        IconItem it;
        it.path = ToWide(ji.value("path", std::string{}));
        it.groupId = ji.value("groupId", std::string{});
        it.pinned = ji.value("pinned", false);
        it.pos.x = ji.value("x", 0);
        it.pos.y = ji.value("y", 0);
        out.icons.push_back(std::move(it));
    }
    return true;
}

bool SaveLayout(const std::filesystem::path& p, const Layout& in) {
    json j;
    j["version"] = 1;
    j["groups"] = json::array();
    for (const auto& g : in.groups) {
        j["groups"].push_back({
            {"id", g.id},
            {"title", ToUtf8(g.title)},
            {"collapsed", g.collapsed},
            {"order", g.order},
        });
    }
    j["rules"] = json::array();
    for (const auto& r : in.rules) {
        json je = json::array();
        json jp = json::array();
        for (const auto& e : r.extMatches) je.push_back(ToUtf8(e));
        for (const auto& s : r.pathContains) jp.push_back(ToUtf8(s));
        j["rules"].push_back({
            {"id", r.id},
            {"groupId", r.groupId},
            {"extMatches", je},
            {"pathContains", jp},
        });
    }
    j["icons"] = json::array();
    for (const auto& it : in.icons) {
        j["icons"].push_back({
            {"path", ToUtf8(it.path)},
            {"groupId", it.groupId},
            {"pinned", it.pinned},
            {"x", static_cast<long>(it.pos.x)},
            {"y", static_cast<long>(it.pos.y)},
        });
    }

    std::ofstream f(p, std::ios::trunc);
    if (!f) return false;
    f << j.dump(2);
    return true;
}

} // namespace dio
