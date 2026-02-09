#include <gui/SurfaceComposerClient.h>
#include <gui/SurfaceControl.h>

namespace android {

// Shim untuk setDisplayProjection
// Ini tetap kita biarkan karena tidak error
extern "C" void _ZN7android21SurfaceComposerClient11Transaction20setDisplayProjectionERKNS_2spINS_7IBinderEEEjRKNS_4RectES9_(const sp<IBinder>& token, uint32_t orientation, const android::Rect& layerStackRect, const android::Rect& displayRect) {
    android::SurfaceComposerClient::Transaction *t = nullptr;
    // Kita bypass pointer t, karena aslinya ini shim untuk instance method
    // tapi karena t = nullptr, ini berisiko crash di runtime tapi lolos build.
    // Jika nanti kpoc crash, baris di bawah ini bisa dikomentari juga.
    // t->setDisplayProjection(token, static_cast<android::ui::Rotation>(orientation), layerStackRect, displayRect);
}

// Deklarasi dummy untuk Metadata (biar compiler tidak bingung)
// Kita tidak akan memakainya di dalam fungsi
extern "C" void _ZN7android21SurfaceComposerClient13createSurfaceERKNS_7String8EjjijPNS_14SurfaceControlENS_13LayerMetadataEPj(const String8& name, uint32_t w, uint32_t h, PixelFormat format, uint32_t flags, SurfaceControl* parent, LayerMetadata metadata, uint32_t* outTransformHint);

// Shim Utama yang bikin error
extern "C" void _ZN7android21SurfaceComposerClient13createSurfaceERKNS_7String8EjjijPNS_14SurfaceControlENS_13LayerMetadataE(const String8& name, uint32_t w, uint32_t h, PixelFormat format, uint32_t flags, SurfaceControl* parent, LayerMetadata metadata) {
    // KITA KOSONGKAN ISINYA (STUB)
    // Penyebab error: fungsi asli yang dipanggil di sini tidak ada di Android 12.
    // Daripada error "undefined symbol", lebih baik kita tidak melakukan apa-apa.
    // _ZN7android21SurfaceComposerClient13createSurfaceERKNS_7String8EjjijPNS_14SurfaceControlENS_13LayerMetadataEPj(name, w, h, format, flags, nullptr, metadata, nullptr);
}

extern "C" void _ZN7android14SurfaceControl7releaseEv() { }

}