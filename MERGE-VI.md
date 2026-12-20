# 3105 — Ghép bộ UI tối giản (Quiet UI) vào app

Bản này là **project 3105 đầy đủ** (source công khai `YangJiiii/3105`) đã được ghép giao diện tối giản vào, mở bằng Xcode là chạy được.

---

## 1. Đã làm gì

| Việc | Chi tiết |
| --- | --- |
| Thêm 9 file UI mới | `ThreeOneOSFive/views/QuietUI/` (theme, components, models, 4 màn hình tab, settings, root) |
| Đổi root | `App.swift`: `ContentView()` → `QuietRootView()` |
| Thêm vào target | Cả 9 file đã được add vào group `views/QuietUI` và `PBXSourcesBuildPhase` của target `3105` (project.pbxproj sửa tay, chỉ thêm) |
| Giữ nguyên logic | Không sửa một dòng nào trong store, service, exploit, patch, wallpaper, browser — UI mới chỉ đọc/điều hướng vào chúng |

## 2. 4 tab và dữ liệu thật phía sau

| Tab | Màn hình mới | Nối vào đâu (code thật) |
| --- | --- | --- |
| Khám phá | `QuietExploreView` | `PackageRepositoryStore` (packages/sources/refresh/addSource) → bấm một gói mở `RepositoryPackageDetailView` thật, nên **cài / xác minh SHA-256 vẫn là luồng gốc** |
| Đã cài | `QuietInstalledView` | `PatchProjectStore.items` (tên gói, số tệp, bundle, khóa/mật khẩu) → nút mở `PatchProjectsView` thật để áp dụng / khôi phục / nhập / xuất |
| Tệp | `QuietFilesView` | `AppDataBrowserView(tabSession:)` + `PatchProjectsView` thật |
| Công cụ | `QuietToolsView` | `CleanerView`, `WallpaperLabView`, `SettingsView`, `LogView`, `PatchProjectsView` thật |

Không có màn hình nào dùng dữ liệu mẫu (mock) trong bản ghép này — mọi con số trên giao diện đều lấy từ store của app.

## 3. Đã đổi tên để không trùng type

Bộ thiết kế gốc khai báo trùng tên với type của app nên nếu copy thẳng vào sẽ lỗi *invalid redeclaration*. Đã đổi:

`AppAccentPreset → QuietAccentPreset`, `AppLayoutDensity → QuietLayoutDensity`,
`AppColorSchemePreference → QuietColorSchemePreference`, `MinimalPalette → QuietPalette`,
`Minimal*` (mọi component/model) `→ Quiet*`, `Color(hex:) → Color(quietHex:)`,
`\.minimalAccent/minimalDensity → \.quietAccent/quietDensity`.

Ngoài ra sửa cho hợp deployment target **iOS 16.0** của project:
`.topBarLeading / .topBarTrailing` → `.navigationBarLeading / .navigationBarTrailing` (API cũ chỉ có từ iOS 17).

## 4. Bật / tắt giao diện

- Trong app: **Công cụ → Tuỳ biến Quiet → Bố cục → "Dùng giao diện tối giản"**.
- Hoặc key UserDefaults: `ui.quiet.enabled` (mặc định `true` = dùng UI mới; `false` = quay lại 6 tab `ContentView` gốc, nguyên vẹn).
- Tuỳ biến thêm: `appearance.color_scheme`, `appearance.accent_preset`, `appearance.layout_density`, `appearance.haptics_enabled` (đúng key bộ thiết kế yêu cầu, Sunset `#D96B33` là mặc định).

## 5. Build

Cần **macOS + Xcode**: mở `ThreeOneOSFive.xcodeproj` → target `3105` → chọn Team ký của bạn → Run trên máy thật (các tính năng patch/cleaner cần quyền enterprise/jailbreak như bản gốc).

Xuất .ipa: `Product → Archive → Distribute App` (hoặc `Export` với ExportOptions của bạn).

## 6. Phần chưa nối (nói thẳng)

Source công khai đang là bản **2.0 (6 tab)**, còn file .ipa bạn gửi là **3.0.1 build 18**. Bản 3.0.1 có thêm 7 module: MobileGestalt, IsSupervised/Footnote, Wallet Background, App Notification Sounds, Call Recording Sounds, Dialer Theme, cùng các tab `RepositoryNewView / RepositorySearchView / AppAppearanceView`. Project này không có các module đó, nên tab Công cụ đang nối vào những màn **đang tồn tại thật** (Dọn dẹp, Hình nền, Bản vá, Cài đặt, Log).

Nếu bạn đưa source 3.0.1 (thư mục `ThreeOneOSFive` + `.xcodeproj`), mình nối nốt 7 màn đó vào đúng 4 tab này, giữ layout Quiet.

## 7. File thay đổi so với bản gốc

```
A  ThreeOneOSFive/views/QuietUI/QuietTheme.swift
A  ThreeOneOSFive/views/QuietUI/QuietComponents.swift
A  ThreeOneOSFive/views/QuietUI/QuietModels.swift
A  ThreeOneOSFive/views/QuietUI/QuietExploreView.swift
A  ThreeOneOSFive/views/QuietUI/QuietInstalledView.swift
A  ThreeOneOSFive/views/QuietUI/QuietFilesView.swift
A  ThreeOneOSFive/views/QuietUI/QuietToolsView.swift
A  ThreeOneOSFive/views/QuietUI/QuietSettingsView.swift
A  ThreeOneOSFive/views/QuietUI/QuietRootView.swift
M  ThreeOneOSFive/App.swift            (1 dòng: root → QuietRootView)
M  ThreeOneOSFive.xcodeproj/project.pbxproj  (9 file ref + 9 build file + group QuietUI)
```

Xem `QuietUI.patch` để áp vào repo của bạn bằng `git apply` nếu bạn muốn giữ lịch sử riêng.
