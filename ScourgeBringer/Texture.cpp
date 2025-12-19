#include "pch.h"
#include "Texture.h"

Texture::Texture()
{
}

Texture::~Texture()
{
}

Texture* Texture::LoadPNG(ID2D1HwndRenderTarget* renderTarget, IWICImagingFactory* wicFactory, const wstring& path)
{
    IWICBitmapDecoder* decoder = nullptr;
    wicFactory->CreateDecoderFromFilename(
        path.c_str(),
        nullptr,
        GENERIC_READ,
        WICDecodeMetadataCacheOnDemand,
        &decoder
    );

    IWICBitmapFrameDecode* frame = nullptr;
    decoder->GetFrame(0, &frame);

    IWICFormatConverter* converter = nullptr;
    wicFactory->CreateFormatConverter(&converter);

    converter->Initialize(
        frame,
        GUID_WICPixelFormat32bppPBGRA,
        WICBitmapDitherTypeNone,
        nullptr,
        0.0f,
        WICBitmapPaletteTypeCustom
    );

    renderTarget->CreateBitmapFromWicBitmap(
        converter,
        nullptr,
        &_bitmap
    );

    D2D1_SIZE_F size = _bitmap->GetSize();
    _size.cx = (UINT)size.width;
    _size.cy = (UINT)size.height;

	return this;
}
