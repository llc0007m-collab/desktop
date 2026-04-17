#pragma once
#include <windows.h>
#include <d2d1.h>
#include <wincodec.h>
#include <wrl/client.h>
#include <string>
#include <unordered_map>

namespace dio {

// Caches Direct2D bitmaps extracted from Windows shell icons.
// Keyed by shortcut path; invalidated on render target recreation.
class IconCache {
public:
    bool Init(ID2D1RenderTarget* rt);
    void Reset();
    ID2D1Bitmap* GetOrLoad(const std::wstring& path, int size);

private:
    Microsoft::WRL::ComPtr<IWICImagingFactory> m_wic;
    ID2D1RenderTarget* m_rt = nullptr;
    std::unordered_map<std::wstring,
        Microsoft::WRL::ComPtr<ID2D1Bitmap>> m_cache;
};

} // namespace dio
