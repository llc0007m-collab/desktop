#include "IconCache.h"
#include <shlobj.h>
#include <shobjidl.h>

namespace dio {

bool IconCache::Init(ID2D1RenderTarget* rt) {
    m_rt = rt;
    if (!m_wic) {
        if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                CLSCTX_INPROC_SERVER, IID_PPV_ARGS(m_wic.GetAddressOf())))) {
            return false;
        }
    }
    return true;
}

void IconCache::Reset() { m_cache.clear(); }

ID2D1Bitmap* IconCache::GetOrLoad(const std::wstring& path, int size) {
    auto it = m_cache.find(path);
    if (it != m_cache.end()) return it->second.Get();
    if (!m_rt || !m_wic) return nullptr;

    Microsoft::WRL::ComPtr<IShellItem> item;
    if (FAILED(SHCreateItemFromParsingName(path.c_str(), nullptr,
            IID_PPV_ARGS(item.GetAddressOf())))) return nullptr;

    Microsoft::WRL::ComPtr<IShellItemImageFactory> factory;
    if (FAILED(item->QueryInterface(IID_PPV_ARGS(factory.GetAddressOf()))))
        return nullptr;

    SIZE s{ size, size };
    HBITMAP hbmp = nullptr;
    HRESULT hr = factory->GetImage(s,
        SIIGBF_ICONONLY | SIIGBF_BIGGERSIZEOK, &hbmp);
    if (FAILED(hr) || !hbmp) return nullptr;

    Microsoft::WRL::ComPtr<IWICBitmap> wicBmp;
    hr = m_wic->CreateBitmapFromHBITMAP(hbmp, nullptr,
        WICBitmapUsePremultipliedAlpha, wicBmp.GetAddressOf());
    DeleteObject(hbmp);
    if (FAILED(hr)) return nullptr;

    Microsoft::WRL::ComPtr<IWICFormatConverter> conv;
    if (FAILED(m_wic->CreateFormatConverter(conv.GetAddressOf())))
        return nullptr;
    if (FAILED(conv->Initialize(wicBmp.Get(),
            GUID_WICPixelFormat32bppPBGRA,
            WICBitmapDitherTypeNone, nullptr, 0.0,
            WICBitmapPaletteTypeCustom))) return nullptr;

    Microsoft::WRL::ComPtr<ID2D1Bitmap> d2d;
    if (FAILED(m_rt->CreateBitmapFromWicBitmap(conv.Get(), nullptr,
            d2d.GetAddressOf()))) return nullptr;

    ID2D1Bitmap* raw = d2d.Get();
    m_cache.emplace(path, std::move(d2d));
    return raw;
}

} // namespace dio
